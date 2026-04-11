/*
 * Assignment7: Bezier Curves and Surfaces
 * Name: Aria
 *
 * 3D vector math implemented on top of the Point/Vector typedef (four components with w=0
 * for directions). Used for view setup, cross products, and normalization.
 */

#include "graphics.h"
#include <math.h>

/*
 * vector_set -- Store a direction as (x, y, z) with w=0 (no translation component).
 */
void vector_set(Vector *v, double x, double y, double z) {
    v->val[0] = x;
    v->val[1] = y;
    v->val[2] = z;
    v->val[3] = 0.0;
}

/*
 * vector_copy -- Copy all four components from src to dest.
 */
void vector_copy(Vector *dest, Vector *src) {
    for (int i = 0; i < 4; i++)
        dest->val[i] = src->val[i];
}

/*
 * vector_dot -- Standard Euclidean dot product using only x, y, z (ignores w).
 */
double vector_dot(Vector *a, Vector *b) {
    return a->val[0] * b->val[0] + a->val[1] * b->val[1] + a->val[2] * b->val[2];
}

/*
 * vector_cross -- Compute a x b into c (right-hand rule). Output w is set to 0.
 */
void vector_cross(Vector *a, Vector *b, Vector *c) {
    c->val[0] = a->val[1] * b->val[2] - a->val[2] * b->val[1];
    c->val[1] = a->val[2] * b->val[0] - a->val[0] * b->val[2];
    c->val[2] = a->val[0] * b->val[1] - a->val[1] * b->val[0];
    c->val[3] = 0.0;
}

/*
 * vector_length -- Euclidean length of the 3D part of the vector.
 */
double vector_length(Vector *v) {
    return sqrt(vector_dot(v, v));
}

/*
 * vector_normalize -- Scale the vector to unit length in place; no-op if length is near zero.
 */
void vector_normalize(Vector *v) {
    double L = vector_length(v);
    if (L < 1e-12)
        return;
    v->val[0] /= L;
    v->val[1] /= L;
    v->val[2] /= L;
}
