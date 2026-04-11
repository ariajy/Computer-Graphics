/*
 * Assignment7: Bezier Curves and Surfaces
 * Name: Aria
 *
 * Cubic Bezier curves and bicubic tensor-product Bezier surfaces: De Casteljau subdivision for
 * module-based wireframe drawing, optional quadrilateral polygons for "solid" outline mode,
 * and direct image-space curve drawing with adaptive flatness.
 */

#include "graphics.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

/*
 * point_lerp -- Linear interpolation between two affine points (w forced to 1).
 */
static void point_lerp(const Point *a, const Point *b, double t, Point *out) {
    for (int k = 0; k < 3; k++)
        out->val[k] = (1.0 - t) * a->val[k] + t * b->val[k];
    out->val[3] = 1.0;
}

/*
 * cubic_split -- Split one cubic Bezier segment at t=0.5 into left and right control polygons.
 */
static void cubic_split(const Point *p0, const Point *p1, const Point *p2, const Point *p3, Point *L0,
                        Point *L1, Point *L2, Point *L3, Point *R0, Point *R1, Point *R2, Point *R3) {
    Point q0, q1, q2, r0, r1, s;
    point_lerp(p0, p1, 0.5, &q0);
    point_lerp(p1, p2, 0.5, &q1);
    point_lerp(p2, p3, 0.5, &q2);
    point_lerp(&q0, &q1, 0.5, &r0);
    point_lerp(&q1, &q2, 0.5, &r1);
    point_lerp(&r0, &r1, 0.5, &s);
    point_copy(L0, p0);
    point_copy(L1, &q0);
    point_copy(L2, &r0);
    point_copy(L3, &s);
    point_copy(R0, &s);
    point_copy(R1, &r1);
    point_copy(R2, &q2);
    point_copy(R3, p3);
}

/*
 * bezierCurve_init -- Default a BezierCurve to a straight segment along x from 0 to 1 in the xy plane.
 */
void bezierCurve_init(BezierCurve *b) {
    b->zBuffer = 1;
    point_set3D(&b->p[0], 0.0, 0.0, 0.0);
    point_set3D(&b->p[1], 1.0 / 3.0, 0.0, 0.0);
    point_set3D(&b->p[2], 2.0 / 3.0, 0.0, 0.0);
    point_set3D(&b->p[3], 1.0, 0.0, 0.0);
}

/*
 * bezierSurface_init -- Default 4x4 control net on the xz plane at y=0 with u,v in [0,1].
 */
void bezierSurface_init(BezierSurface *b) {
    b->zBuffer = 1;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            point_set3D(&b->p[i][j], (double)i / 3.0, 0.0, (double)j / 3.0);
}

/*
 * bezierCurve_set -- Copy four control points from vlist into the curve.
 */
void bezierCurve_set(BezierCurve *b, Point *vlist) {
    for (int i = 0; i < 4; i++)
        point_copy(&b->p[i], &vlist[i]);
}

/*
 * bezierSurface_set -- Copy vlist in row-major order: index i*4+j maps to p[i][j].
 */
void bezierSurface_set(BezierSurface *b, Point *vlist) {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            point_copy(&b->p[i][j], &vlist[i * 4 + j]);
}

/*
 * bezierCurve_zBuffer -- Store z-buffer flag on the curve (reserved for future use).
 */
void bezierCurve_zBuffer(BezierCurve *p, int flag) {
    p->zBuffer = flag;
}

/*
 * bezierSurface_zBuffer -- Store z-buffer flag on the surface.
 */
void bezierSurface_zBuffer(BezierSurface *p, int flag) {
    p->zBuffer = flag;
}

/*
 * bbox_max_dim_xy -- Maximum side length of the axis-aligned bounding box of control points in xy.
 */
static double bbox_max_dim_xy(const BezierCurve *bc) {
    double minx = bc->p[0].val[0], maxx = minx;
    double miny = bc->p[0].val[1], maxy = miny;
    for (int i = 1; i < 4; i++) {
        double x = bc->p[i].val[0], y = bc->p[i].val[1];
        if (x < minx)
            minx = x;
        if (x > maxx)
            maxx = x;
        if (y < miny)
            miny = y;
        if (y > maxy)
            maxy = y;
    }
    double dx = maxx - minx, dy = maxy - miny;
    return dx > dy ? dx : dy;
}

/*
 * print_bc_xy -- Debug print of control points projected to xy.
 */
static void print_bc_xy(const BezierCurve *bc) {
    printf("bc:");
    for (int i = 0; i < 4; i++)
        printf(" (%.2f, %.2f)", bc->p[i].val[0], bc->p[i].val[1]);
    printf("\n");
}

/*
 * draw_seg_screen -- Draw one segment in image space (val[0],val[1] pixel coords; val[2] depth).
 */
static void draw_seg_screen(Image *src, const Point *a, const Point *b, Color c, float lw, int zbuf) {
    Point ta, tb;
    point_copy(&ta, a);
    point_copy(&tb, b);
    Line L;
    line_set(&L, ta, tb);
    line_zBuffer(&L, zbuf);
    (void)lw;
    line_draw(&L, src, c);
}

