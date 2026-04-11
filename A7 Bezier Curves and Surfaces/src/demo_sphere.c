/*
 * Assignment7: Bezier Curves and Surfaces
 * Name: Aria
 *
 * Demonstration program: latitude/longitude sphere wireframe (module_sphere). Output image/sphere_demo.ppm.
 */

#include "graphics.h"
#include <math.h>
#include <stdio.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/*
 * main -- Render sphere with 18 slices and 12 stacks under orthographic projection.
 */
int main(void) {
    int cols = 700, rows = 520;
    Image *src = image_create(rows, cols);
    if (!src)
        return 1;
    image_fillrgb(src, 0.04f, 0.05f, 0.09f);

    Matrix vtm, gtm;
    matrix_setViewOrtho3D(&vtm, cols, rows, -3.0, 3.0, -3.0, 3.0, -20.0, 20.0);
    matrix_identity(&gtm);
    matrix_rotateX(&gtm, cos(M_PI / 8.0), sin(M_PI / 8.0));
    matrix_rotateY(&gtm, cos(-M_PI / 6.0), sin(-M_PI / 6.0));

    DrawState *ds = drawstate_create();
    Color linec;
    color_set(&linec, 0.55f, 0.88f, 0.65f);
    drawstate_setColor(ds, linec);
    ds->bodyWidth = 1.6f;

    Module *scene = module_create();
    module_sphere(scene, 18, 12);

    module_draw(scene, &vtm, &gtm, ds, NULL, src);
    image_write(src, "image/sphere_demo.ppm");
    printf("Wrote image/sphere_demo.ppm\n");

    module_delete(scene);
    drawstate_free(ds);
    image_free(src);
    return 0;
}
