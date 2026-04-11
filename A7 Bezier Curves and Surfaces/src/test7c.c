/*
 * Assignment7: Bezier Curves and Surfaces
 * Name: Aria
 *
 * Test program: two bicubic Bezier patches (flat red grid + green wavy patch). argv[1] sets
 * subdivision depth; optional second argument "anim" writes 60 rotated frames to image/frame/.
 * Default single image: image/bezSurf_u<N>.ppm.
 */

#include "graphics.h"
#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/*
 * main -- Entry point for the bicubic Bezier surface test program.
 *
 * Parses optional command-line arguments:
 *   argv[1] - Subdivision depth (integer 0..9, default 4); passed to module_bezierSurface as the
 *             number of recursive patch splits in u and v before emitting wireframe quads.
 *   argv[2] - If the string "anim", generates 60 frames of rotation about Y and writes
 *             image/frame/bezSurf-frame000.ppm through bezSurf-frame059.ppm; otherwise writes a single
 *             static image image/bezSurf_u<divisions>.ppm.
 *
 * The scene contains two patches: a flat red control grid and a green wavy patch, both in 3D with
 * orthographic camera parameters set by matrix_setViewOrtho3D after a global rotation matrix.
 *
 * Returns:
 *   0 on success, 1 if image allocation fails or output directory cannot be created for animation.
 */
int main(int argc, char *argv[]) {
    int frame;
    int divisions = 4;
    int anim = 0;
    int rows = 300, cols = 400;
    Image *src = image_create(rows, cols);
    if (!src)
        return 1;

    if (argc > 1) {
        int tmp = atoi(argv[1]);
        if (tmp >= 0 && tmp < 10)
            divisions = tmp;
    }
    if (argc > 2 && strcmp(argv[2], "anim") == 0)
        anim = 1;

    if (anim)
        printf("Creating Bezier surfaces with %d subdivisions, 60 animation frames\n", divisions);
    else
        printf("Creating Bezier surfaces with %d subdivisions -> image/bezSurf_u%d.ppm\n", divisions,
               divisions);

    Color white, red, green;
    color_set(&white, 1.0f, 1.0f, 1.0f);
    color_set(&red, 0.75f, 0.3f, 0.3f);
    color_set(&green, 0.2f, 0.7f, 0.3f);

    Point p[16];
    BezierSurface bs;
    Module *surf = module_create();

    point_set3D(&p[0], 0.0, -0.2, 0.0);
    point_set3D(&p[1], 0.0, -0.2, 0.33);
    point_set3D(&p[2], 0.0, -0.2, 0.66);
    point_set3D(&p[3], 0.0, -0.2, 1.0);
    point_set3D(&p[4], 0.33, -0.2, 0.0);
    point_set3D(&p[5], 0.33, -0.2, 0.33);
    point_set3D(&p[6], 0.33, -0.2, 0.66);
    point_set3D(&p[7], 0.33, -0.2, 1.0);
    point_set3D(&p[8], 0.66, -0.2, 0.0);
    point_set3D(&p[9], 0.66, -0.2, 0.33);
    point_set3D(&p[10], 0.66, -0.2, 0.66);
    point_set3D(&p[11], 0.66, -0.2, 1.0);
    point_set3D(&p[12], 1.0, -0.2, 0.0);
    point_set3D(&p[13], 1.0, -0.2, 0.33);
    point_set3D(&p[14], 1.0, -0.2, 0.66);
    point_set3D(&p[15], 1.0, -0.2, 1.0);
    bezierSurface_set(&bs, p);

    module_color(surf, &red);
    module_bodyWidth(surf, 1.2f);
    module_bezierSurface(surf, &bs, divisions, 0);

    point_set3D(&p[0], 0.0, 0.0, 0.0);
    point_set3D(&p[1], 0.0, 0.2, 0.33);
    point_set3D(&p[2], 0.0, 0.5, 0.66);
    point_set3D(&p[3], 0.0, 0.1, 1.0);
    point_set3D(&p[4], 0.33, 0.8, 0.0);
    point_set3D(&p[5], 0.33, -0.1, 0.33);
    point_set3D(&p[6], 0.33, 0.0, 0.66);
    point_set3D(&p[7], 0.33, 0.3, 1.0);
    point_set3D(&p[8], 0.66, 0.3, 0.0);
    point_set3D(&p[9], 0.66, 0.8, 0.33);
    point_set3D(&p[10], 0.66, 0.9, 0.66);
    point_set3D(&p[11], 0.66, 0.5, 1.0);
    point_set3D(&p[12], 1.0, 0.4, 0.0);
    point_set3D(&p[13], 1.0, 0.2, 0.33);
    point_set3D(&p[14], 1.0, 0.5, 0.66);
    point_set3D(&p[15], 1.0, 1.0, 1.0);
    bezierSurface_set(&bs, p);

    module_color(surf, &green);
    module_bezierSurface(surf, &bs, divisions, 0);

    DrawState *ds = drawstate_create();
    drawstate_setColor(ds, white);

    Matrix VTM, GTM;
    matrix_identity(&GTM);

    View3D view;
    point_set3D(&view.vrp, 0.0, 1.2, -3.0);
    vector_set(&view.vpn, 0.0, -0.8, 2.5);
    vector_set(&view.vup, 0.0, 1.0, 0.0);
    view.d = 1.5;
    view.du = 1.0;
    view.dv = 1.0 * rows / cols;
    view.screeny = rows;
    view.screenx = cols;
    view.f = 0.1;
    view.b = 3.0;

    matrix_setView3D(&VTM, &view);

    if (anim) {
        if (mkdir("image/frame", 0755) != 0 && errno != EEXIST) {
            perror("mkdir image/frame");
            drawstate_free(ds);
            image_free(src);
            module_delete(surf);
            return 1;
        }
        for (frame = 0; frame < 60; frame++) {
            char buffer[256];
            image_reset(src);
            matrix_rotateY(&GTM, cos(M_PI / 30.0), sin(M_PI / 30.0));
            module_draw(surf, &VTM, &GTM, ds, NULL, src);
            sprintf(buffer, "image/frame/bezSurf-frame%03d.ppm", frame);
            image_write(src, buffer);
        }
        printf("Wrote image/frame/bezSurf-frame000.ppm … 059.ppm\n");
    } else {
        char buffer[256];
        image_reset(src);
        matrix_rotateY(&GTM, cos(M_PI / 30.0), sin(M_PI / 30.0));
        module_draw(surf, &VTM, &GTM, ds, NULL, src);
        sprintf(buffer, "image/bezSurf_u%d.ppm", divisions);
        image_write(src, buffer);
        printf("Wrote %s\n", buffer);
    }

    drawstate_free(ds);
    image_free(src);
    module_delete(surf);
    return 0;
}
