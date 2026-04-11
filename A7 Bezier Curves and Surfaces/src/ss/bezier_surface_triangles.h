/*
 * Assignment7: Bezier Curves and Surfaces
 * Name: Aria
 *
 * Optional extension: tessellate a bicubic Bezier patch into triangle polygons (module_polygon)
 * with redundant module_line edges for consistent wireframe rendering. Implemented in
 * bezier_surface_triangles.c without modifying bezier.c.
 */

#ifndef BEZIER_SURFACE_TRIANGLES_H
#define BEZIER_SURFACE_TRIANGLES_H

#include "graphics.h"

/*
 * module_bezierSurfaceTriangles -- Subdivide the surface like module_bezierSurface, then for each
 * leaf patch emit a 3x3 grid of quad cells; each quad is split into two triangles (polygon + lines).
 *
 * Parameters:
 *   m         - Target module.
 *   b         - Bicubic Bezier surface control points.
 *   divisions - Subdivision depth (same meaning as module_bezierSurface divisions).
 */
void module_bezierSurfaceTriangles(Module *m, BezierSurface *b, int divisions);

#endif
