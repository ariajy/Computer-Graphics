/*
 * Assignment 6: Hirechical Modeling
 * Name: Aria
 */

/*
 * drawstate.c — default colors, line width, point size, and a minimal Lighting placeholder.
 * DrawState is copied when descending into child modules so attributes do not leak upward.
 */

#include "graphics.h"
#include <stdlib.h>

/* Sets an RGB color (float components, typically 0..1). */
void color_set(Color *c, float r, float g, float b) {
    c->r = r;
    c->g = g;
    c->b = b;
}

/*
 * Resets ds to white body/edge/color, unit width and point size, wireframe shading.
 */
void drawstate_init(DrawState *ds) {
    color_set(&ds->color, 1.0f, 1.0f, 1.0f);
    color_set(&ds->bodyColor, 1.0f, 1.0f, 1.0f);
    color_set(&ds->edgeColor, 1.0f, 1.0f, 1.0f);
    ds->bodyWidth = 1.0f;
    ds->pointSize = 1.0f;
    ds->shade = ShadeFrame;
}

/* Struct assignment — duplicates every field of DrawState. */
void drawstate_copy(DrawState *dst, const DrawState *src) {
    *dst = *src;
}

/* Heap-allocates a DrawState and initializes it; returns NULL if malloc fails. */
DrawState *drawstate_create(void) {
    DrawState *ds = (DrawState *)malloc(sizeof(DrawState));
    if (ds) {
        drawstate_init(ds);
    }
    return ds;
}

/* Sets color, bodyColor, and edgeColor together (NULL-safe). */
void drawstate_setColor(DrawState *ds, Color c) {
    if (!ds) {
        return;
    }
    ds->color = c;
    ds->bodyColor = c;
    ds->edgeColor = c;
}

/* Placeholder for future lighting; assignment passes NULL into module_draw. */
void lighting_init(Lighting *L, int nLights) {
    L->nLights = nLights;
}
