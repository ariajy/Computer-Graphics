/*
 * Polyline: chain of segments with optional z-buffer (via Line).
 */

#include "graphics.h"
#include <stdlib.h>

Polyline *polyline_create(void) {
    Polyline *pl = (Polyline *)calloc(1, sizeof(Polyline));
    if (pl)
        pl->zBuffer = 1;
    return pl;
}

void polyline_free(Polyline *pl) {
    if (!pl)
        return;
    free(pl->vertex);
    free(pl);
}

void polyline_clear(Polyline *pl) {
    if (!pl)
        return;
    free(pl->vertex);
    pl->vertex = NULL;
    pl->numVertex = 0;
}

void polyline_set(Polyline *pl, int numV, Point *vlist) {
    if (!pl || numV <= 0 || !vlist)
        return;
    free(pl->vertex);
    pl->vertex = (Point *)malloc(sizeof(Point) * (size_t)numV);
    if (!pl->vertex) {
        pl->numVertex = 0;
        return;
    }
    pl->numVertex = numV;
    for (int i = 0; i < numV; i++)
        point_copy(&vlist[i], &pl->vertex[i]);
}

void polyline_zBuffer(Polyline *pl, int flag) {
    if (pl)
        pl->zBuffer = flag;
}

void polyline_draw(Polyline *pl, Image *src, Color c) {
    if (!pl || !pl->vertex || pl->numVertex < 2 || !src)
        return;
    for (int i = 0; i < pl->numVertex - 1; i++) {
        Line L;
        line_set(&L, pl->vertex[i], pl->vertex[i + 1]);
        line_zBuffer(&L, pl->zBuffer);
        line_draw(&L, src, c);
    }
}
