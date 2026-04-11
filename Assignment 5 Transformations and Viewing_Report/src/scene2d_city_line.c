/*
 * Name: Aria
 * Assignment 5 Extension: 2D City Scene
 * - Renders a neon-style city skyline using layered line primitives.
 * - Animates pan and zoom camera motion over multiple frames.
 * - Generates frame images to build the city extension GIF.
 */

#include <stdio.h>
#include <math.h>
#include "graphics.h"

typedef struct {
    double x0;
    double w;
    double h;
} Building;

/* Transform a world-space segment into image space and draw it. */
static void draw_segment_world(Matrix *vtm, Image *src,
    double x0, double y0, double x1, double y1,
    Color c){

    Line l;
    line_set2D(&l, x0, y0, x1, y1);
    matrix_xformLine(vtm, &l);
    line_normalize(&l);
    line_draw(&l, src, c);
}

/* Draw a rectangle outline from four transformed line segments. */
static void draw_rect_outline_world(Matrix *vtm, Image *src,
    double x0, double y0, double x1, double y1,
    Color c){

    draw_segment_world(vtm, src, x0, y0, x1, y0, c);
    draw_segment_world(vtm, src, x1, y0, x1, y1, c);
    draw_segment_world(vtm, src, x1, y1, x0, y1, c);
    draw_segment_world(vtm, src, x0, y1, x0, y0, c);
}

/* Draw neon-like segment by layering glow strokes around one core stroke. */
static void draw_neon_segment_world(Matrix *vtm, Image *src,
    double x0, double y0, double x1, double y1,
    Color core, Color glow, double spread){

    draw_segment_world(vtm, src, x0 - spread, y0, x1 - spread, y1, glow);
    draw_segment_world(vtm, src, x0 + spread, y0, x1 + spread, y1, glow);
    draw_segment_world(vtm, src, x0, y0 - spread, x1, y1 - spread, glow);
    draw_segment_world(vtm, src, x0, y0 + spread, x1, y1 + spread, glow);
    draw_segment_world(vtm, src, x0, y0, x1, y1, core);
}

/* Draw neon rectangle outline using neon segment helper on each edge. */
static void draw_neon_rect_outline_world(Matrix *vtm, Image *src,
    double x0, double y0, double x1, double y1,
    Color core, Color glow, double spread){

    draw_neon_segment_world(vtm, src, x0, y0, x1, y0, core, glow, spread);
    draw_neon_segment_world(vtm, src, x1, y0, x1, y1, core, glow, spread);
    draw_neon_segment_world(vtm, src, x1, y1, x0, y1, core, glow, spread);
    draw_neon_segment_world(vtm, src, x0, y1, x0, y0, core, glow, spread);
}

/* Approximate a circle using many small line segments. */
static void draw_circle_outline_world(Matrix *vtm, Image *src,
    double cx, double cy, double r, int steps,
    Color c){

    int i;
    for(i = 0; i < steps; i++){
        double t0 = 2.0 * M_PI * (double)i / (double)steps;
        double t1 = 2.0 * M_PI * (double)(i + 1) / (double)steps;

        double x0 = cx + r * cos(t0);
        double y0 = cy + r * sin(t0);
        double x1 = cx + r * cos(t1);
        double y1 = cy + r * sin(t1);

        draw_segment_world(vtm, src, x0, y0, x1, y1, c);
    }
}

/* Draw a four-point star shape using neon line primitives. */
static void draw_star_world(Matrix *vtm, Image *src,
    double cx, double cy, double s,
    Color core, Color glow){

    draw_neon_segment_world(vtm, src, cx - s, cy, cx + s, cy, core, glow, 0.02);
    draw_neon_segment_world(vtm, src, cx, cy - s, cx, cy + s, core, glow, 0.02);
    draw_neon_segment_world(vtm, src,
        cx - 0.68 * s, cy - 0.68 * s,
        cx + 0.68 * s, cy + 0.68 * s,
        core, glow, 0.015);
    draw_neon_segment_world(vtm, src,
        cx - 0.68 * s, cy + 0.68 * s,
        cx + 0.68 * s, cy - 0.68 * s,
        core, glow, 0.015);
}

    /* Render and animate the full line-art city scene sequence. */
