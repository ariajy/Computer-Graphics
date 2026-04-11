/*
 * Assignment 6: Hirechical Modeling
 * Name: Aria
 */

/*
 * Creative 3D: solar-panel satellites in a hierarchical scene.
 * Layer 1: single panel module (wireframe rectangle + diagonal brace).
 * Layer 2: satellite = body cube + 4 panel instances + antenna line.
 * Layer 3: cluster = 4 satellites in a loose formation.
 * Layer 4: scene = 3 clusters with different pose, scale, and color.
 */
#include "graphics.h"
#include <math.h>
#include <stdio.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/* Inserts one 3D line segment from (x0,y0,z0) to (x1,y1,z1). */
static void seg(Module *m, double x0, double y0, double z0, double x1, double y1,
                double z1) {
    Point a, b;
    point_set3D(&a, x0, y0, z0);
    point_set3D(&b, x1, y1, z1);
    module_insertLine(m, &a, &b);
}

/* One deployable solar wing: rectangle in the YZ plane (x = 0), tall along Z. */
static Module *make_panel(void) {
    Module *m = module_create();
    double py = 0.42;
    double pz = 1.05;
    seg(m, 0.0, -py, -pz, 0.0, py, -pz);
    seg(m, 0.0, py, -pz, 0.0, py, pz);
    seg(m, 0.0, py, pz, 0.0, -py, pz);
    seg(m, 0.0, -py, pz, 0.0, -py, -pz);
    seg(m, 0.0, -py, -pz, 0.0, py, pz);
    return m;
}

/* Bus + four wing instances + dish ring (approx) + antenna. */
static Module *make_satellite(Module *panel) {
    Module *m = module_create();

    module_color(m, 0.75f, 0.88f, 1.0f);
    module_bodyWidth(m, 1.5f);

    module_insertIdentity(m);
    module_insertScale3D(m, 0.38, 0.38, 0.38);
    module_cube(m);

    /* +X wing */
    module_insertIdentity(m);
    module_insertTranslate3D(m, 0.48, 0.0, 0.0);
    module_insertModule(m, panel);

    /* -X wing */
    module_insertIdentity(m);
    module_insertRotateY(m, M_PI);
    module_insertTranslate3D(m, 0.48, 0.0, 0.0);
    module_insertModule(m, panel);

    /* +Y wing (narrower) */
    module_insertIdentity(m);
    module_insertRotateY(m, M_PI / 2.0);
    module_insertTranslate3D(m, 0.48, 0.0, 0.0);
    module_insertScale3D(m, 0.65, 0.65, 0.55);
    module_insertModule(m, panel);

    /* -Y wing */
    module_insertIdentity(m);
    module_insertRotateY(m, -M_PI / 2.0);
    module_insertTranslate3D(m, 0.48, 0.0, 0.0);
    module_insertScale3D(m, 0.65, 0.65, 0.55);
    module_insertModule(m, panel);

    /* Dish: small octagon in XY at +Z face */
    module_insertIdentity(m);
    module_insertTranslate3D(m, 0.0, 0.0, 0.52);
    {
        int n = 8;
        double r = 0.22;
        for (int i = 0; i < n; i++) {
            double a0 = 2.0 * M_PI * (double)i / (double)n;
            double a1 = 2.0 * M_PI * (double)(i + 1) / (double)n;
            seg(m, r * cos(a0), r * sin(a0), 0.0, r * cos(a1), r * sin(a1), 0.0);
        }
        seg(m, 0.0, 0.0, 0.0, r, 0.0, 0.0);
        seg(m, 0.0, 0.0, 0.0, 0.0, r, 0.0);
    }

    /* Antenna boom along +Z */
    module_insertIdentity(m);
    seg(m, 0.0, 0.0, 0.55, 0.0, 0.0, 1.15);

    return m;
}

/* Four satellites in a spread formation (cluster level of hierarchy). */
static Module *make_cluster(Module *sat) {
    Module *m = module_create();

    module_insertIdentity(m);
    module_insertTranslate3D(m, 0.0, 0.0, 0.0);
    module_insertRotateY(m, 0.12);
    module_insertModule(m, sat);

    module_insertIdentity(m);
    module_insertTranslate3D(m, -3.6, 1.8, -2.2);
    module_insertRotateY(m, -0.35);
    module_insertScale3D(m, 0.92, 0.92, 0.92);
    module_insertModule(m, sat);

    module_insertIdentity(m);
    module_insertTranslate3D(m, -3.2, -2.0, 2.4);
    module_insertRotateY(m, 0.42);
    module_insertScale3D(m, 1.05, 1.05, 1.05);
    module_insertModule(m, sat);

    module_insertIdentity(m);
    module_insertTranslate3D(m, -6.5, 0.0, 0.5);
    module_insertRotateY(m, M_PI / 5.0);
    module_insertRotateX(m, -0.08);
    module_insertScale3D(m, 0.88, 0.88, 0.88);
    module_insertModule(m, sat);

    return m;
}

/* Starfield + ortho VTM; three colored cluster instances; writes creative_3d_satellite.ppm. */
int main(void) {
    int cols = 1000;
    int rows = 700;
    Image img;
    image_alloc(&img, rows, cols);
    Color bg = {{0.02f, 0.02f, 0.07f}};
    Color star = {{0.55f, 0.65f, 1.0f}};
    image_clear(&img, &bg);
    image_starfield(&img, &star, 280, 19u);

    Matrix vtm;
    matrix_setViewOrtho3D(&vtm, cols, rows, -20.0, 20.0, -14.0, 14.0, -45.0, 45.0);

    Matrix gtm;
    matrix_identity(&gtm);

    DrawState ds;
    drawstate_init(&ds);
    color_set(&ds.color, 1.0f, 1.0f, 1.0f);
    color_set(&ds.edgeColor, 1.0f, 1.0f, 1.0f);
    ds.bodyWidth = 1.5f;

    Module *panel = make_panel();
    Module *sat = make_satellite(panel);
    Module *cluster = make_cluster(sat);
    Module *scene = module_create();

    module_insertIdentity(scene);
    module_color(scene, 0.55f, 0.82f, 1.0f);
    module_insertTranslate3D(scene, -2.5, 3.5, -8.0);
    module_insertRotateY(scene, M_PI / 7.0);
    module_insertRotateX(scene, -M_PI / 9.0);
    module_insertModule(scene, cluster);

    module_insertIdentity(scene);
    module_color(scene, 1.0f, 0.78f, 0.42f);
    module_insertTranslate3D(scene, 6.0, -1.0, 4.0);
    module_insertRotateY(scene, -M_PI / 6.0);
    module_insertRotateX(scene, M_PI / 14.0);
    module_insertScale3D(scene, 1.06, 1.06, 1.06);
    module_insertModule(scene, cluster);

    module_insertIdentity(scene);
    module_color(scene, 0.65f, 1.0f, 0.72f);
    module_insertTranslate3D(scene, 10.5, -5.5, 12.0);
    module_insertRotateY(scene, -M_PI / 3.2);
    module_insertRotateX(scene, -M_PI / 11.0);
    module_insertScale3D(scene, 0.9, 0.9, 0.9);
    module_insertModule(scene, cluster);

    module_draw(scene, &vtm, &gtm, &ds, NULL, &img);
    image_write(&img, "output/creative_3d_satellite.ppm");
    printf("Wrote output/creative_3d_satellite.ppm\n");

    module_delete(scene);
    module_delete(cluster);
    module_delete(sat);
    module_delete(panel);
    image_free(&img);
    return 0;
}