/*
 * bezier_draw_rec -- Recursively subdivide until curve is flat in xy, then draw three segments.
 */
static void bezier_draw_rec(Image *src, BezierCurve *bc, Color c, double threshold, int verbose) {
    // If the control points are close enough in xy, draw the three segments as a polyline.
    if (bbox_max_dim_xy(bc) < threshold) {
        // Verbose print of control points in xy for each leaf segment.
        if (verbose) {
            printf("Drawing\n");
            print_bc_xy(bc);
        }
        // Draw three segments connecting the four control points.
        draw_seg_screen(src, &bc->p[0], &bc->p[1], c, 1.0f, bc->zBuffer);
        draw_seg_screen(src, &bc->p[1], &bc->p[2], c, 1.0f, bc->zBuffer);
        draw_seg_screen(src, &bc->p[2], &bc->p[3], c, 1.0f, bc->zBuffer);
        return;
    }

    if (verbose)
        printf("Splitting\n");

    // Subdivide into left and right halves, then recursively draw each half.
    Point L0, L1, L2, L3, R0, R1, R2, R3;
    // Split the curve at t=0.5 into left and right control polygons.
    cubic_split(&bc->p[0], &bc->p[1], &bc->p[2], &bc->p[3], &L0, &L1, &L2, &L3, &R0, &R1, &R2, &R3);
    // Create left and right BezierCurve structs for the recursive calls.
    BezierCurve L, R;
    // Copy control points into left and right curves.
    point_copy(&L.p[0], &L0);
    L.p[1] = L1;
    L.p[2] = L2;
    L.p[3] = L3;
    point_copy(&R.p[0], &R0);
    R.p[1] = R1;
    R.p[2] = R2;
    R.p[3] = R3;
    L.zBuffer = bc->zBuffer;
    R.zBuffer = bc->zBuffer;
    // Verbose print of control points in xy for each half after splitting.
    if (verbose) {
        print_bc_xy(&L);
        print_bc_xy(&R);
    }
    // Recursively draw left and right halves.
    bezier_draw_rec(src, &L, c, threshold, verbose);
    bezier_draw_rec(src, &R, c, threshold, verbose);
}

/*
 * bezierCurve_draw -- Public API: adaptive curve to image with fixed threshold 10.0 in xy units.
 */
void bezierCurve_draw(BezierCurve *b, Image *src, Color c) {
    bezier_draw_rec(src, b, c, 10.0, 0);
}

/*
 * bezierCurve_drawTrace -- Same as bezierCurve_draw but with adjustable threshold and verbosity.
 */
void bezierCurve_drawTrace(BezierCurve *b, Image *src, Color c, float lineWidth, double threshold,
                           int verbose) {
    (void)lineWidth;
    if (verbose)
        printf("Drawing bezier curve\n");
    bezier_draw_rec(src, b, c, threshold, verbose);
}

/*
 * module_bezier_leaf -- Emit three line segments connecting the four control points (polyline).
 */
static void module_bezier_leaf(Module *md, const BezierCurve *bc) {
    Line la, lb, lc;
    line_set(&la, bc->p[0], bc->p[1]);
    line_set(&lb, bc->p[1], bc->p[2]);
    line_set(&lc, bc->p[2], bc->p[3]);
    line_zBuffer(&la, bc->zBuffer);
    line_zBuffer(&lb, bc->zBuffer);
    line_zBuffer(&lc, bc->zBuffer);
    module_line(md, &la);
    module_line(md, &lb);
    module_line(md, &lc);
}

/*
 * module_bezier_subdivide -- Recursively subdivide until depth reaches target, then module_bezier_leaf.
 */
static void module_bezier_subdivide(Module *md, const BezierCurve *bc, int depth, int target) {
    if (depth >= target) {
        module_bezier_leaf(md, bc);
        return;
    }
    Point L0, L1, L2, L3, R0, R1, R2, R3;
    cubic_split(&bc->p[0], &bc->p[1], &bc->p[2], &bc->p[3], &L0, &L1, &L2, &L3, &R0, &R1, &R2, &R3);
    BezierCurve L, R;
    point_copy(&L.p[0], &L0);
    L.p[1] = L1;
    L.p[2] = L2;
    L.p[3] = L3;
    point_copy(&R.p[0], &R0);
    R.p[1] = R1;
    R.p[2] = R2;
    R.p[3] = R3;
    L.zBuffer = bc->zBuffer;
    R.zBuffer = bc->zBuffer;
    module_bezier_subdivide(md, &L, depth + 1, target);
    module_bezier_subdivide(md, &R, depth + 1, target);
}

/*
 * module_bezierCurve -- Add subdivided Bezier curve geometry to the module list.
 *
 * divisions: number of recursive subdivision levels (0 = single polyline leaf).
 */
