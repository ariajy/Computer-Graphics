/*
 * Assignment7: Bezier Curves and Surfaces
 * Name: Aria
 *
 * Tessellate a bicubic Bezier patch into triangle polygons (polygon_createp + module_polygon) and
 * duplicate each edge with module_line for reliable wireframe display. Subdivision logic duplicates
 * bezier.c (De Casteljau splits along u and v) without modifying the original bezier.c source file.
 */

#include "bezier_surface_triangles.h"

/*
 * point_lerp -- Linear interpolation between two affine points a and b at scalar parameter t.
 *
 * Computes out = (1-t)*a + t*b for x,y,z and forces w=1. Used by De Casteljau cubic splitting.
 * Parameters: a, b -- input points; t -- blend factor in [0,1]; out -- destination (must not be NULL).
 */
static void point_lerp(const Point *a, const Point *b, double t, Point *out) {
    for (int k = 0; k < 3; k++)
        out->val[k] = (1.0 - t) * a->val[k] + t * b->val[k];
    out->val[3] = 1.0;
}

/*
 * cubic_split -- Split one cubic Bezier segment (control points p0..p3) at t = 1/2.
 *
 * Outputs eight control points: L0..L3 define the left sub-curve on [0,1/2], R0..R3 the right
 * sub-curve on [1/2,1], with L3=R0 equal to the point on the curve at t=1/2.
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
 * bezier_surface_split_u -- Split the patch along the u parameter: each column of four control points
 * becomes a split cubic; results fill left and right 4x4 patches.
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
 * bezier_surface_split_v -- Split the patch along the v parameter (rows of four control points).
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
 * emit_edge_line -- Append one line segment between two 3D points to the module list.
 */
static void emit_edge_line(Module *md, const Point *a, const Point *b) {
    Line L;
    line_set(&L, *a, *b);
    module_line(md, &L);
}

/*
 * emit_patch_triangles -- For a leaf 4x4 control net, walk the 3x3 quad cells; each quad is split into
 * two triangles with a diagonal; emit polygon records and duplicate edges as lines.
 */
static void emit_patch_triangles(Module *md, const BezierSurface *b) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            Point q00, q10, q11, q01;
            point_copy(&q00, &b->p[i][j]);
            point_copy(&q10, &b->p[i][j + 1]);
            point_copy(&q11, &b->p[i + 1][j + 1]);
            point_copy(&q01, &b->p[i + 1][j]);
            Point t1[3], t2[3];
            point_copy(&t1[0], &q00);
            point_copy(&t1[1], &q10);
            point_copy(&t1[2], &q11);
            point_copy(&t2[0], &q00);
            point_copy(&t2[1], &q11);
            point_copy(&t2[2], &q01);
            Polygon *p1 = polygon_createp(3, t1);
            Polygon *p2 = polygon_createp(3, t2);
            if (p1)
                module_polygon(md, p1);
            if (p2)
                module_polygon(md, p2);
            emit_edge_line(md, &q00, &q10);
            emit_edge_line(md, &q10, &q11);
            emit_edge_line(md, &q11, &q00);
            emit_edge_line(md, &q00, &q11);
            emit_edge_line(md, &q11, &q01);
            emit_edge_line(md, &q01, &q00);
        }
    }
}

/*
 * module_bezier_surface_tri_rec -- Recursive quadtree: split u then each half in v, four children.
 */
static void module_bezier_surface_tri_rec(Module *md, const BezierSurface *patch, int depth, int maxDepth) {
    if (depth >= maxDepth) {
        emit_patch_triangles(md, patch);
        return;
    }
    BezierSurface L, R, LT, LB, RT, RB;
    bezier_surface_split_u(patch, &L, &R);
    bezier_surface_split_v(&L, &LT, &LB);
    bezier_surface_split_v(&R, &RT, &RB);
    module_bezier_surface_tri_rec(md, &LT, depth + 1, maxDepth);
    module_bezier_surface_tri_rec(md, &LB, depth + 1, maxDepth);
    module_bezier_surface_tri_rec(md, &RT, depth + 1, maxDepth);
    module_bezier_surface_tri_rec(md, &RB, depth + 1, maxDepth);
}

/*
 * module_bezierSurfaceTriangles -- Public API: tessellate a bicubic Bezier patch into triangle polygons.
 *
 * If divisions <= 0, tessellates the current 4x4 control net once without recursive splitting.
 * Otherwise recursively subdivides the patch in (u,v) exactly divisions times (same strategy as
 * module_bezierSurface in bezier.c), then for each leaf patch emits two triangles per 3x3 quad cell
 * via polygon_createp(3,...) and module_polygon, plus duplicate edges module_line for visibility.
 *
 * Parameters:
 *   m         -- Target module list (must be non-NULL).
 *   b         -- Surface control points (must be non-NULL).
 *   divisions -- Non-negative subdivision depth; higher values yield finer meshes.
 */
void module_bezierSurfaceTriangles(Module *m, BezierSurface *b, int divisions) {
    if (!m || !b)
        return;
    if (divisions <= 0) {
        emit_patch_triangles(m, b);
        return;
    }
    module_bezier_surface_tri_rec(m, b, 0, divisions);
}
