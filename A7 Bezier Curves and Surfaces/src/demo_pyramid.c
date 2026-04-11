/*
 * Assignment7: Bezier Curves and Surfaces
 * Name: Aria
 *
 * Demonstration program: square-base pyramid wireframe (module_pyramid). Output image/pyramid_demo.ppm.
 */

#include "graphics.h"
#include <math.h>
#include <stdio.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/*
 * main -- Render pyramid with orthographic projection and rotation for a clear 3/4 view.
 */
int main(void) {
    int cols = 700, rows = 520;
    Image *src = image_create(rows, cols);
    if (!src)
        return 1;
    image_fillrgb(src, 0.05f, 0.06f, 0.1f);

    Matrix vtm, gtm;
    matrix_setViewOrtho3D(&vtm, cols, rows, -3.0, 3.0, -3.0, 3.0, -20.0, 20.0);
    matrix_identity(&gtm);
    matrix_rotateX(&gtm, cos(-M_PI / 6.0), sin(-M_PI / 6.0));
    matrix_rotateY(&gtm, cos(M_PI / 4.5), sin(M_PI / 4.5));

    DrawState *ds = drawstate_create();
    Color linec;
    color_set(&linec, 0.95f, 0.72f, 0.35f);
    drawstate_setColor(ds, linec);
    ds->bodyWidth = 2.0f;

    Module *scene = module_create();
    module_pyramid(scene);

    module_draw(scene, &vtm, &gtm, ds, NULL, src);
    image_write(src, "image/pyramid_demo.ppm");
    printf("Wrote image/pyramid_demo.ppm\n");

    module_delete(scene);
    drawstate_free(ds);
    image_free(src);
    return 0;
}
