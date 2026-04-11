/*
 * Name: Aria
 * Assignment 5 3D Scene: 3D Robot Animation
 * - Builds and renders a single white robot from transformed box primitives.
 * - Uses VRP and VPN camera updates to create smooth orbit-like motion.
 * - Outputs base-version robot frames for GIF assembly.
 */

#include <stdio.h>
#include <math.h>
#include "graphics.h"

/* Fill the frame background for the base robot scene. */
static void draw_background(Image *src, int frame){
    (void)frame;
    image_fillrgb(src, 0.0, 0.0, 0.0);
}

/* Define the 8 vertices of a unit cube in homogeneous coordinates. */
static void build_unit_cube(Point v[8]){
    point_set(&v[0], -1, -1, -1, 1);
    point_set(&v[1],  1, -1, -1, 1);
    point_set(&v[2],  1,  1, -1, 1);
    point_set(&v[3], -1,  1, -1, 1);
    point_set(&v[4], -1, -1,  1, 1);
    point_set(&v[5],  1, -1,  1, 1);
    point_set(&v[6],  1,  1,  1, 1);
    point_set(&v[7], -1,  1,  1, 1);
}

/* Build one box from transformed cube faces and draw all face outlines. */
static void draw_box(Image *src, Matrix *vtm,
    double tx, double ty, double tz,
    double sx, double sy, double sz,
    Color faceColor[6]){

    static const int faceIndex[6][4] = {
        {0, 1, 2, 3},
        {4, 5, 6, 7},
        {2, 3, 7, 6},
        {0, 1, 5, 4},
        {0, 3, 7, 4},
        {1, 2, 6, 5}
    };

    Point base[8], world[8], q;
    Matrix model;
    int i, f;

    Polygon poly, tpoly;
    Point facePts[4];

    build_unit_cube(base);

    matrix_identity(&model);
    matrix_scale(&model, sx, sy, sz);
    matrix_translate(&model, tx, ty, tz);

    for(i = 0; i < 8; i++){
        matrix_xformPoint(&model, &base[i], &q);
        point_copy(&world[i], &q);
    }

    polygon_init(&poly);
    polygon_init(&tpoly);

    for(f = 0; f < 6; f++){
        for(i = 0; i < 4; i++){
            point_copy(&facePts[i], &world[faceIndex[f][i]]);
        }
        polygon_set(&poly, 4, facePts);
        polygon_copy(&tpoly, &poly);
        matrix_xformPolygon(vtm, &tpoly);
        polygon_normalize(&tpoly);
        polygon_draw(&tpoly, src, faceColor[f]);
    }

    polygon_clear(&poly);
    polygon_clear(&tpoly);
}

/* Assemble a robot from multiple box primitives (torso/head/arms/legs). */
static void draw_robot(Image *src, Matrix *vtm,
    double cx, double baseY, double cz,
    double s,
    Color faceColor[6]){

    /* torso */
    draw_box(src, vtm, cx, baseY + 2.3 * s, cz, 1.15 * s, 1.55 * s, 0.75 * s, faceColor);

    /* head */
    draw_box(src, vtm, cx, baseY + 4.4 * s, cz, 0.75 * s, 0.65 * s, 0.65 * s, faceColor);

    /* left/right arm */
    draw_box(src, vtm, cx - 1.55 * s, baseY + 2.35 * s, cz, 0.30 * s, 1.10 * s, 0.30 * s, faceColor);
    draw_box(src, vtm, cx + 1.55 * s, baseY + 2.35 * s, cz, 0.30 * s, 1.10 * s, 0.30 * s, faceColor);

    /* left/right leg */
    draw_box(src, vtm, cx - 0.55 * s, baseY + 0.70 * s, cz, 0.42 * s, 0.85 * s, 0.42 * s, faceColor);
    draw_box(src, vtm, cx + 0.55 * s, baseY + 0.70 * s, cz, 0.42 * s, 0.85 * s, 0.42 * s, faceColor);
}

/* Render the full robot animation sequence using VRP/VPN camera updates. */
int main(void){
    Image *src;
    Matrix vtm;
    View3D view;
    int frame;
    char filename[256];
    double angle = 0.0;

    Color robotA[6];
    Color white;
    int i;

    color_set(&white, 1.0, 1.0, 1.0);
    for(i = 0; i < 6; i++){
        color_set(&robotA[i], white.c[0], white.c[1], white.c[2]);
    }

    point_set(&(view.vrp), 6.0, 4.0, -6.0, 1.0);
    vector_set(&(view.vpn), -view.vrp.val[0], 1.6 - view.vrp.val[1], -view.vrp.val[2]);
    vector_set(&(view.vup), 0.0, 1.0, 0.0);

    view.d = 1.0;
    view.du = 3.2;
    view.dv = view.du;
    view.f = 0.0;
    view.b = 8.0;
    view.screenx = 500;
    view.screeny = 500;

    for(frame = 0; frame < 14; frame++){
        src = image_create(view.screeny, view.screenx);
        draw_background(src, frame);

        matrix_setView3D(&vtm, &view);

        /* single robot only */
        draw_robot(src, &vtm, 0.0, 0.0, 0.0, 1.0, robotA);

        sprintf(filename, "frame3D_robot_%02d.ppm", frame);
        image_write(src, filename);
        image_free(src);

        angle += 0.10;

        /* move camera with VRP only */
        view.vrp.val[0] = 6.2 * cos(angle);
        view.vrp.val[2] = -6.2 * sin(angle);
        view.vrp.val[1] = 4.0 + 0.25 * sin(0.45 * angle);
        view.vrp.val[3] = 1.0;

        /* orient camera with VPN only (look near robot center) */
        vector_set(&(view.vpn),
            -view.vrp.val[0],
            2.1 - view.vrp.val[1],
            -view.vrp.val[2]);
    }

    return 0;
}
