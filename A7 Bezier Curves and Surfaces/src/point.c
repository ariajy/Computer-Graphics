/*
 * Assignment7: Bezier Curves and Surfaces
 * Name: Aria
 *
 * Homogeneous point operations: Points use four doubles (x, y, z, w) with w=1 for affine
 * geometry. These routines initialize and normalize points for use with 4x4 transforms.
 */

#include "graphics.h"
#include <math.h>

/*
 * point_set2D -- Set a point from 2D Cartesian coordinates.
 *
 * The z coordinate is forced to 0.0 and the homogeneous component w is set to 1.0 so the
 * point represents a location in the z=0 plane of 3D space.
 */
void point_set2D(Point *p, double x, double y) {
    p->val[0] = x;
    p->val[1] = y;
    p->val[2] = 0.0;
    p->val[3] = 1.0;
}

/*
 * point_set3D -- Set a point from ordinary 3D coordinates (x, y, z).
 *
 * The homogeneous weight w is set to 1.0 for standard affine points before projection.
 */
void point_set3D(Point *p, double x, double y, double z) {
    p->val[0] = x;
    p->val[1] = y;
    p->val[2] = z;
    p->val[3] = 1.0;
}

/*
 * point_set -- Set all four homogeneous components explicitly.
 *
 * Allows arbitrary w (e.g. for points at infinity when w=0) or scaled homogeneous coords.
 */
void point_set(Point *p, double x, double y, double z, double h) {
    p->val[0] = x;
    p->val[1] = y;
    p->val[2] = z;
    p->val[3] = h;
}

/*
 * point_copy -- Copy all four components from source to destination.
 */
void point_copy(Point *to, const Point *from) {
    for (int i = 0; i < 4; i++)
        to->val[i] = from->val[i];
}

/*
 * point_normalize -- Divide only x and y by w; leave z unchanged (w set to 1).
 *
 * Preserves z for perspective-correct depth / 1/z interpolation after homogeneous divide on x,y.
 */
void point_normalize(Point *p) {
    double h = p->val[3];
    if (fabs(h) < 1e-12)
        h = 1.0;
    p->val[0] /= h;
    p->val[1] /= h;
    p->val[3] = 1.0;
}

void point_draw(Point *p, Image *src, Color c, int zBuffer) {
    if (!p || !src || !src->data)
        return;
    int sx = (int)round(p->val[0]);
    int sy = (int)round(p->val[1]);
    if (sx < 0 || sy < 0 || sx >= src->cols || sy >= src->rows)
        return;
    if (!zBuffer) {
        image_setColor(src, sy, sx, c);
        return;
    }
    double z = p->val[2];
    double iz = (fabs(z) < 1e-12) ? 1e12 : 1.0 / z;
    FPixel fp = image_getf(src, sy, sx);
    if ((float)iz < fp.z - 1e-5f)
        return;
    fp.rgb[0] = c.c[0];
    fp.rgb[1] = c.c[1];
    fp.rgb[2] = c.c[2];
    fp.z = (float)iz;
    image_setf(src, sy, sx, fp);
}
