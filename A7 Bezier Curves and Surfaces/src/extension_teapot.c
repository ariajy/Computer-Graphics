/*
 * Assignment7: Bezier Curves and Surfaces
 * Name: Aria
 *
 * Extension: render the Utah teapot from 32 bicubic Bezier patches (module_teapot, subdivision 2).
 * Output: image/teapot_ext.ppm. Demonstrates use of teapot_data.c indices and vertices.
 */

#include "graphics.h"
#include <math.h>
#include <stdio.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/*
 * main -- Place teapot with translate/rotate, orthographic view, write PPM.
 */
int main(void) {
    int cols = 700, rows = 700;
    Image *src = image_create(rows, cols);
    if (!src)
        return 1;
    image_fillrgb(src, 0.02f, 0.02f, 0.05f);

    Matrix vtm, gtm;
    /* Wider frustum than +/-3.5: teapot vertices reach ~3 units; after X/Y rotation the
     * axis-aligned extent can exceed 3.5 and Liang-Barsky clips all segments (black image). */
    matrix_setViewOrtho3D(&vtm, cols, rows, -6.0, 6.0, -6.0, 6.0, -50.0, 50.0);
    matrix_identity(&gtm);
    matrix_translate(&gtm, 0.0, -1.2, 0.0);
    matrix_rotateX(&gtm, cos(-M_PI / 2.4), sin(-M_PI / 2.4));
    matrix_rotateY(&gtm, cos(M_PI / 5.0), sin(M_PI / 5.0));

    DrawState *ds = drawstate_create();
    Color c;
    color_set(&c, 0.85f, 0.82f, 0.55f);
    drawstate_setColor(ds, c);
    ds->bodyWidth = 1.2f;

    Module *scene = module_create();
    module_identity(scene);
    module_color(scene, &c);
    module_teapot(scene, 2);

    module_draw(scene, &vtm, &gtm, ds, NULL, src);
    if (image_write(src, "image/teapot_ext.ppm") != 0) {
        fprintf(stderr, "Failed to write image/teapot_ext.ppm (run from project root so image/ exists).\n");
        module_delete(scene);
        drawstate_free(ds);
        image_free(src);
        return 1;
    }
    printf("Wrote image/teapot_ext.ppm (Teapot, subdivision 2)\n");

    module_delete(scene);
    drawstate_free(ds);
    image_free(src);
    return 0;
}
