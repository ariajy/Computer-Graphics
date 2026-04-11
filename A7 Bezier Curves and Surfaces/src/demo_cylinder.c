/*
 * Assignment7: Bezier Curves and Surfaces
 * Name: Aria
 *
 * Demonstration program: wireframe cylinder primitive (module_cylinder) with orthographic view
 * and mild X/Y rotation. Writes image/cylinder_demo.ppm.
 */

#include "graphics.h"
#include <math.h>
#include <stdio.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/*
 * main -- Single-frame render of a subdivided cylinder.
 */
int main(void) {
    int cols = 700, rows = 520;
    Image *src = image_create(rows, cols);
    if (!src)
        return 1;
    image_fillrgb(src, 0.04f, 0.05f, 0.08f);

    Matrix vtm, gtm;
    matrix_setViewOrtho3D(&vtm, cols, rows, -3.0, 3.0, -3.0, 3.0, -20.0, 20.0);
    matrix_identity(&gtm);
    matrix_rotateX(&gtm, cos(-M_PI / 7.0), sin(-M_PI / 7.0));
    matrix_rotateY(&gtm, cos(M_PI / 5.0), sin(M_PI / 5.0));

    DrawState *ds = drawstate_create();
    Color linec;
    color_set(&linec, 0.4f, 0.75f, 0.95f);
    drawstate_setColor(ds, linec);
    ds->bodyWidth = 2.0f;

    Module *scene = module_create();
    module_cylinder(scene, 24);

    module_draw(scene, &vtm, &gtm, ds, NULL, src);
    image_write(src, "image/cylinder_demo.ppm");
    printf("Wrote image/cylinder_demo.ppm\n");

    module_delete(scene);
    drawstate_free(ds);
    image_free(src);
    return 0;
}
