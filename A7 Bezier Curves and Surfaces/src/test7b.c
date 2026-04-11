/*
 * Assignment7: Bezier Curves and Surfaces
 * Name: Aria
 *
 * Test program: 3D Bezier curves with argv[1] subdivision depth. Builds six curve modules (three
 * blue/green pairs rotated 120 degrees), animates 60 frames with incremental Y rotation, writes
 * image/frame/bez3d-frame000.ppm … 059.ppm. Uses View3D and matrix_setView3D per course spec.
 */

#include "graphics.h"
#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/*
 * make_curve_blue -- Construct a module containing one blue subdivided 3D Bezier curve.
 *
 * Parameters:
 *   divisions - Subdivision depth passed to module_bezierCurve.
 *
 * Returns:
 *   Newly allocated Module (caller must module_delete).
 */
static Module *make_curve_blue(int divisions) {
    Point p[4];
    BezierCurve bc;
    point_set3D(&p[0], 0.0, 0.0, 0.0);
    point_set3D(&p[1], 1.0, 0.2, 0.0);
    point_set3D(&p[2], 0.7, 0.5, 0.2);
    point_set3D(&p[3], 1.0, 1.0, 1.0);
    bezierCurve_set(&bc, p);
    Module *m = module_create();
    Color blue;
    color_set(&blue, 0.1f, 0.2f, 0.8f);
    module_color(m, &blue);
    module_bodyWidth(m, 1.5f);
    module_bezierCurve(m, &bc, divisions);
    return m;
}

/*
 * make_curve_green -- Same as make_curve_blue but with different control points and green color.
 */
static Module *make_curve_green(int divisions) {
    Point p[4];
    BezierCurve bc;
    point_set3D(&p[0], 0.0, 0.0, 0.0);
    point_set3D(&p[1], 0.0, 0.2, 1.0);
    point_set3D(&p[2], 0.2, 0.5, 0.7);
    point_set3D(&p[3], 1.0, 1.0, 1.0);
    bezierCurve_set(&bc, p);
    Module *m = module_create();
    Color green;
    color_set(&green, 0.2f, 0.7f, 0.3f);
    module_color(m, &green);
    module_bodyWidth(m, 1.5f);
    module_bezierCurve(m, &bc, divisions);
    return m;
}

/*
 * main -- Entry point for the 3D Bezier curve animation test.
 *
 * Optional argv[1] sets subdivision depth (0..9, default 4) for module_bezierCurve on each of six
 * curves (three blue/green pairs). The scene rotates incrementally each frame; 60 frames are
 * written to image/frame/bez3d-frame000.ppm … bez3d-frame059.ppm. Uses View3D and matrix_setView3D.
 *
 * Returns:
 *   0 on success, 1 if image allocation fails or image/frame cannot be created.
 */
int main(int argc, char *argv[]) {
    int i;
    int frame;
    int divisions = 4;
    int rows = 300, cols = 400;
    Image *src = image_create(rows, cols);
    if (!src)
        return 1;

    if (argc > 1) {
        int tmp = atoi(argv[1]);
        if (tmp >= 0 && tmp < 10)
            divisions = tmp;
    }
    printf("Creating Bezier curves with %d subdivisions, 60 animation frames\n", divisions);

    Color white;
    color_set(&white, 1.0f, 1.0f, 1.0f);

    Module *curves = module_create();
    for (i = 0; i < 3; i++) {
        module_module(curves, make_curve_blue(divisions));
        module_module(curves, make_curve_green(divisions));
        module_rotateY(curves, cos(2.0 * M_PI / 3.0), sin(2.0 * M_PI / 3.0));
    }

    DrawState *ds = drawstate_create();
    drawstate_setColor(ds, white);

    Matrix VTM, GTM;
    matrix_identity(&GTM);
    matrix_rotateY(&GTM, cos(M_PI / 12.0), sin(M_PI / 12.0));

    View3D view;
    point_set3D(&view.vrp, 0.0, 0.5, -3.0);
    vector_set(&view.vpn, 0.0, 0.0, 1.0);
    vector_set(&view.vup, 0.0, 1.0, 0.0);
    view.d = 1.0;
    view.du = 1.0;
    view.dv = 1.0 * rows / cols;
    view.screeny = rows;
    view.screenx = cols;
    view.f = 0.1;
    view.b = 3.0;

    matrix_setView3D(&VTM, &view);

    if (mkdir("image/frame", 0755) != 0 && errno != EEXIST) {
        perror("mkdir image/frame");
        drawstate_free(ds);
        image_free(src);
        module_delete(curves);
        return 1;
    }

    for (frame = 0; frame < 60; frame++) {
        char buffer[256];
        image_reset(src);
        matrix_rotateY(&GTM, cos(M_PI / 30.0), sin(M_PI / 30.0));
        module_draw(curves, &VTM, &GTM, ds, NULL, src);
        sprintf(buffer, "image/frame/bez3d-frame%03d.ppm", frame);
        image_write(src, buffer);
    }
    printf("Wrote image/frame/bez3d-frame000.ppm … image/frame/bez3d-frame059.ppm\n");

    drawstate_free(ds);
    image_free(src);
    module_delete(curves);

    return 0;
}
