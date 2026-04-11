/*
 * Assignment7: Bezier Curves and Surfaces
 * Name: Aria
 *
 * Demonstration: Bezier saddle surface tessellated into triangle polygons and lines via
 * module_bezierSurfaceTriangles (see bezier_surface_triangles.c). Matches creative_portfolio view.
 * Writes image/bezier_surface_tri_demo.ppm or falls back to current directory on fopen failure.
 */

#include "bezier_surface_triangles.h"
#include "graphics.h"
#include <errno.h>
#include <math.h>
#include <stdio.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/*
 * main -- Build 4x4 control net, scene graph with translate/color, render, write PPM with fallback path.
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
    Color c;
    color_set(&c, 1.0f, 1.0f, 1.0f);
    drawstate_setColor(ds, c);
    ds->bodyWidth = 1.4f;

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

    Module *scene = module_create();
    module_identity(scene);
    module_translate(scene, 0.5, -0.8, 0.0);
    module_color(scene, &c);
    module_bezierSurfaceTriangles(scene, &bs, 2);

    module_draw(scene, &vtm, &gtm, ds, NULL, src);

    if (image_write(src, "image/bezier_surface_tri_demo.ppm") != 0) {
        fprintf(stderr, "Could not write image/bezier_surface_tri_demo.ppm (errno=%d). "
                        "Creating ./bezier_surface_tri_demo.ppm instead — run from project root "
                        "so the image/ folder exists.\n",
                errno);
        if (image_write(src, "bezier_surface_tri_demo.ppm") != 0) {
            fprintf(stderr, "Second write failed (errno=%d).\n", errno);
            module_delete(scene);
            drawstate_free(ds);
            image_free(src);
            return 1;
        }
        printf("Wrote bezier_surface_tri_demo.ppm in current directory.\n");
    } else
        printf("Wrote image/bezier_surface_tri_demo.ppm (triangle mesh, divisions=2)\n");

    module_delete(scene);
    drawstate_free(ds);
    image_free(src);
    return 0;
}
