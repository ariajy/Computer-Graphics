/*
 * Assignment 6: Hirechical Modeling
 * Name: Aria
 */

/*
 * matrix.c — 4x4 homogeneous transforms, view/projection setup, and point/vector helpers.
 * Matrices use row i, column j indexing in m[i][j]. matrix_multiply computes out = a * b.
 */

#include "graphics.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/* Prints m as a 4x4 grid with fixed-width floats (debug). */
void matrix_print(const Matrix *m) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++)
            printf("%12.6f ", m->m[i][j]);
        printf("\n");
    }
}

/* Prints m with pipe borders and 3 decimal places (matches course reference logs). */
void matrix_print_pipes(const Matrix *m) {
    for (int i = 0; i < 4; i++) {
        printf("| ");
        for (int j = 0; j < 4; j++)
            printf("%.3f ", m->m[i][j]);
        printf("|\n");
    }
}

/* Sets m to the 4x4 identity matrix. */
void matrix_identity(Matrix *m) {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            m->m[i][j] = (i == j) ? 1.0 : 0.0;
}

/* Sets every entry of m to zero. */
void matrix_clear(Matrix *m) {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            m->m[i][j] = 0.0;
}

/* Copies all 16 entries from src into dst. */
void matrix_copy(const Matrix *src, Matrix *dst) {
    memcpy(dst->m, src->m, sizeof(src->m));
}

/*
 * Matrix product: out = a * b (standard matrix multiplication).
 * Safe if out overlaps a or b only through the temporary r inside this function.
 */
void matrix_multiply(const Matrix *a, const Matrix *b, Matrix *out) {
    Matrix r;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            r.m[i][j] = 0.0;
            for (int k = 0; k < 4; k++)
                r.m[i][j] += a->m[i][k] * b->m[k][j];
        }
    }
    *out = r;
}

/* Builds a pure translation matrix with components (tx, ty, tz) in the last column. */
void matrix_translate(Matrix *m, double tx, double ty, double tz) {
    matrix_identity(m);
    m->m[0][3] = tx;
    m->m[1][3] = ty;
    m->m[2][3] = tz;
}

/* Builds a scale matrix with diagonal (sx, sy, sz). */
void matrix_scale(Matrix *m, double sx, double sy, double sz) {
    matrix_identity(m);
    m->m[0][0] = sx;
    m->m[1][1] = sy;
    m->m[2][2] = sz;
}

/* 2D shear: x' = x + shx*y, y' = shy*x + y (z,w unchanged). */
void matrix_shear2D(Matrix *m, double shx, double shy) {
    matrix_identity(m);
    m->m[0][1] = shx;
    m->m[1][0] = shy;
}

/* Rotation about the +Z axis by radians (XY plane). */
void matrix_rotateZ(Matrix *m, double radians) {
    double c = cos(radians);
    double s = sin(radians);
    matrix_identity(m);
    m->m[0][0] = c;
    m->m[0][1] = -s;
    m->m[1][0] = s;
    m->m[1][1] = c;
}

/* Rotation about the +X axis by radians (affects Y and Z). */
void matrix_rotateX(Matrix *m, double radians) {
    double c = cos(radians);
    double s = sin(radians);
    matrix_identity(m);
    m->m[1][1] = c;
    m->m[1][2] = -s;
    m->m[2][1] = s;
    m->m[2][2] = c;
}

/* Rotation about the +Y axis by radians (affects X and Z). */
void matrix_rotateY(Matrix *m, double radians) {
    double c = cos(radians);
    double s = sin(radians);
    matrix_identity(m);
    m->m[0][0] = c;
    m->m[0][2] = s;
    m->m[2][0] = -s;
    m->m[2][2] = c;
}

/* Same as matrix_rotateZ — convenience alias for 2D work. */
void matrix_rotate2D(Matrix *m, double radians) {
    matrix_rotateZ(m, radians);
}

/*
 * OpenGL-style perspective projection matrix from vertical FOV (degrees), aspect ratio,
 * and near/far clip distances. Clears m then fills the standard frustum form.
 */
void matrix_perspective(Matrix *m, double fovy_deg, double aspect, double znear,
                        double zfar) {
    double fovy = fovy_deg * M_PI / 180.0;
    double f = 1.0 / tan(fovy * 0.5);
    matrix_clear(m);
    m->m[0][0] = f / aspect;
    m->m[1][1] = f;
    m->m[2][2] = (zfar + znear) / (znear - zfar);
    m->m[2][3] = (2.0 * zfar * znear) / (znear - zfar);
    m->m[3][2] = -1.0;
    m->m[3][3] = 0.0;
}

/*
 * 2D view: maps world axis-aligned box [minx,maxx]×[miny,maxy] to pixel columns×rows.
 * Y is flipped (screen Y grows downward) via a negative scale and a row translate.
 */
