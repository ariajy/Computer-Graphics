/*
 * Assignment7: Bezier Curves and Surfaces
 * Name: Aria
 *
 * DrawState holds current drawing attributes (line color, body/surface colors, shading mode,
 * line width) used by module_draw when traversing the scene graph.
 */

#include "graphics.h"
#include <stdlib.h>

/*
 * drawstate_create -- Allocate and initialize a DrawState with safe defaults.
 *
 * Returns:
 *   Pointer to a new DrawState, or NULL if allocation fails.
 *
 * Default color is white; shading is ShadeFrame; body width is 1.0.
 */
DrawState *drawstate_create(void) {
    DrawState *s = (DrawState *)calloc(1, sizeof(DrawState));
    if (!s)
        return NULL;
    color_set(&s->color, 1.0f, 1.0f, 1.0f);
    color_set(&s->flatColor, 1.0f, 1.0f, 1.0f);
    color_set(&s->body, 1.0f, 1.0f, 1.0f);
    color_set(&s->surface, 1.0f, 1.0f, 1.0f);
    s->surfaceCoeff = 0.0f;
    s->shade = ShadeFrame;
    s->zBufferFlag = 1;
    point_set3D(&s->viewer, 0.0, 0.0, 0.0);
    s->bodyWidth = 1.0f;
    return s;
}

/*
 * drawstate_free -- Release the DrawState structure allocated by drawstate_create.
 */
void drawstate_free(DrawState *s) {
    free(s);
}

/*
 * drawstate_setColor -- Set the primary drawing color used for lines and polygons.
 */
void drawstate_setColor(DrawState *s, Color c) {
    s->color = c;
}

/*
 * drawstate_setBody -- Set the body material color (for future shading extensions).
 */
void drawstate_setBody(DrawState *s, Color c) {
    s->body = c;
}

/*
 * drawstate_setSurface -- Set the surface highlight color (for future shading extensions).
 */
void drawstate_setSurface(DrawState *s, Color c) {
    s->surface = c;
}

/*
 * drawstate_setSurfaceCoeff -- Set surface coefficient for specular-like terms (reserved).
 */
void drawstate_setSurfaceCoeff(DrawState *s, float f) {
    s->surfaceCoeff = f;
}

void drawstate_setZBuffer(DrawState *s, int flag) {
    if (s)
        s->zBufferFlag = flag;
}

/*
 * drawstate_copy -- Bitwise copy of the entire DrawState structure.
 */
void drawstate_copy(DrawState *to, DrawState *from) {
    *to = *from;
}
