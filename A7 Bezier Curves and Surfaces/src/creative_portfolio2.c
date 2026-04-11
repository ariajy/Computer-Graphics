/*
 * Assignment7: Bezier Curves and Surfaces
 * Name: Aria
 *
 * Creative portfolio image 2: alternate camera angles and colors; Bezier curve, saddle surface,
 * cylinder, pyramid, sphere. Writes image/portfolio_scene2.ppm.
 */
#include "graphics.h"
#include <math.h>
#include <stdio.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/*
 * main -- Same object set as portfolio 1 with different view and control points for the curve.
 */
int main(void) {
    int cols = 900, rows = 650;
    Image *src = image_create(rows, cols);
    if (!src)
        return 1;
    image_fillrgb(src, 0.06f, 0.05f, 0.09f);

    Matrix vtm, gtm;
    matrix_setViewOrtho3D(&vtm, cols, rows, -5.0, 5.0, -3.8, 3.8, -30.0, 30.0);
    matrix_identity(&gtm);
    matrix_rotateY(&gtm, cos(-0.55), sin(-0.55));
    matrix_rotateX(&gtm, cos(0.28), sin(0.28));

    DrawState *ds = drawstate_create();
    drawstate_setColor(ds, (Color){ {1.0f, 1.0f, 1.0f} });
    ds->bodyWidth = 1.35f;

    Module *root = module_create();

    {
        BezierCurve bc;
        Point cp[4];
        point_set3D(&cp[0], -1.8, 0.6, 0.5);
        point_set3D(&cp[1], -0.5, 2.0, -0.3);
        point_set3D(&cp[2], 0.8, 1.4, 0.4);
        point_set3D(&cp[3], 2.2, -0.2, -0.2);
        bezierCurve_set(&bc, cp);
        module_identity(root);
        module_translate(root, -3.2, 0.0, 0.0);
        Color cr;
        color_set(&cr, 1.0f, 0.55f, 0.35f);
        module_color(root, &cr);
        module_bezierCurve(root, &bc, 4);
    }

    {
        BezierSurface bs;
        Point g[16];
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                double u = (double)i / 3.0;
                double v = (double)j / 3.0;
                double x = -0.45 + 1.9 * u;
                double z = -0.3 + 1.6 * v;
                double y = 0.95 * u * v + 0.22 * sin(M_PI * u) * sin(M_PI * v);
                point_set3D(&g[i * 4 + j], x, y, z);
            }
        }
        bezierSurface_set(&bs, g);
        module_identity(root);
        module_translate(root, 0.8, -1.0, 0.5);
        Color cg;
        color_set(&cg, 0.95f, 0.52f, 0.42f);
        module_color(root, &cg);
        module_bezierSurface(root, &bs, 3, 0);
    }

    module_identity(root);
    module_translate(root, -4.0, -2.2, 1.2);
    module_rotateY(root, cos(M_PI / 6.0), sin(M_PI / 6.0));
    Color cb;
    color_set(&cb, 0.55f, 0.7f, 1.0f);
    module_color(root, &cb);
    module_cylinder(root, 22);

    module_identity(root);
    module_translate(root, 3.6, -2.0, 0.0);
    module_rotateY(root, cos(-M_PI / 5.0), sin(-M_PI / 5.0));
    Color cy;
    color_set(&cy, 0.95f, 0.82f, 0.4f);
    module_color(root, &cy);
    module_pyramid(root);

    module_identity(root);
    module_translate(root, -0.5, 1.5, -2.5);
    Color cs;
    color_set(&cs, 0.92f, 0.55f, 0.95f);
    module_color(root, &cs);
    module_sphere(root, 16, 12);

    module_draw(root, &vtm, &gtm, ds, NULL, src);
    image_write(src, "image/portfolio_scene2.ppm");
    printf("Wrote image/portfolio_scene2.ppm\n");

    module_delete(root);
    drawstate_free(ds);
    image_free(src);
    return 0;
}