void matrix_setView2D_bounds(Matrix *vtm, int cols, int rows,
                             double minx, double maxx, double miny, double maxy) {
    matrix_identity(vtm);
    double sx = (double)cols / (maxx - minx);
    double sy = (double)rows / (maxy - miny);
    Matrix t1, s, t2, tmp;
    matrix_translate(&t1, -minx, -miny, 0.0);
    matrix_scale(&s, sx, -sy, 1.0);
    matrix_translate(&t2, 0.0, (double)rows, 0.0);
    matrix_multiply(&s, &t1, &tmp);
    matrix_multiply(&t2, &tmp, vtm);
}

/*
 * 2D view with x in [-1,1] and y range chosen so aspect ratio matches cols:rows.
 */
void matrix_setView2D_aspect(Matrix *vtm, int cols, int rows) {
    double minx = -1.0;
    double maxx = 1.0;
    double span = maxx - minx;
    double miny = -span * (double)rows / (2.0 * (double)cols);
    double maxy = -miny;
    matrix_setView2D_bounds(vtm, cols, rows, minx, maxx, miny, maxy);
}

/* Fills a View2D struct from center (vrp), half-width dx, x-axis direction, and resolution. */
void view2D_set(View2D *view, Point *vrp, double dx, Vector *xaxis, int screenx,
                int screeny) {
    point_copy(&view->vrp, vrp);
    point_copy(&view->x, xaxis);
    view->dx = dx;
    view->screenx = screenx;
    view->screeny = screeny;
}

/* Builds vtm from a View2D: centered window with correct aspect from dx and screen size. */
void matrix_setView2D_view(Matrix *vtm, View2D *view) {
    double dx = view->dx;
    double dy = dx * (double)view->screeny / (double)view->screenx;
    double minx = view->vrp.val[0] - dx * 0.5;
    double maxx = view->vrp.val[0] + dx * 0.5;
    double miny = view->vrp.val[1] - dy * 0.5;
    double maxy = view->vrp.val[1] + dy * 0.5;
    matrix_setView2D_bounds(vtm, view->screenx, view->screeny, minx, maxx, miny, maxy);
}

/* Internal: orthographic projection from view volume to normalized device-style box. */
static void matrix_setOrtho(Matrix *m, double left, double right,
                            double bottom, double top, double nearp, double farp) {
    matrix_identity(m);
    m->m[0][0] = 2.0 / (right - left);
    m->m[1][1] = 2.0 / (top - bottom);
    m->m[2][2] = -2.0 / (farp - nearp);
    m->m[0][3] = -(right + left) / (right - left);
    m->m[1][3] = -(top + bottom) / (top - bottom);
    m->m[2][3] = -(farp + nearp) / (farp - nearp);
}

/*
 * Full 3D orthographic pipeline: ortho clip box then viewport to pixel coords
 * (origin top-left style with Y flipped via negative row scale).
 */
void matrix_setViewOrtho3D(Matrix *vtm, int cols, int rows,
                           double left, double right, double bottom, double top,
                           double nearp, double farp) {
    Matrix ortho, viewport, tmp;
    matrix_setOrtho(&ortho, left, right, bottom, top, nearp, farp);
    matrix_identity(&viewport);
    viewport.m[0][0] = (double)cols / 2.0;
    viewport.m[0][3] = (double)cols / 2.0;
    viewport.m[1][1] = -(double)rows / 2.0;
    viewport.m[1][3] = (double)rows / 2.0;
    matrix_multiply(&viewport, &ortho, &tmp);
    matrix_copy(&tmp, vtm);
}

/* Perspective projection followed by the same pixel viewport as ortho 3D. */
void matrix_setViewPerspective3D(Matrix *vtm, int cols, int rows,
                                 double fovy_deg, double aspect, double znear,
                                 double zfar) {
    Matrix persp, viewport, tmp;
    matrix_perspective(&persp, fovy_deg, aspect, znear, zfar);
    matrix_identity(&viewport);
    viewport.m[0][0] = (double)cols / 2.0;
    viewport.m[0][3] = (double)cols / 2.0;
    viewport.m[1][1] = -(double)rows / 2.0;
    viewport.m[1][3] = (double)rows / 2.0;
    matrix_multiply(&viewport, &persp, &tmp);
    matrix_copy(&tmp, vtm);
}

/* Euclidean length of (x,y,z) in v (ignores w). */
static double vec3_len(const Vector *v) {
    return sqrt(v->val[0] * v->val[0] + v->val[1] * v->val[1] + v->val[2] * v->val[2]);
}

/* Normalizes v in place if length > epsilon; otherwise leaves v unchanged. */
static void vec3_normalize(Vector *v) {
    double len = vec3_len(v);
    if (len > 1e-12) {
        v->val[0] /= len;
        v->val[1] /= len;
        v->val[2] /= len;
    }
}

/* Debug helper: prints one row of a 3D axis as [x y z w]. */
static void print_axis_row(const Vector *v) {
    printf("[ %.3f %.3f %.3f %.3f ] \n", v->val[0], v->val[1], v->val[2], v->val[3]);
}

/*
 * Classic 3D view pipeline (VRP translate, align to UVN, perspective, scale/translate to
 * image). Prints intermediate matrices when used — intended for test6b-style debugging.
 */
