/*
 * Assignment 6: Hirechical Modeling
 * Name: Aria
 */

/*
 * cube_demo.c — required blue wireframe cube: orthographic 3D view, rotated cube via module_cube.
 */
/* Blue 3D unit cube outline (module_cube) */
#include "graphics.h"
#include <math.h>
#include <stdio.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/* Allocates image, sets VTM/GTM, builds one module with rotations and module_cube, writes PPM. */
int main(void) {
    int cols = 600;
    int rows = 600;
    Image img;
    image_alloc(&img, rows, cols);
    Color bg = {{0.0f, 0.0f, 0.0f}};
    image_clear(&img, &bg);

    Matrix vtm;
    matrix_setViewOrtho3D(&vtm, cols, rows, -3.0, 3.0, -3.0, 3.0, -5.0, 5.0);

    Matrix gtm;
    matrix_identity(&gtm);

    DrawState ds;
    drawstate_init(&ds);

    Module *root = module_create();
    module_insertIdentity(root);
    module_insertRotateY(root, M_PI / 5.0);
    module_insertRotateX(root, M_PI / 7.0);
    module_color(root, 0.15f, 0.45f, 1.0f);
    module_bodyWidth(root, 2.0f);
    module_cube(root);

    module_draw(root, &vtm, &gtm, &ds, NULL, &img);
    image_write(&img, "output/cube_blue.ppm");
    printf("Wrote output/cube_blue.ppm\n");

    module_delete(root);
    image_free(&img);
    return 0;
}