void module_bezierCurve(Module *m, BezierCurve *b, int divisions) {
    if (divisions <= 0) {
        module_bezier_leaf(m, b);
        return;
    }
    module_bezier_subdivide(m, b, 0, divisions);
}

/*
 * bezier_surface_split_u -- Split a bicubic patch in the u direction into left and right patches.
 */
static void bezier_surface_split_u(const BezierSurface *in, BezierSurface *left, BezierSurface *right) {
    for (int j = 0; j < 4; j++) {
        Point L0, L1, L2, L3, R0, R1, R2, R3;
        cubic_split(&in->p[0][j], &in->p[1][j], &in->p[2][j], &in->p[3][j], &L0, &L1, &L2, &L3, &R0, &R1,
                    &R2, &R3);
        point_copy(&left->p[0][j], &L0);
        left->p[1][j] = L1;
        left->p[2][j] = L2;
        left->p[3][j] = L3;
        point_copy(&right->p[0][j], &R0);
        right->p[1][j] = R1;
        right->p[2][j] = R2;
        right->p[3][j] = R3;
    }
    left->zBuffer = in->zBuffer;
    right->zBuffer = in->zBuffer;
}

/*
 * bezier_surface_split_v -- Split a bicubic patch in the v direction into top and bottom patches.
 */
static void bezier_surface_split_v(const BezierSurface *in, BezierSurface *top, BezierSurface *bottom) {
    for (int i = 0; i < 4; i++) {
        Point L0, L1, L2, L3, R0, R1, R2, R3;
        cubic_split(&in->p[i][0], &in->p[i][1], &in->p[i][2], &in->p[i][3], &L0, &L1, &L2, &L3, &R0, &R1,
                    &R2, &R3);
        point_copy(&top->p[i][0], &L0);
        top->p[i][1] = L1;
        top->p[i][2] = L2;
        top->p[i][3] = L3;
        point_copy(&bottom->p[i][0], &R0);
        bottom->p[i][1] = R1;
        bottom->p[i][2] = R2;
        bottom->p[i][3] = R3;
    }
    top->zBuffer = in->zBuffer;
    bottom->zBuffer = in->zBuffer;
}

/*
 * emit_patch_wireframe -- Draw grid lines on the 4x4 control net (control hull approximation).
 */
static void emit_patch_wireframe(Module *md, const BezierSurface *b) {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 3; j++) {
            Line L;
            line_set(&L, b->p[i][j], b->p[i][j + 1]);
            line_zBuffer(&L, b->zBuffer);
            module_line(md, &L);
        }
    for (int j = 0; j < 4; j++)
        for (int i = 0; i < 3; i++) {
            Line L;
            line_set(&L, b->p[i][j], b->p[i + 1][j]);
            line_zBuffer(&L, b->zBuffer);
            module_line(md, &L);
        }
}

/*
 * emit_patch_solid -- Add quadrilateral polygons for each cell of the 3x3 sub-grid (outline only).
 */
static void emit_patch_solid(Module *md, const BezierSurface *b) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            Point q[4];
            point_copy(&q[0], &b->p[i][j]);
            point_copy(&q[1], &b->p[i][j + 1]);
            point_copy(&q[2], &b->p[i + 1][j + 1]);
            point_copy(&q[3], &b->p[i + 1][j]);
            Polygon *poly = polygon_createp(4, q);
            if (poly) {
                polygon_zBuffer(poly, b->zBuffer);
                module_polygon(md, poly);
            }
        }
    }
}

/*
 * module_bezier_surface_rec -- Quadtree subdivision in (u,v) until depth reaches maxDepth.
 */
static void module_bezier_surface_rec(Module *md, const BezierSurface *patch, int depth, int maxDepth,
                                      int solid) {
    if (depth >= maxDepth) {
        emit_patch_wireframe(md, patch);
        if (solid)
            emit_patch_solid(md, patch);
        return;
    }
    BezierSurface L, R, LT, LB, RT, RB;
    bezier_surface_split_u(patch, &L, &R);
    bezier_surface_split_v(&L, &LT, &LB);
    bezier_surface_split_v(&R, &RT, &RB);
    module_bezier_surface_rec(md, &LT, depth + 1, maxDepth, solid);
    module_bezier_surface_rec(md, &LB, depth + 1, maxDepth, solid);
    module_bezier_surface_rec(md, &RT, depth + 1, maxDepth, solid);
    module_bezier_surface_rec(md, &RB, depth + 1, maxDepth, solid);
}

/*
 * module_bezierSurface -- Add a bicubic Bezier patch (or subdivided patches) to the module.
 *
 * divisions: recursion depth; solid: if non-zero, also emit quad polygons for each leaf cell.
 */
void module_bezierSurface(Module *m, BezierSurface *b, int divisions, int solid) {
    if (divisions <= 0) {
        emit_patch_wireframe(m, b);
        if (solid)
            emit_patch_solid(m, b);
        return;
    }
    module_bezier_surface_rec(m, b, 0, divisions, solid);
}
