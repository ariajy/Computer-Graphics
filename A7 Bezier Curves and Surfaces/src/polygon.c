/*
 * Polygon: outline drawing, scanline fill with z-buffer (1/z), and shading modes.
 */

#include "graphics.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

#define POLY_MAX_EDGES 512
#define POLY_MAX_ACTIVE 256

typedef struct {
    int ymin;
    int ymax;
    double xIntersect;
    double dxPerScanline;
    double zIntersect;
    double dzPerScanline;
    double zShadeIntersect;
    double dzShadePerScanline;
    double y0;
    double x0;
    double iz0;
    double s0;
} Edge;

static double vertex_invz(double z) {
    if (fabs(z) < 1e-12)
        return 1e12;
    return 1.0 / z;
}

/* Map NDC-style z to [0,1] for depth shading visualization. */
static double vertex_shade_z(double z) {
    double t = 0.5 * (z + 1.0);
    if (t < 0.0)
        t = 0.0;
    if (t > 1.0)
        t = 1.0;
    return t;
}

/*
 * makeEdgeRec -- Non-horizontal edge from lower point lo to higher hi; fills Edge for AET.
 * Interpolation uses 1/z (zIntersect) and separate linear shade depth along the edge.
 */
static void makeEdgeRec(const Point *lo, const Point *hi, Edge *e) {
    double y0 = lo->val[1];
    double y1 = hi->val[1];
    double dy = y1 - y0;
    if (dy <= 1e-12) {
        e->ymax = -1;
        e->ymin = 0x7fffffff;
        e->y0 = y0;
        return;
    }
    double x0 = lo->val[0];
    double x1 = hi->val[0];
    double z0 = lo->val[2];
    double z1 = hi->val[2];
    double iz0 = vertex_invz(z0);
    double iz1 = vertex_invz(z1);
    double s0 = vertex_shade_z(z0);
    double s1 = vertex_shade_z(z1);

    e->dxPerScanline = (x1 - x0) / dy;
    e->dzPerScanline = (iz1 - iz0) / dy;
    e->dzShadePerScanline = (s1 - s0) / dy;

    e->x0 = x0;
    e->y0 = y0;
    e->iz0 = iz0;
    e->s0 = s0;

    e->ymin = (int)ceil(y0 - 1e-9);
    e->ymax = (int)floor(y1 + 1e-9);
    if (e->ymin > e->ymax) {
        e->ymax = -1;
        e->ymin = 0x7fffffff;
        return;
    }

    double yScan = (double)e->ymin;
    double t0 = yScan - y0;
    e->xIntersect = x0 + t0 * e->dxPerScanline;
    e->zIntersect = iz0 + t0 * e->dzPerScanline;
    e->zShadeIntersect = s0 + t0 * e->dzShadePerScanline;
}

static void edge_set_scanline(Edge *e, int y) {
    double t0 = (double)y - e->y0;
    e->xIntersect = e->x0 + t0 * e->dxPerScanline;
    e->zIntersect = e->iz0 + t0 * e->dzPerScanline;
    e->zShadeIntersect = e->s0 + t0 * e->dzShadePerScanline;
}

static void updateActiveList(Edge *e) {
    e->xIntersect += e->dxPerScanline;
    e->zIntersect += e->dzPerScanline;
    e->zShadeIntersect += e->dzShadePerScanline;
}

/* Remove finished edges; compact *na. */
static void trimActiveList(Edge *active, int *na, int y) {
    int w = 0;
    for (int i = 0; i < *na; i++) {
        if (y <= active[i].ymax)
            active[w++] = active[i];
    }
    *na = w;
}

static int edge_cmp_x(const void *a, const void *b) {
    const Edge *ea = (const Edge *)a;
    const Edge *eb = (const Edge *)b;
    if (ea->xIntersect < eb->xIntersect)
        return -1;
    if (ea->xIntersect > eb->xIntersect)
        return 1;
    return 0;
}

/*
 * fillScan -- Fill between two active edges on scanline y; interpolate 1/z and shade-z across x.
 */
static void fillScan(Image *src, int y, const Edge *eL, const Edge *eR, DrawState *ds, Polygon *poly) {
    if (!src || !ds || !poly)
        return;
    int xL = (int)ceil(eL->xIntersect - 1e-9);
    int xR = (int)floor(eR->xIntersect + 1e-9);
    if (xL > xR)
        return;
    if (y < 0 || y >= src->rows)
        return;
    if (xR < 0 || xL >= src->cols)
        return;
    if (xL < 0)
        xL = 0;
    if (xR >= src->cols)
        xR = src->cols - 1;

    double span = eR->xIntersect - eL->xIntersect;
    int useZ = poly->zBuffer && ds->zBufferFlag;

    for (int x = xL; x <= xR; x++) {
        double t;
        if (fabs(span) < 1e-12)
            t = 0.0;
        else
            t = ((double)x - eL->xIntersect) / span;
        double curInvZ = eL->zIntersect + t * (eR->zIntersect - eL->zIntersect);
        double curShadeZ = eL->zShadeIntersect + t * (eR->zShadeIntersect - eL->zShadeIntersect);

        if (useZ) {
            FPixel fp = image_getf(src, y, x);
            if (curInvZ < fp.z - 1e-6f)
                continue;
        }

        Color out;
        if (ds->shade == ShadeDepth) {
            float g = (float)(1.0 - curShadeZ);
            if (g < 0.0f)
                g = 0.0f;
            if (g > 1.0f)
                g = 1.0f;
            color_set(&out, g, g, g);
        } else if (ds->shade == ShadeFlat) {
            color_copy(&out, &ds->flatColor);
        } else if (ds->shade == ShadeGouraud || ds->shade == ShadePhong) {
            color_copy(&out, &ds->body);
        } else {
            color_copy(&out, &ds->color);
        }

        if (useZ) {
            FPixel fp = image_getf(src, y, x);
            fp.rgb[0] = out.c[0];
            fp.rgb[1] = out.c[1];
            fp.rgb[2] = out.c[2];
            fp.z = (float)curInvZ;
            image_setf(src, y, x, fp);
        } else {
            image_setColor(src, y, x, out);
        }
    }
}

