/*
 * Assignment7: Bezier Curves and Surfaces
 * Name: Aria
 *
 * Creative portfolio image 1: Bezier curve, Bezier saddle surface, cylinder, pyramid, and sphere
 * in one orthographic scene. Writes image/portfolio_scene.ppm.
 */

#include "graphics.h"
#include <math.h>
#include <stdio.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/*
 * main -- Assemble modules with colors and transforms, then module_draw and image_write.
 */
int main(void) {
    int cols = 900, rows = 650;
    Image *src = image_create(rows, cols);
    if (!src)
        return 1;
    image_fillrgb(src, 0.03f, 0.04f, 0.07f);

    Matrix vtm, gtm;
    matrix_setViewOrtho3D(&vtm, cols, rows, -4.5, 4.5, -3.5, 3.5, -25.0, 25.0);
    matrix_identity(&gtm);
    matrix_rotateX(&gtm, cos(-0.35), sin(-0.35));
    matrix_rotateY(&gtm, cos(0.5), sin(0.5));

    DrawState *ds = drawstate_create();
    drawstate_setColor(ds, (Color){ {1.0f, 1.0f, 1.0f} });
    ds->bodyWidth = 1.4f;

    Module *root = module_create();

    {
        BezierCurve bc;
        Point cp[4];
        point_set3D(&cp[0], -2.0, 0.0, 0.0);
        point_set3D(&cp[1], -1.0, 1.2, 0.3);
        point_set3D(&cp[2], 0.5, 1.0, -0.2);
        point_set3D(&cp[3], 2.0, 0.2, 0.0);
        bezierCurve_set(&bc, cp);
        module_identity(root);
        module_translate(root, -2.2, 1.2, 0.0);
        Color cr;
        color_set(&cr, 0.95f, 0.45f, 0.35f);
        module_color(root, &cr);
        module_bezierCurve(root, &bc, 3);
    }

    {
        BezierSurface bs;
        Point g[16];
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                double u = (double)i / 3.0;
                double v = (double)j / 3.0;
                double x = -0.4 + 1.8 * u;
                double z = -0.35 + 1.7 * v;
                double y = 0.95 * u * v + 0.2 * sin(M_PI * u) * sin(M_PI * v);
                point_set3D(&g[i * 4 + j], x, y, z);
            }
        }
        bezierSurface_set(&bs, g);
        module_identity(root);
        module_translate(root, 0.5, -0.8, 0.0);
        Color cg;
        color_set(&cg, 0.72f, 0.38f, 0.92f);
        module_color(root, &cg);
        module_bezierSurface(root, &bs, 3, 0);
    }

    module_identity(root);
    module_translate(root, -3.0, -1.5, 1.0);
    Color cb;
    color_set(&cb, 0.5f, 0.65f, 0.95f);
    module_color(root, &cb);
    module_cylinder(root, 20);

    module_identity(root);
    module_translate(root, 2.5, -1.4, -0.5);
    module_rotateY(root, cos(M_PI / 4.0), sin(M_PI / 4.0));
    Color cy;
    color_set(&cy, 0.9f, 0.75f, 0.35f);
    module_color(root, &cy);
    module_pyramid(root);

    module_identity(root);
    module_translate(root, 0.0, -1.2, -2.0);
    Color cp;
    color_set(&cp, 0.85f, 0.5f, 0.9f);
    module_color(root, &cp);
    module_sphere(root, 14, 10);

    module_draw(root, &vtm, &gtm, ds, NULL, src);
    image_write(src, "image/portfolio_scene.ppm");
    printf("Wrote image/portfolio_scene.ppm\n");

    module_delete(root);
    drawstate_free(ds);
    image_free(src);
    return 0;
}
