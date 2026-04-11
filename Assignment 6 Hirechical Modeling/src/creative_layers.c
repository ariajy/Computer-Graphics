/*
 * Assignment 6: Hirechical Modeling
 * Name: Aria
 */

/*
 * Creative image:
 * ship -> formation of 4 ships -> scene of 3 formations.
 * Each higher layer contains at least 3 instances of the lower layer.
 */
#include "graphics.h"
#include <math.h>
#include <stdio.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/* Draws axis-aligned rectangle outline in 2D using four line segments. */
static void add_box(Module *m, double x0, double y0, double x1, double y1) {
    Point a, b;
    point_set2D(&a, x0, y0);
    point_set2D(&b, x1, y0);
    module_insertLine(m, &a, &b);
    point_set2D(&a, x1, y0);
    point_set2D(&b, x1, y1);
    module_insertLine(m, &a, &b);
    point_set2D(&a, x1, y1);
    point_set2D(&b, x0, y1);
    module_insertLine(m, &a, &b);
    point_set2D(&a, x0, y1);
    point_set2D(&b, x0, y0);
    module_insertLine(m, &a, &b);
}

/* Single 2D “X-wing style” ship from boxes and lines (lowest hierarchy level). */
static Module *make_ship(void) {
    Module *m = module_create();
    Point a, b;

    module_color(m, 0.80f, 0.95f, 1.0f);
    module_bodyWidth(m, 2.0f);

    add_box(m, -0.55, -0.10, 0.35, 0.10);
    add_box(m, -0.78, -0.28, -0.58, -0.08);
    add_box(m, -0.78, 0.08, -0.58, 0.28);

    point_set2D(&a, 0.35, -0.10);
    point_set2D(&b, 0.60, 0.00);
    module_insertLine(m, &a, &b);
    point_set2D(&a, 0.60, 0.00);
    point_set2D(&b, 0.35, 0.10);
    module_insertLine(m, &a, &b);

    point_set2D(&a, -0.10, -0.10);
    point_set2D(&b, -0.10, -0.85);
    module_insertLine(m, &a, &b);
    point_set2D(&a, -0.10, -0.85);
    point_set2D(&b, 0.06, -0.85);
    module_insertLine(m, &a, &b);
    point_set2D(&a, 0.06, -0.85);
    point_set2D(&b, 0.16, -0.10);
    module_insertLine(m, &a, &b);
    add_box(m, -0.16, -0.18, 0.14, -0.06);

    point_set2D(&a, -0.10, 0.10);
    point_set2D(&b, -0.10, 0.85);
    module_insertLine(m, &a, &b);
    point_set2D(&a, -0.10, 0.85);
    point_set2D(&b, 0.06, 0.85);
    module_insertLine(m, &a, &b);
    point_set2D(&a, 0.06, 0.85);
    point_set2D(&b, 0.16, 0.10);
    module_insertLine(m, &a, &b);
    add_box(m, -0.16, 0.06, 0.14, 0.18);

    point_set2D(&a, -0.50, -0.06);
    point_set2D(&b, -0.35, -0.06);
    module_insertLine(m, &a, &b);
    point_set2D(&a, -0.50, 0.06);
    point_set2D(&b, -0.35, 0.06);
    module_insertLine(m, &a, &b);

    return m;
}

/* Four translated/scaled instances of the same ship module (formation level). */
static Module *make_formation(Module *ship) {
    Module *s = module_create();

    module_insertIdentity(s);
    module_insertTranslate2D(s, 0.8, 0.0);
    module_insertScale2D(s, 1.15, 1.15);
    module_insertModule(s, ship);

    module_insertIdentity(s);
    module_insertTranslate2D(s, -1.0, 1.2);
    module_insertModule(s, ship);

    module_insertIdentity(s);
    module_insertTranslate2D(s, -1.0, -1.2);
    module_insertModule(s, ship);

    module_insertIdentity(s);
    module_insertTranslate2D(s, -2.5, 0.0);
    module_insertScale2D(s, 0.92, 0.92);
    module_insertModule(s, ship);

    return s;
}

/* Top level: star points + three formations with different 2D transforms; writes creative_layers.ppm. */
int main(void) {
    int cols = 900;
    int rows = 600;
    Image img;
    image_alloc(&img, rows, cols);
    Color bg = {{0.02f, 0.03f, 0.07f}};
    image_clear(&img, &bg);

    Matrix vtm;
    matrix_setView2D(&vtm, cols, rows, -8.0, 8.0, -6.0, 6.0);
    Matrix gtm;
    matrix_identity(&gtm);

    DrawState ds;
    drawstate_init(&ds);
    color_set(&ds.color, 1.0f, 1.0f, 1.0f);
    color_set(&ds.edgeColor, 1.0f, 1.0f, 1.0f);
    ds.bodyWidth = 2.0f;

    Module *ship = make_ship();
    Module *formation = make_formation(ship);
    Module *scene = module_create();

    for (int i = 0; i < 45; i++) {
        Point p;
        point_set2D(&p, -9.0 + (double)((37 * i) % 180) / 10.0,
                    -6.0 + (double)((53 * i) % 120) / 10.0);
        module_insertPoint(scene, &p);
    }

    module_insertIdentity(scene);
    module_insertTranslate2D(scene, -3.8, 1.8);
    module_insertRotateZ(scene, -0.18);
    module_insertModule(scene, formation);

    module_insertIdentity(scene);
    module_insertTranslate2D(scene, 0.4, -0.3);
    module_insertRotateZ(scene, 0.04);
    module_insertScale2D(scene, 1.10, 1.10);
    module_insertModule(scene, formation);

    module_insertIdentity(scene);
    module_insertTranslate2D(scene, 4.1, 2.0);
    module_insertRotateZ(scene, 0.23);
    module_insertScale2D(scene, 0.95, 0.95);
    module_insertModule(scene, formation);

    module_draw(scene, &vtm, &gtm, &ds, NULL, &img);
    image_write(&img, "output/creative_layers.ppm");
    printf("Wrote output/creative_layers.ppm\n");

    module_delete(scene);
    module_delete(formation);
    module_delete(ship);
    image_free(&img);
    return 0;
}
