/*
 * Assignment7: Bezier Curves and Surfaces
 * Name: Aria
 *
 * Test program: draw a single cubic Bezier curve in 2D screen space using four control points in
 * pixel coordinates. Uses bezierCurve_draw (adaptive subdivision in xy) and writes bez2d.ppm.
 * Original course structure: Bruce A Maxwell, CS 351 (adapted for this assignment).
 */

#include <stdio.h>
#include "graphics.h"

/*
 * main -- Allocate image, define control polygon, rasterize the Bezier curve, write PPM, free.
 *
 * Parameters:
 *   argc, argv - Unused (reserved for future CLI options).
 *
 * Returns:
 *   0 on success.
 */
int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;
    Color blue;
    Point p[4];
    BezierCurve bc;
    Image *src = image_create(300, 400);

    point_set2D(&p[0], 50, 200);
    point_set2D(&p[1], 150, 40);
    point_set2D(&p[2], 250, 80);
    point_set2D(&p[3], 350, 250);

    color_set(&blue, .1, .2, .8);

    printf("Setting bezier curve\n");
    bezierCurve_set(&bc, p);

    printf("Drawing bezier curve\n");
    bezierCurve_draw(&bc, src, blue);

    image_write(src, "bez2d.ppm");

    printf("Writing bez2d.ppm\n");
    image_free(src);

    return 0;
}