/*
 * processEdgeList -- Drop finished edges; activate edges whose first scanline is y, or that cross
 * into the image when the fill starts below the edge's integer ymin (clip to yStart).
 */
static void processEdgeList(Edge *active, int *na, Edge *pool, int nPool, int y, int yStart) {
    trimActiveList(active, na, y);
    for (int i = 0; i < nPool; i++) {
        if (pool[i].ymax < 0)
            continue;
        int enter = 0;
        if (pool[i].ymin == y)
            enter = 1;
        else if (y == yStart && pool[i].ymin < yStart && y <= pool[i].ymax)
            enter = 1;
        if (!enter)
            continue;
        if (*na >= POLY_MAX_ACTIVE)
            continue;
        Edge e = pool[i];
        edge_set_scanline(&e, y);
        active[(*na)++] = e;
    }
}

Polygon *polygon_create(void) {
    Polygon *p = (Polygon *)calloc(1, sizeof(Polygon));
    p->zBuffer = 1;
    p->oneSided = 0;
    return p;
}

Polygon *polygon_createp(int numV, Point *vlist) {
    Polygon *p = polygon_create();
    if (!p || numV <= 0 || !vlist)
        return p;
    p->nVertex = numV;
    p->vertex = (Point *)malloc(sizeof(Point) * (size_t)numV);
    for (int i = 0; i < numV; i++)
        point_copy(&vlist[i], &p->vertex[i]);
    return p;
}

void polygon_free(Polygon *p) {
    if (!p)
        return;
    free(p->vertex);
    free(p->color);
    free(p->normal);
    free(p);
}

void polygon_zBuffer(Polygon *p, int flag) {
    if (p)
        p->zBuffer = flag;
}

void polygon_draw(Polygon *p, Image *src, Color c) {
    if (!p || !p->vertex || p->nVertex < 2)
        return;
    for (int i = 0; i < p->nVertex; i++) {
        int j = (i + 1) % p->nVertex;
        Line seg;
        line_set(&seg, p->vertex[i], p->vertex[j]);
        line_zBuffer(&seg, p->zBuffer);
        line_draw(&seg, src, c);
    }
}

void polygon_drawShade(Polygon *p, Image *src, DrawState *ds) {
    if (!p || !p->vertex || p->nVertex < 3 || !src || !src->data || !ds)
        return;

    int n = p->nVertex;
    double ymin = p->vertex[0].val[1];
    double ymax = ymin;
    for (int i = 1; i < n; i++) {
        double vy = p->vertex[i].val[1];
        if (vy < ymin)
            ymin = vy;
        if (vy > ymax)
            ymax = vy;
    }

    int yStart = (int)floor(ymin + 1e-9);
    int yEnd = (int)ceil(ymax - 1e-9);
    if (yStart < 0)
        yStart = 0;
    if (yEnd >= src->rows)
        yEnd = src->rows - 1;

    Edge pool[POLY_MAX_EDGES];
    int nPool = 0;
    for (int i = 0; i < n; i++) {
        Point *a = &p->vertex[i];
        Point *b = &p->vertex[(i + 1) % n];
        Point *lo = a, *hi = b;
        if (lo->val[1] > hi->val[1]) {
            lo = b;
            hi = a;
        }
        if (nPool >= POLY_MAX_EDGES)
            break;
        makeEdgeRec(lo, hi, &pool[nPool]);
        if (pool[nPool].ymax >= 0)
            nPool++;
    }

    Edge active[POLY_MAX_ACTIVE];
    int na = 0;

    for (int y = yStart; y <= yEnd; y++) {
        processEdgeList(active, &na, pool, nPool, y, yStart);
        if (na >= 2) {
            qsort(active, (size_t)na, sizeof(Edge), edge_cmp_x);
            for (int k = 0; k + 1 < na; k += 2)
                fillScan(src, y, &active[k], &active[k + 1], ds, p);
        }
        for (int i = 0; i < na; i++)
            updateActiveList(&active[i]);
    }
}

void polygon_drawFill(Polygon *p, Image *src, Color c) {
    if (!p || !src)
        return;
    DrawState ds;
    memset(&ds, 0, sizeof(ds));
    color_copy(&ds.color, &c);
    color_copy(&ds.flatColor, &c);
    color_copy(&ds.body, &c);
    color_set(&ds.surface, 1.0f, 1.0f, 1.0f);
    ds.surfaceCoeff = 0.0f;
    ds.shade = ShadeConstant;
    ds.zBufferFlag = p ? p->zBuffer : 1;
    point_set3D(&ds.viewer, 0.0, 0.0, 0.0);
    ds.bodyWidth = 1.0f;
    polygon_drawShade(p, src, &ds);
}
