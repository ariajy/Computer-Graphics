/*
 * Assignment7: Bezier Curves and Surfaces
 * Name: Aria
 *
 * RGB color helpers: store three float components in the Color type used by the rasterizer
 * and drawing state. All components are expected in the range [0, 1] for typical display output.
 */

#include "graphics.h"

/*
 * color_set -- Assign red, green, and blue components to a Color structure.
 *
 * Parameters:
 *   to - Destination Color; existing contents are overwritten.
 *   r, g, b - Red, green, and blue channel values (typically 0.0f to 1.0f).
 *
 * The alpha channel is not stored in this minimal Color type; only c[0..2] are set.
 */
void color_set(Color *to, float r, float g, float b) {
    to->c[0] = r;
    to->c[1] = g;
    to->c[2] = b;
}

/*
 * color_copy -- Deep copy of RGB components from one Color to another.
 *
 * Parameters:
 *   to   - Destination Color pointer.
 *   from - Source Color pointer; must not alias 'to' in a way that breaks copying (here a simple
 *          field copy is sufficient because there are no pointers inside Color).
 */
void color_copy(Color *to, Color *from) {
    to->c[0] = from->c[0];
    to->c[1] = from->c[1];
    to->c[2] = from->c[2];
}
