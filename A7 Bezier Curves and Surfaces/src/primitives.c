/*
 * Assignment7: Bezier Curves and Surfaces
 * Name: Aria
 *
 * Procedural 3D wireframe primitives centered near the origin: unit cube, cylinder, square pyramid,
 * and latitude/longitude sphere. Each primitive appends Line segments to the given Module.
 */

#include "graphics.h"
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/*
 * module_cube -- Axis-aligned unit cube centered at origin (corners at +/-0.5).
 * solid=0: wireframe; solid!=0: six filled quadrilateral faces.
 */
void module_cube(Module *md, int solid) {
    double o[8][3] = {
        {0, 0, 0}, {1, 0, 0}, {1, 1, 0}, {0, 1, 0},
        {0, 0, 1}, {1, 0, 1}, {1, 1, 1}, {0, 1, 1},
    };
    if (solid) {
        int faces[6][4] = {
            {4, 5, 6, 7},
            {0, 3, 2, 1},
            {1, 5, 6, 2},
            {0, 4, 7, 3},
            {3, 2, 6, 7},
            {0, 1, 5, 4},
        };
        for (int f = 0; f < 6; f++) {
            Point q[4];
            for (int k = 0; k < 4; k++) {
                int ix = faces[f][k];
                point_set3D(&q[k], o[ix][0] - 0.5, o[ix][1] - 0.5, o[ix][2] - 0.5);
            }
            Polygon *poly = polygon_createp(4, q);
            if (poly) {
                polygon_zBuffer(poly, 1);
                module_polygon(md, poly);
            }
        }
        return;
    }
    int edges[12][2] = {
        {0, 1}, {1, 2}, {2, 3}, {3, 0},
        {4, 5}, {5, 6}, {6, 7}, {7, 4},
        {0, 4}, {1, 5}, {2, 6}, {3, 7},
    };
    for (int i = 0; i < 12; i++) {
        Point a, b;
        point_set3D(&a, o[edges[i][0]][0] - 0.5, o[edges[i][0]][1] - 0.5, o[edges[i][0]][2] - 0.5);
        point_set3D(&b, o[edges[i][1]][0] - 0.5, o[edges[i][1]][1] - 0.5, o[edges[i][1]][2] - 0.5);
        Line L;
        line_set(&L, a, b);
        module_line(md, &L);
    }
}

/*
 * module_cylinder -- Right circular cylinder along Y from y=-0.5 to y=0.5, radius 0.5.
 *
 * Parameters:
 *   md           - Target module.
 *   subdivisions - Number of side segments around the circle (minimum 8).
 */
void module_cylinder(Module *md, int subdivisions) {
    int n = subdivisions;
    if (n < 8)
        n = 8;
    double r = 0.5;
    double y0 = -0.5;
    double y1 = 0.5;
    for (int i = 0; i < n; i++) {
        double t0 = 2.0 * M_PI * (double)i / (double)n;
        double t1 = 2.0 * M_PI * (double)(i + 1) / (double)n;
        Point a, b, c, d;
        point_set3D(&a, r * cos(t0), y0, r * sin(t0));
        point_set3D(&b, r * cos(t1), y0, r * sin(t1));
        point_set3D(&c, r * cos(t0), y1, r * sin(t0));
        point_set3D(&d, r * cos(t1), y1, r * sin(t1));
        Line L1, L2, L3, L4;
        line_set(&L1, a, b);
        line_set(&L2, c, d);
        line_set(&L3, a, c);
        line_set(&L4, b, d);
        module_line(md, &L1);
        module_line(md, &L2);
        module_line(md, &L3);
        module_line(md, &L4);
    }
}

/*
 * module_pyramid -- Square base in the plane y=-0.5 and apex at (0,0.5,0); eight base edges plus four side edges.
 */
void module_pyramid(Module *md) {
    Point base[4];
    Point apex;
    point_set3D(&base[0], -0.5, -0.5, -0.5);
    point_set3D(&base[1], 0.5, -0.5, -0.5);
    point_set3D(&base[2], 0.5, -0.5, 0.5);
    point_set3D(&base[3], -0.5, -0.5, 0.5);
    point_set3D(&apex, 0.0, 0.5, 0.0);
    for (int i = 0; i < 4; i++) {
        int j = (i + 1) % 4;
        Line Lb, Ls;
        line_set(&Lb, base[i], base[j]);
        line_set(&Ls, base[i], apex);
        module_line(md, &Lb);
        module_line(md, &Ls);
    }
}

/*
 * module_sphere -- Latitude/longitude wireframe of a sphere of radius 0.5 centered at the origin.
 *
 * Parameters:
 *   md     - Target module.
 *   slices - Longitudinal divisions (minimum 4).
 *   stacks - Latitudinal rings from south to north pole (minimum 2).
 */
void module_sphere(Module *md, int slices, int stacks) {
    int sl = slices;
    int st = stacks;
    if (sl < 4)
        sl = 4;
    if (st < 2)
        st = 2;
    double r = 0.5;
    for (int i = 0; i < st; i++) {
        double phi0 = M_PI * (double)i / (double)st;
        double phi1 = M_PI * (double)(i + 1) / (double)st;
        for (int j = 0; j < sl; j++) {
            double th0 = 2.0 * M_PI * (double)j / (double)sl;
            double th1 = 2.0 * M_PI * (double)(j + 1) / (double)sl;
            double sp0 = sin(phi0), sp1 = sin(phi1);
            double cp0 = cos(phi0), cp1 = cos(phi1);
            double c0 = cos(th0), c1 = cos(th1);
            double s0 = sin(th0), s1 = sin(th1);
            Point p00, p01, p10, p11;
            point_set3D(&p00, r * sp0 * c0, r * cp0, r * sp0 * s0);
            point_set3D(&p01, r * sp0 * c1, r * cp0, r * sp0 * s1);
            point_set3D(&p10, r * sp1 * c0, r * cp1, r * sp1 * s0);
            point_set3D(&p11, r * sp1 * c1, r * cp1, r * sp1 * s1);
            Line L1, L2, L3;
            line_set(&L1, p00, p01);
            line_set(&L2, p10, p11);
            line_set(&L3, p00, p10);
            module_line(md, &L1);
            module_line(md, &L2);
            module_line(md, &L3);
        }
    }
}