int main(void){
    Image *src;
    Matrix vtm;
    View2D view;

    Color skyline, skylineGlow;
    Color windowLine, windowGlow;
    Color roadLine, roadGlow;
    Color starCore, starGlow;
    Building b[] = {
        {-32.0, 3.0, 6.0},
        {-26.0, 2.7, 9.4},
        {-19.8, 3.2, 7.2},
        {-12.7, 2.9, 10.5},
        { -4.8, 3.1, 8.0},
        {  3.8, 2.8, 9.8},
        { 11.1, 3.3, 7.1},
        { 19.9, 3.0, 8.7}
    };

    int nBuilding = (int)(sizeof(b) / sizeof(b[0]));
    int frame;
    char filename[256];

    color_set(&skyline, 0.50, 1.00, 0.96);
    color_set(&skylineGlow, 0.08, 0.40, 0.42);
    color_set(&windowLine, 1.00, 0.35, 0.88);
    color_set(&windowGlow, 0.35, 0.05, 0.30);
    color_set(&roadLine, 1.00, 0.72, 0.22);
    color_set(&roadGlow, 0.40, 0.18, 0.04);
    color_set(&starCore, 0.96, 0.98, 1.00);
    color_set(&starGlow, 0.30, 0.40, 0.55);

    point_set2D(&(view.vrp), -16.0, 3.4);
    view.dx = 30.0;
    vector_set(&(view.x), 1.0, 0.0, 0.0);
    view.screenx = 500;
    view.screeny = 500;

    for(frame = 0; frame < 12; frame++){
        int i;

        src = image_create(view.screeny, view.screenx);
        image_fillrgb(src, 0.01, 0.01, 0.05);

        matrix_setView2D(&vtm, &view);

        /* Star field (no moon). */
        draw_star_world(&vtm, src, -24.0, 11.9, 0.28, starCore, starGlow);
        draw_star_world(&vtm, src, -17.5, 12.6, 0.24, starCore, starGlow);
        draw_star_world(&vtm, src, -10.3, 11.5, 0.20, starCore, starGlow);
        draw_star_world(&vtm, src,  -2.1, 12.9, 0.26, starCore, starGlow);
        draw_star_world(&vtm, src,   5.6, 11.7, 0.21, starCore, starGlow);
        draw_star_world(&vtm, src,  12.8, 12.4, 0.25, starCore, starGlow);
        draw_star_world(&vtm, src,  20.2, 11.9, 0.23, starCore, starGlow);
        draw_star_world(&vtm, src,  27.3, 12.8, 0.19, starCore, starGlow);

        /* Bigger neon road band. */
        draw_neon_segment_world(&vtm, src, -45.0, -0.8, -45.0, -4.2, roadLine, roadGlow, 0.05);
        draw_neon_segment_world(&vtm, src,  45.0, -0.8,  45.0, -4.2, roadLine, roadGlow, 0.05);
        draw_neon_segment_world(&vtm, src, -45.0, -0.8, 45.0, -0.8, roadLine, roadGlow, 0.05);
        draw_neon_segment_world(&vtm, src, -45.0, -4.2, 45.0, -4.2, roadLine, roadGlow, 0.05);
        draw_segment_world(&vtm, src, -45.0, -2.5, 45.0, -2.5, skylineGlow);

        for(i = 0; i < 24; i++){
            double x = -36.0 + 3.1 * i;
            draw_neon_segment_world(&vtm, src, x, -2.5, x + 1.35, -2.5, roadLine, roadGlow, 0.03);
        }

        /* Building outlines and sparse neon window lines. */
        for(i = 0; i < nBuilding; i++){
            int k;
            double x0 = b[i].x0;
            double x1 = b[i].x0 + b[i].w;
            double y0 = -0.8;
            double y1 = y0 + b[i].h;

            draw_neon_rect_outline_world(&vtm, src, x0, y0, x1, y1, skyline, skylineGlow, 0.045);

            /*
             * Keep the roofline visually continuous while zooming.
             * A nearby parallel stroke reduces occasional pixel-drop from int rounding.
             */
            draw_neon_segment_world(&vtm, src,
                x0, y1,
                x1, y1,
                skyline, skylineGlow, 0.045);
            draw_neon_segment_world(&vtm, src,
                x0 + 0.03, y1 - 0.03,
                x1 - 0.03, y1 - 0.03,
                skyline, skylineGlow, 0.03);

            if((i % 2) == 0){
                draw_neon_segment_world(&vtm, src,
                    x0, y1,
                    (x0 + x1) * 0.5, y1 + 0.9,
                    skyline, skylineGlow, 0.04);
                draw_neon_segment_world(&vtm, src,
                    (x0 + x1) * 0.5, y1 + 0.9,
                    x1, y1,
                    skyline, skylineGlow, 0.04);
            }

            for(k = 1; k <= 3; k++){
                double yy = y0 + (double)k * (b[i].h / 4.4);
                if(yy < y1 - 0.3){
                    draw_neon_segment_world(&vtm, src,
                        x0 + 0.25, yy,
                        x1 - 0.25, yy,
                        windowLine, windowGlow, 0.03);
                }
            }

            for(k = 1; k <= 1; k++){
                double xx = x0 + (double)k * (b[i].w / 2.0);
                draw_neon_segment_world(&vtm, src,
                    xx, y0 + 0.25,
                    xx, y1 - 0.25,
                    windowLine, windowGlow, 0.03);
            }

            /* Stable neon sign strip (no frame-based blinking). */
            draw_neon_segment_world(&vtm, src,
                x0 + 0.35, y1 - 1.1,
                x1 - 0.35, y1 - 1.1,
                windowLine, windowGlow, 0.035);
        }

        sprintf(filename, "frame2D_city_line_%02d.ppm", frame);
        image_write(src, filename);
        image_free(src);

        view.vrp.val[0] += 0.70;
        view.dx *= 0.97;
    }

    return 0;
}
