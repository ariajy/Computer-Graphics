/*
 * Assignment7: Bezier Curves and Surfaces
 * Name: Aria
 *
 * Creative scene: single orange 3D Bezier curve drawn via module_bezierCurve with orthographic
 * projection. Output: image/my_bezier.ppm (hierarchical modeling / module list demonstration).
 */

#include "graphics.h"
#include <stdio.h>

/*
 * main -- Set control points, build module, render, write PPM.
 */
int main(void) {
    int cols = 600, rows = 450;
    Image *src = image_create(rows, cols);
    if (!src)
        return 1;
    image_fillrgb(src, 0.08f, 0.09f, 0.12f);

    Matrix vtm, gtm;
    matrix_identity(&gtm);
    matrix_setViewOrtho3D(&vtm, cols, rows, -3.0, 3.0, -2.25, 2.25, -5.0, 5.0);

    DrawState *ds = drawstate_create();
    Color white;
    color_set(&white, 1.0f, 1.0f, 1.0f);
    drawstate_setColor(ds, white);
    ds->bodyWidth = 2.2f;

    Point p[4];
    point_set3D(&p[0], -2.4, -0.45, 0.0);
    point_set3D(&p[1], -1.1, 1.35, 0.0);
    point_set3D(&p[2], 1.05, 1.05, 0.0);
    point_set3D(&p[3], 2.45, -0.35, 0.0);

    BezierCurve bc;
    bezierCurve_set(&bc, p);

    Module *root = module_create();
    Color c;
    color_set(&c, 0.95f, 0.55f, 0.2f);
    module_color(root, &c);
    module_bezierCurve(root, &bc, 4);

    module_draw(root, &vtm, &gtm, ds, NULL, src);

    image_write(src, "image/my_bezier.ppm");
    printf("Wrote image/my_bezier.ppm\n");

    module_delete(root);
    drawstate_free(ds);
    image_free(src);
    return 0;
}
