/*
 * Line rasterization: Liang-Barsky clip, Bresenham, optional z-buffer using linear 1/z along the segment.
 */

#include "graphics.h"
#include <math.h>
#include <stdlib.h>

static int liang_barsky_clip(double x0, double y0, double x1, double y1, double xmin, double xmax,
                             double ymin, double ymax, double *ox0, double *oy0, double *ox1,
                             double *oy1) {
    double dx = x1 - x0;
    double dy = y1 - y0;
    double u1 = 0.0;
    double u2 = 1.0;
    double p[4] = {-dx, dx, -dy, dy};
    double q[4] = {x0 - xmin, xmax - x0, y0 - ymin, ymax - y0};
    for (int i = 0; i < 4; i++) {
        if (fabs(p[i]) < 1e-12) {
            if (q[i] < 0.0)
                return 0;
        } else {
            double r = q[i] / p[i];
            if (p[i] < 0.0) {
                if (r > u2)
                    return 0;
                if (r > u1)
                    u1 = r;
            } else {
                if (r < u1)
                    return 0;
                if (r < u2)
                    u2 = r;
            }
        }
    }
    if (u1 > u2)
        return 0;
    *ox0 = x0 + u1 * dx;
    *oy0 = y0 + u1 * dy;
    *ox1 = x0 + u2 * dx;
    *oy1 = y0 + u2 * dy;
    return 1;
}

void line_set(Line *l, Point ta, Point tb) {
    l->a = ta;
    l->b = tb;
    l->zBuffer = 1;
}

void line_zBuffer(Line *l, int flag) {
    l->zBuffer = flag;
}

static void plot_thick(Image *src, int x, int y, Color *c, int half) {
    for (int dy = -half; dy <= half; dy++)
        for (int dx = -half; dx <= half; dx++) {
            int x0 = x + dx, y0 = y + dy;
            if (x0 >= 0 && y0 >= 0 && x0 < src->cols && y0 < src->rows)
                image_setColor(src, y0, x0, *c);
        }
}

static void line_image(Image *src, int x0, int y0, int x1, int y1, Color *c, float width) {
    int half = (int)floorf(width / 2.0f);
    if (half < 0)
        half = 0;
    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx - dy;
    int x = x0, y = y0;
    for (;;) {
        plot_thick(src, x, y, c, half);
        if (x == x1 && y == y1)
            break;
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x += sx;
        }
        if (e2 < dx) {
            err += dx;
            y += sy;
        }
    }
}

static double invz_of_z(double z) {
    if (fabs(z) < 1e-12)
        return 1e12;
    return 1.0 / z;
}

/*
 * Bresenham with 1/z: linear interpolation of invz from start to end over pixel steps.
 */
static void line_image_z(Image *src, int x0, int y0, int x1, int y1, double invz_a, double invz_b,
                         Color *c, float width) {
    int half = (int)floorf(width / 2.0f);
    if (half < 0)
        half = 0;
    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx - dy;
    int x = x0, y = y0;
    int n = 1 + (dx > dy ? dx : dy);
    double denom = (n > 1) ? (double)(n - 1) : 1.0;
    double invz = invz_a;
    double d_invz = (invz_b - invz_a) / denom;

    for (;;) {
        for (int dy2 = -half; dy2 <= half; dy2++)
            for (int dx2 = -half; dx2 <= half; dx2++) {
                int px = x + dx2, py = y + dy2;
                if (px < 0 || py < 0 || px >= src->cols || py >= src->rows)
                    continue;
                FPixel fp = image_getf(src, py, px);
                if ((float)invz < fp.z - 1e-5f)
                    continue;
                fp.rgb[0] = c->c[0];
                fp.rgb[1] = c->c[1];
                fp.rgb[2] = c->c[2];
                fp.z = (float)invz;
                image_setf(src, py, px, fp);
            }
        if (x == x1 && y == y1)
            break;
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x += sx;
        }
        if (e2 < dx) {
            err += dx;
            y += sy;
        }
        invz += d_invz;
    }
}

void line_draw(Line *l, Image *src, Color c) {
    double x0 = l->a.val[0];
    double y0 = l->a.val[1];
    double z0 = l->a.val[2];
    double x1 = l->b.val[0];
    double y1 = l->b.val[1];
    double z1 = l->b.val[2];
    double xmin = 0.0;
    double ymin = 0.0;
    double xmax = (double)(src->cols > 0 ? src->cols - 1 : 0);
    double ymax = (double)(src->rows > 0 ? src->rows - 1 : 0);
    double cx0, cy0, cx1, cy1;
    if (!liang_barsky_clip(x0, y0, x1, y1, xmin, xmax, ymin, ymax, &cx0, &cy0, &cx1, &cy1))
        return;

    int ix0 = (int)round(cx0);
    int iy0 = (int)round(cy0);
    int ix1 = (int)round(cx1);
    int iy1 = (int)round(cy1);

    if (!l->zBuffer) {
        line_image(src, ix0, iy0, ix1, iy1, &c, 1.0f);
        return;
    }

    double dxp = x1 - x0;
    double dyp = y1 - y0;
    double seg2 = dxp * dxp + dyp * dyp;
    double invz0 = invz_of_z(z0);
    double invz1 = invz_of_z(z1);
    double invz_s, invz_e;
    if (seg2 < 1e-18) {
        invz_s = invz0;
        invz_e = invz1;
    } else {
        double t0 = ((cx0 - x0) * dxp + (cy0 - y0) * dyp) / seg2;
        double t1 = ((cx1 - x0) * dxp + (cy1 - y0) * dyp) / seg2;
        if (t0 < 0.0)
            t0 = 0.0;
        if (t0 > 1.0)
            t0 = 1.0;
        if (t1 < 0.0)
            t1 = 0.0;
        if (t1 > 1.0)
            t1 = 1.0;
        invz_s = invz0 + t0 * (invz1 - invz0);
        invz_e = invz0 + t1 * (invz1 - invz0);
    }

    line_image_z(src, ix0, iy0, ix1, iy1, invz_s, invz_e, &c, 1.0f);
}
