/*
 * Assignment7: Bezier Curves and Surfaces
 * Name: Aria
 *
 * 4x4 row-major matrix utilities, 3D affine transforms (translate, rotate, scale), orthographic
 * projection, and composite view matrices (viewport * ortho) for screen mapping.
 */

#include "graphics.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

/*
 * matrix_print -- Debug helper: print all 16 entries to fp (or stdout).
 */
void matrix_print(Matrix *m, FILE *fp) {
    if (!fp)
        fp = stdout;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++)
            fprintf(fp, "%10.5f ", m->m[i][j]);
        fprintf(fp, "\n");
    }
    fprintf(fp, "\n");
}

/*
 * matrix_clear -- Set the entire matrix to zero.
 */
void matrix_clear(Matrix *m) {
    memset(m->m, 0, sizeof(m->m));
}

/*
 * matrix_identity -- Load the 4x4 identity matrix.
 */
void matrix_identity(Matrix *m) {
    matrix_clear(m);
    for (int i = 0; i < 4; i++)
        m->m[i][i] = 1.0;
}

/*
 * matrix_get -- Read one element at row r, column c (0-based).
 */
double matrix_get(Matrix *m, int r, int c) {
    return m->m[r][c];
}

/*
 * matrix_set -- Write one element at (r, c).
 */
void matrix_set(Matrix *m, int r, int c, double v) {
    m->m[r][c] = v;
}

/*
 * matrix_copy -- Copy src into dest.
 */
void matrix_copy(Matrix *dest, const Matrix *src) {
    memcpy(dest->m, src->m, sizeof(src->m));
}

/*
 * matrix_transpose -- Replace m with its transpose in place.
 */
void matrix_transpose(Matrix *m) {
    Matrix t;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            t.m[i][j] = m->m[j][i];
    matrix_copy(m, &t);
}

/*
 * matrix_multiply -- Compute left * right in column-vector convention (M * p).
 */
void matrix_multiply(const Matrix *left, const Matrix *right, Matrix *m) {
    Matrix r;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            r.m[i][j] = 0.0;
            for (int k = 0; k < 4; k++)
                r.m[i][j] += left->m[i][k] * right->m[k][j];
        }
    }
    matrix_copy(m, &r);
}

/*
 * matrix_xformPoint -- multiply matrix m by homogeneous point p, result in q.
 */
void matrix_xformPoint(const Matrix *m, const Point *p, Point *q) {
    Point r;
    for (int i = 0; i < 4; i++) {
        r.val[i] = 0.0;
        for (int j = 0; j < 4; j++)
            r.val[i] += m->m[i][j] * p->val[j];
    }
    point_copy(q, &r);
}

/*
 * premultiply -- Left-multiply current matrix m by op: m <- op * m (used for local transform order).
 */
static void premultiply(Matrix *m, const Matrix *op) {
    Matrix tmp;
    matrix_multiply(op, m, &tmp);
    matrix_copy(m, &tmp);
}

/*
 * matrix_translate2D -- Append a 2D translation in homogeneous coordinates (x,y plane).
 */
void matrix_translate2D(Matrix *m, double tx, double ty) {
    Matrix t;
    matrix_identity(&t);
    t.m[0][3] = tx;
    t.m[1][3] = ty;
    premultiply(m, &t);
}

/*
 * matrix_scale2D -- 2D scaling about the origin in x and y.
 */
void matrix_scale2D(Matrix *m, double sx, double sy) {
    Matrix s;
    matrix_identity(&s);
    s.m[0][0] = sx;
    s.m[1][1] = sy;
    premultiply(m, &s);
}

/*
 * matrix_rotateZ -- Rotation in the xy-plane; cth and sth are cos/sin of the angle.
 */
void matrix_rotateZ(Matrix *m, double cth, double sth) {
    Matrix r;
    matrix_identity(&r);
    r.m[0][0] = cth;
    r.m[0][1] = -sth;
    r.m[1][0] = sth;
    r.m[1][1] = cth;
    premultiply(m, &r);
}

/*
 * matrix_shear2D -- 2D shear: x' = x + shx*y, y' = y + shy*x in the upper 2x2 block.
 */
void matrix_shear2D(Matrix *m, double shx, double shy) {
    Matrix sh;
    matrix_identity(&sh);
    sh.m[0][1] = shx;
    sh.m[1][0] = shy;
    premultiply(m, &sh);
}

/*
 * matrix_translate -- 3D translation (tx, ty, tz) in the fourth column.
 */
void matrix_translate(Matrix *m, double tx, double ty, double tz) {
    Matrix t;
    matrix_identity(&t);
    t.m[0][3] = tx;
    t.m[1][3] = ty;
    t.m[2][3] = tz;
    premultiply(m, &t);
}

/*
 * matrix_scale -- Scale x, y, z independently.
 */
void matrix_scale(Matrix *m, double sx, double sy, double sz) {
    Matrix s;
    matrix_identity(&s);
    s.m[0][0] = sx;
    s.m[1][1] = sy;
    s.m[2][2] = sz;
    premultiply(m, &s);
}

/*
 * matrix_rotateX -- Rotation about the X axis (yz plane rotates).
 */
void matrix_rotateX(Matrix *m, double cth, double sth) {
    Matrix r;
    matrix_identity(&r);
    r.m[1][1] = cth;
    r.m[1][2] = -sth;
    r.m[2][1] = sth;
    r.m[2][2] = cth;
    premultiply(m, &r);
}

/*
 * matrix_rotateY -- Rotation about the Y axis.
 */
