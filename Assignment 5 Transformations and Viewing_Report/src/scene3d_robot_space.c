/*
 * Name: Aria
 * Assignment 5 Extension: 3D Robot Space Animation
 * - Renders the 3D robot scene with an added procedural space background.
 * - Keeps the same robot geometry and camera behavior as the base version.
 * - Writes extension-version frames for final GIF generation.
 */

#include <stdio.h>
#include <math.h>
#include <stdint.h>
#include "graphics.h"

/* Clamp scalar to [0, 1] for valid color channels. */
static double clamp01(double v){
    if(v < 0.0) return 0.0;
    if(v > 1.0) return 1.0;
    return v;
}

/* Integer hash used for deterministic pseudo-random star distribution. */
static uint32_t hash_u32(uint32_t x){
    x ^= x >> 16;
    x *= 0x7feb352dU;
    x ^= x >> 15;
    x *= 0x846ca68bU;
    x ^= x >> 16;
    return x;
}

/* Draw procedural space background with twinkling stars. */
static void draw_background(Image *src, int frame){
    int r, c;
    int rows = src->rows;
    int cols = src->cols;

    for(r = 0; r < rows; r++){
        for(c = 0; c < cols; c++){
            double rr = 0.0;
            double gg = 0.0;
            double bb = 0.0;

            uint32_t h = hash_u32((uint32_t)(r * 92821 + c * 68917));
            if((h & 1023U) == 0U){
                double phase = (double)(h & 255U) / 255.0;
                double twinkle = 0.70 + 0.30 * sin(0.42 * frame + 6.28318 * phase);
                rr = twinkle;
                gg = twinkle;
                bb = twinkle;
            }

            image_setc(src, r, c, 0, (float)clamp01(rr));
            image_setc(src, r, c, 1, (float)clamp01(gg));
            image_setc(src, r, c, 2, (float)clamp01(bb));
        }
    }
}

/* Define the 8 vertices of a unit cube. */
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

/* Build one transformed box and draw its six face outlines. */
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

/* Assemble one robot model using box primitives. */
static void draw_robot(Image *src, Matrix *vtm,
    double cx, double baseY, double cz,
    double s,
    Color faceColor[6]){

    draw_box(src, vtm, cx, baseY + 2.3 * s, cz, 1.15 * s, 1.55 * s, 0.75 * s, faceColor);
    draw_box(src, vtm, cx, baseY + 4.4 * s, cz, 0.75 * s, 0.65 * s, 0.65 * s, faceColor);
    draw_box(src, vtm, cx - 1.55 * s, baseY + 2.35 * s, cz, 0.30 * s, 1.10 * s, 0.30 * s, faceColor);
    draw_box(src, vtm, cx + 1.55 * s, baseY + 2.35 * s, cz, 0.30 * s, 1.10 * s, 0.30 * s, faceColor);
    draw_box(src, vtm, cx - 0.55 * s, baseY + 0.70 * s, cz, 0.42 * s, 0.85 * s, 0.42 * s, faceColor);
    draw_box(src, vtm, cx + 0.55 * s, baseY + 0.70 * s, cz, 0.42 * s, 0.85 * s, 0.42 * s, faceColor);
}

/* Render extension animation: same robot motion plus space background. */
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
        draw_robot(src, &vtm, 0.0, 0.0, 0.0, 1.0, robotA);

        sprintf(filename, "frame3D_robot_space_%02d.ppm", frame);
        image_write(src, filename);
        image_free(src);

        angle += 0.10;
        view.vrp.val[0] = 6.2 * cos(angle);
        view.vrp.val[2] = -6.2 * sin(angle);
        view.vrp.val[1] = 4.0 + 0.25 * sin(0.45 * angle);
        view.vrp.val[3] = 1.0;

        vector_set(&(view.vpn),
            -view.vrp.val[0],
            2.1 - view.vrp.val[1],
            -view.vrp.val[2]);
    }

    return 0;
}
