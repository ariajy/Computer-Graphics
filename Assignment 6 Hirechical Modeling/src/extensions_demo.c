/*
 * Assignment 6: Hirechical Modeling
 * Name: Aria
 */

/*
 * extensions_demo.c — 2D scene using circle, ellipse, push/pop matrix, and nested planet/moon modules.
 */
#include "graphics.h"
#include <math.h>
#include <stdio.h>

/* One “planet” module: circular body plus two tilted elliptical rings (polygon approximations). */
static Module *make_satellite(double bodyRadius, double ringRx, double ringRy,
                              float r, float g, float b) {
    Module *m = module_create();
    module_color(m, r, g, b);
    module_bodyWidth(m, 2.0f);
    module_circle(m, bodyRadius, 28);

    module_pushMatrix(m);
    module_rotateZ(m, M_PI / 6.0);
    module_ellipse(m, ringRx, ringRy, 40);
    module_popMatrix(m);

    module_pushMatrix(m);
    module_rotateZ(m, -M_PI / 6.0);
    module_ellipse(m, ringRx * 0.65, ringRy * 0.65, 32);
    module_popMatrix(m);

    return m;
}

/* Composes moons/planets, orbits, starfield; writes extensions_demo.ppm. */
int main(void) {
    int cols = 1000;
    int rows = 700;
    Image img;
    image_alloc(&img, rows, cols);

    Color bg = {{0.01f, 0.01f, 0.06f}};
    Color star = {{1.0f, 1.0f, 1.0f}};
    image_clear(&img, &bg);
    image_starfield(&img, &star, 220, 7u);

    Matrix vtm;
    matrix_setView2D(&vtm, cols, rows, -18.0, 18.0, -12.6, 12.6);

    Matrix gtm;
    matrix_identity(&gtm);

    DrawState ds;
    drawstate_init(&ds);
    ds.bodyWidth = 2.0f;

    Module *moon = make_satellite(0.32, 0.55, 0.18, 0.85f, 0.90f, 1.0f);
    Module *planet = make_satellite(0.70, 1.20, 0.42, 0.45f, 0.80f, 1.0f);
    Module *giant = make_satellite(1.15, 1.85, 0.62, 1.0f, 0.75f, 0.35f);
    Module *scene = module_create();

    module_color(scene, 1.0f, 0.95f, 0.55f);
    module_circle(scene, 1.5, 40);
    module_circle(scene, 1.0, 30);

    module_color(scene, 0.30f, 0.55f, 1.0f);
    module_pushMatrix(scene);
    module_rotateZ(scene, 0.10);
    module_ellipse(scene, 5.2, 3.0, 72);
    module_popMatrix(scene);

    module_pushMatrix(scene);
    module_rotateZ(scene, 0.10);
    module_translate2D(scene, 4.3, 1.2);
    module_rotateZ(scene, 0.55);
    module_module(scene, planet);
    module_color(scene, 0.80f, 0.90f, 1.0f);
    module_pushMatrix(scene);
    module_rotateZ(scene, -0.25);
    module_ellipse(scene, 1.75, 0.9, 48);
    module_popMatrix(scene);
    module_pushMatrix(scene);
    module_rotateZ(scene, -0.25);
    module_translate2D(scene, 1.45, -0.10);
    module_module(scene, moon);
    module_popMatrix(scene);
    module_popMatrix(scene);

    module_color(scene, 1.0f, 0.72f, 0.35f);
    module_pushMatrix(scene);
    module_rotateZ(scene, -0.38);
    module_ellipse(scene, 9.5, 5.2, 88);
    module_popMatrix(scene);

    module_pushMatrix(scene);
    module_rotateZ(scene, -0.38);
    module_translate2D(scene, -7.9, 1.6);
    module_rotateZ(scene, -0.35);
    module_module(scene, giant);
    module_color(scene, 0.85f, 1.0f, 0.80f);
    module_pushMatrix(scene);
    module_rotateZ(scene, 0.65);
    module_ellipse(scene, 2.45, 1.15, 54);
    module_popMatrix(scene);
    module_pushMatrix(scene);
    module_rotateZ(scene, 0.65);
    module_translate2D(scene, 2.0, 0.2);
    module_module(scene, moon);
    module_popMatrix(scene);
    module_pushMatrix(scene);
    module_rotateZ(scene, 0.65);
    module_translate2D(scene, -1.9, -0.15);
    module_module(scene, moon);
    module_popMatrix(scene);
    module_popMatrix(scene);

    module_draw(scene, &vtm, &gtm, &ds, NULL, &img);
    image_write(&img, "output/extensions_demo.ppm");
    printf("Wrote output/extensions_demo.ppm\n");

    module_delete(scene);
    module_delete(giant);
    module_delete(planet);
    module_delete(moon);
    image_free(&img);
    return 0;
}
