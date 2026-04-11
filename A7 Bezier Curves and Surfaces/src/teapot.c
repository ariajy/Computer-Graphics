/*
 * Assignment7: Bezier Curves and Surfaces
 * Name: Aria
 *
 * Utah teapot: 32 bicubic Bezier patches constructed from the classic vertex/index tables in
 * teapot_data.c. Each patch is passed to module_bezierSurface with configurable subdivision depth.
 */

#include "graphics.h"

extern const double teapot_vertices[306][3];
extern const int teapot_indices[32][4][4];

/*
 * module_teapot -- Add the full Utah teapot as 32 separate bicubic patches.
 *
 * Parameters:
 *   md                - Target module.
 *   surfaceDivisions  - Recursive subdivision depth per patch (clamped to [0,6]).
 *
 * Vertex coordinates from the data file use Z as length; they are remapped to (x,z,-y) for Y-up.
 */
void module_teapot(Module *md, int surfaceDivisions) {
    BezierSurface bs;
    Point vlist[16];
    int d = surfaceDivisions;
    if (d < 0)
        d = 0;
    if (d > 6)
        d = 6;

    for (int p = 0; p < 32; p++) {
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                int vi = teapot_indices[p][i][j] - 1;
                double tx = teapot_vertices[vi][0];
                double ty = teapot_vertices[vi][1];
                double tz = teapot_vertices[vi][2];
                /* Original data: length along Z; Angel GL demo uses rotate -90 degrees about X for Y-up. */
                point_set3D(&vlist[i * 4 + j], tx, tz, -ty);
            }
        }
        bezierSurface_set(&bs, vlist);
        module_bezierSurface(md, &bs, d, 0);
    }
}
