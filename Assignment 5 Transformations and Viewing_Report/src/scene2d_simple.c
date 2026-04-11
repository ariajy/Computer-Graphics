/*
 * Name: Aria
 * Assignment 5 2D Scene: Book on Table Animation
 * - Renders a minimal 2D composition focused on a single rectangular book.
 * - Uses light camera motion to keep animation smooth and readable.
 * - Produces a compact frame sequence suitable for beginner-level submission.
 */

#include <stdio.h>
#include <math.h>
#include "graphics.h"

/* Render a simple table-and-book 2D animation with pan and zoom camera motion. */
int main(void){
    Image *src;
    Matrix vtm;
    View2D view;

    Color tableC, legC, bookC, edgeC;
    Polygon tableTop, legL, legR, b1, tpoly;
    Point pTable[4], pLegL[4], pLegR[4], pB1[4];
    int frame;
    char filename[256];

    color_set(&tableC, 0.55, 0.35, 0.15);
    color_set(&legC, 0.40, 0.24, 0.10);
    color_set(&bookC, 0.20, 0.75, 0.35);
    color_set(&edgeC, 0.10, 0.10, 0.10);

    polygon_init(&tableTop);
    polygon_init(&legL);
    polygon_init(&legR);
    polygon_init(&b1);
    polygon_init(&tpoly);

    /* Table top. */
    point_set2D(&pTable[0], -8.0, -0.2);
    point_set2D(&pTable[1],  8.0, -0.2);
    point_set2D(&pTable[2],  8.0,  0.6);
    point_set2D(&pTable[3], -8.0,  0.6);
    polygon_set(&tableTop, 4, pTable);

    /* Table legs. */
    point_set2D(&pLegL[0], -7.2, -4.5);
    point_set2D(&pLegL[1], -6.1, -4.5);
    point_set2D(&pLegL[2], -6.1, -0.2);
    point_set2D(&pLegL[3], -7.2, -0.2);
    polygon_set(&legL, 4, pLegL);

    point_set2D(&pLegR[0], 6.1, -4.5);
    point_set2D(&pLegR[1], 7.2, -4.5);
    point_set2D(&pLegR[2], 7.2, -0.2);
    point_set2D(&pLegR[3], 6.1, -0.2);
    polygon_set(&legR, 4, pLegR);

    /* One book on top of table. */
    point_set2D(&pB1[0], -2.1, 0.6);
    point_set2D(&pB1[1],  2.2, 0.6);
    point_set2D(&pB1[2],  2.2, 1.45);
    point_set2D(&pB1[3], -2.1, 1.45);
    polygon_set(&b1, 4, pB1);

    point_set2D(&(view.vrp), -1.5, -0.7);
    view.dx = 18.0;
    vector_set(&(view.x), 1.0, 0.0, 0.0);
    view.screenx = 500;
    view.screeny = 500;

    for(frame = 0; frame < 12; frame++){
        src = image_create(view.screeny, view.screenx);
        image_fillrgb(src, 0.97, 0.95, 0.90);

        matrix_setView2D(&vtm, &view);

        polygon_copy(&tpoly, &tableTop);
        matrix_xformPolygon(&vtm, &tpoly);
        polygon_normalize(&tpoly);
        polygon_drawFill(&tpoly, src, tableC);
        polygon_draw(&tpoly, src, tableC);
        polygon_draw(&tpoly, src, edgeC);

        polygon_copy(&tpoly, &legL);
        matrix_xformPolygon(&vtm, &tpoly);
        polygon_normalize(&tpoly);
        polygon_drawFill(&tpoly, src, legC);
        polygon_draw(&tpoly, src, legC);
        polygon_draw(&tpoly, src, edgeC);

        polygon_copy(&tpoly, &legR);
        matrix_xformPolygon(&vtm, &tpoly);
        polygon_normalize(&tpoly);
        polygon_drawFill(&tpoly, src, legC);
        polygon_draw(&tpoly, src, legC);
        polygon_draw(&tpoly, src, edgeC);

        polygon_copy(&tpoly, &b1);
        matrix_xformPolygon(&vtm, &tpoly);
        polygon_normalize(&tpoly);
        polygon_drawFill(&tpoly, src, bookC);
        polygon_draw(&tpoly, src, bookC);
        polygon_draw(&tpoly, src, edgeC);

        sprintf(filename, "frame2D_book_%02d.ppm", frame);
        image_write(src, filename);
        image_free(src);

        /* Required motion: pan + zoom every frame. */
        view.vrp.val[0] += 0.25;
        view.dx *= 0.96;
    }

    polygon_clear(&tableTop);
    polygon_clear(&legL);
    polygon_clear(&legR);
    polygon_clear(&b1);
    polygon_clear(&tpoly);

    return 0;
}