void matrix_setView3D(Matrix *vtm, View3D *view) {
    Vector n, u, v;
    Matrix t_vrp, rxyz, t_cop, s_cvv, p, s_img, t_img;
    Matrix tmp1, tmp2;
    double sx, sy;

    point_copy(&n, &view->vpn);
    vec3_normalize(&n);
    point_cross(&view->vup, &n, &u);
    vec3_normalize(&u);
    point_cross(&n, &u, &v);

    matrix_translate(&t_vrp, -view->vrp.val[0], -view->vrp.val[1], -view->vrp.val[2]);
    printf("After VRP translation\n");
    matrix_print_pipes(&t_vrp);
    printf("\n");

    printf("View reference axes\n");
    print_axis_row(&u);
    print_axis_row(&v);
    print_axis_row(&n);
    printf("\n");

    matrix_identity(&rxyz);
    rxyz.m[0][0] = u.val[0];
    rxyz.m[0][1] = u.val[1];
    rxyz.m[0][2] = u.val[2];
    rxyz.m[1][0] = v.val[0];
    rxyz.m[1][1] = v.val[1];
    rxyz.m[1][2] = v.val[2];
    rxyz.m[2][0] = n.val[0];
    rxyz.m[2][1] = n.val[1];
    rxyz.m[2][2] = n.val[2];

    matrix_multiply(&rxyz, &t_vrp, &tmp1);
    printf("After Rxyz\n");
    matrix_print_pipes(&tmp1);
    printf("\n");

    matrix_translate(&t_cop, 0.0, 0.0, view->d);
    matrix_multiply(&t_cop, &tmp1, &tmp2);
    printf("After translating COP to origin\n");
    matrix_print_pipes(&tmp2);
    printf("\n");

    sx = 2.0 * view->d / (view->du * (view->b + view->d));
    sy = 2.0 * view->d / (view->dv * (view->b + view->d));
    matrix_identity(&s_cvv);
    s_cvv.m[0][0] = sx;
    s_cvv.m[1][1] = sy;
    s_cvv.m[2][2] = 1.0 / (view->b + view->d);
    matrix_multiply(&s_cvv, &tmp2, &tmp1);
    printf("After scaling to CVV\n");
    matrix_print_pipes(&tmp1);
    printf("\n");

    matrix_identity(&p);
    p.m[3][2] = (view->b + view->d) / view->d;
    p.m[3][3] = 0.0;
    matrix_multiply(&p, &tmp1, &tmp2);
    printf("After perspective\n");
    matrix_print_pipes(&tmp2);
    printf("\n");

    matrix_identity(&s_img);
    s_img.m[0][0] = -(double)view->screenx * (view->b + view->d) / (2.0 * view->d);
    s_img.m[1][1] = -(double)view->screeny * (view->b + view->d) / (2.0 * view->d);
    matrix_multiply(&s_img, &tmp2, &tmp1);
    printf("After scale to image coords\n");
    matrix_print_pipes(&tmp1);
    printf("\n");

    matrix_translate(&t_img, (double)view->screenx / 2.0, (double)view->screeny / 2.0, 0.0);
    matrix_multiply(&t_img, &tmp1, vtm);
    printf("After final translation to image coords\n");
    matrix_print_pipes(vtm);
    printf("\n");
}

/* Homogeneous point (x,y,z,w). */
void point_set(Point *p, double x, double y, double z, double w) {
    p->val[0] = x;
    p->val[1] = y;
    p->val[2] = z;
    p->val[3] = w;
}

/* Affine point in XY with z=0, w=1. */
void point_set2D(Point *p, double x, double y) {
    point_set(p, x, y, 0.0, 1.0);
}

/* Affine point in XYZ with w=1. */
void point_set3D(Point *p, double x, double y, double z) {
    point_set(p, x, y, z, 1.0);
}

/* Copies all four components. */
void point_copy(Point *to, const Point *from) {
    for (int i = 0; i < 4; i++)
        to->val[i] = from->val[i];
}

/* Dot product of the first three components (typical 3D vector use). */
double point_dot(const Point *a, const Point *b) {
    return a->val[0] * b->val[0] + a->val[1] * b->val[1] + a->val[2] * b->val[2];
}

/* Cross product of 3D parts; writes out with w=0 (vector result). */
void point_cross(const Point *a, const Point *b, Point *out) {
    point_set(out, a->val[1] * b->val[2] - a->val[2] * b->val[1],
              a->val[2] * b->val[0] - a->val[0] * b->val[2],
              a->val[0] * b->val[1] - a->val[1] * b->val[0], 0.0);
}

/* Direction vector (w=0) so translations do not apply. */
void vector_set(Vector *v, double x, double y, double z) {
    point_set(v, x, y, z, 0.0);
}

/* Multiplies p by m, storing the resulting homogeneous point in out (column vector convention). */
void matrix_multPoint(const Matrix *m, const Point *p, Point *out) {
    Point r;
    for (int i = 0; i < 4; i++) {
        r.val[i] = 0.0;
        for (int j = 0; j < 4; j++)
            r.val[i] += m->m[i][j] * p->val[j];
    }
    *out = r;
}