void matrix_rotateY(Matrix *m, double cth, double sth) {
    Matrix r;
    matrix_identity(&r);
    r.m[0][0] = cth;
    r.m[0][2] = sth;
    r.m[2][0] = -sth;
    r.m[2][2] = cth;
    premultiply(m, &r);
}

/*
 * matrix_shearZ -- Shear x and y by z (for oblique projections, etc.).
 */
void matrix_shearZ(Matrix *m, double shx, double shy) {
    Matrix sh;
    matrix_identity(&sh);
    sh.m[0][2] = shx;
    sh.m[1][2] = shy;
    premultiply(m, &sh);
}

/*
 * matrix_perspective -- Simple perspective divide setup: row 1/d in column affecting z.
 */
void matrix_perspective(Matrix *m, double d) {
    Matrix p;
    matrix_identity(&p);
    p.m[3][2] = 1.0 / d;
    premultiply(m, &p);
}

/*
 * matrix_setOrtho -- OpenGL-style orthographic matrix: maps [left,right]x[bottom,top]x[near,far] to
 * normalized clip volume (depth along z).
 */
static void matrix_setOrtho(Matrix *m, double left, double right, double bottom, double top, double nearp,
                            double farp) {
    matrix_identity(m);
    m->m[0][0] = 2.0 / (right - left);
    m->m[1][1] = 2.0 / (top - bottom);
    m->m[2][2] = -2.0 / (farp - nearp);
    m->m[0][3] = -(right + left) / (right - left);
    m->m[1][3] = -(top + bottom) / (top - bottom);
    m->m[2][3] = -(farp + nearp) / (farp - nearp);
}

/*
 * matrix_setViewOrtho3D -- Build VTM = viewport * ortho for an image of size cols x rows.
 *
 * The ortho frustum is given by axis-aligned bounds in world units; near/far are depth clipping.
 * The viewport flips y so image row 0 appears at the top of the screen.
 */
void matrix_setViewOrtho3D(Matrix *vtm, int cols, int rows, double left, double right, double bottom,
                           double top, double nearp, double farp) {
    Matrix ortho, viewport, tmp;
    matrix_setOrtho(&ortho, left, right, bottom, top, nearp, farp);
    matrix_identity(&viewport);
    viewport.m[0][0] = (double)cols / 2.0;
    viewport.m[0][3] = (double)cols / 2.0;
    viewport.m[1][1] = -(double)rows / 2.0;
    viewport.m[1][3] = (double)rows / 2.0;
    matrix_multiply(&viewport, &ortho, &tmp);
    matrix_copy(vtm, &tmp);
}

/*
 * matrix_setView2D -- Placeholder (identity); 2D view expansion reserved.
 */
void matrix_setView2D(Matrix *vtm, View2D *view) {
    (void)view;
    matrix_identity(vtm);
}

/*
 * matrix_setView3D -- Full camera: translate VRP, rotate to u,v,n frame, ortho, viewport.
 */
void matrix_setView3D(Matrix *vtm, View3D *view) {
    Vector u, v, n;
    vector_copy(&n, &view->vpn);
    vector_normalize(&n);

    vector_cross(&view->vup, &n, &u);
    if (vector_length(&u) < 1e-9) {
        vector_set(&u, 1.0, 0.0, 0.0);
    } else {
        vector_normalize(&u);
    }
    vector_cross(&n, &u, &v);
    vector_normalize(&v);

    Matrix R, T, tmp1, tmp2, ortho, viewport;

    matrix_identity(&T);
    T.m[0][3] = -view->vrp.val[0];
    T.m[1][3] = -view->vrp.val[1];
    T.m[2][3] = -view->vrp.val[2];

    matrix_identity(&R);
    R.m[0][0] = u.val[0];
    R.m[0][1] = u.val[1];
    R.m[0][2] = u.val[2];
    R.m[1][0] = v.val[0];
    R.m[1][1] = v.val[1];
    R.m[1][2] = v.val[2];
    R.m[2][0] = n.val[0];
    R.m[2][1] = n.val[1];
    R.m[2][2] = n.val[2];

    matrix_multiply(&R, &T, &tmp1);

    double left = -view->du;
    double right = view->du;
    double bottom = -view->dv;
    double top = view->dv;
    double nearp = view->f > 1e-9 ? view->f : 0.01;
    double farp = view->b > nearp ? view->b : nearp + 10.0;
    if (farp <= nearp) {
        nearp = 0.1;
        farp = 100.0;
    }

    matrix_setOrtho(&ortho, left, right, bottom, top, nearp, farp);

    matrix_identity(&viewport);
    viewport.m[0][0] = (double)view->screenx / 2.0;
    viewport.m[0][3] = (double)view->screenx / 2.0;
    viewport.m[1][1] = -(double)view->screeny / 2.0;
    viewport.m[1][3] = (double)view->screeny / 2.0;

    matrix_multiply(&ortho, &tmp1, &tmp2);
    matrix_multiply(&viewport, &tmp2, vtm);

    (void)view->d;
}

/*
 * matrix_rotateXYZ -- Install an arbitrary 3x3 rotation (columns u, v, w) into the upper-left
 * block and premultiply m.
 */
void matrix_rotateXYZ(Matrix *m, Vector *u, Vector *v, Vector *w) {
    Matrix r;
    matrix_identity(&r);
    r.m[0][0] = u->val[0];
    r.m[0][1] = u->val[1];
    r.m[0][2] = u->val[2];
    r.m[1][0] = v->val[0];
    r.m[1][1] = v->val[1];
    r.m[1][2] = v->val[2];
    r.m[2][0] = w->val[0];
    r.m[2][1] = w->val[1];
    r.m[2][2] = w->val[2];
    premultiply(m, &r);
}
