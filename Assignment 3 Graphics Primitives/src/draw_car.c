#include <stdio.h>
#include "graphics.h"

/*
 Draw a simple 3D-looking car using lines and circles.
 The 3D effect is created by drawing two offset rectangles
 and connecting their corresponding corners.
*/

void draw_line(Image *src, Color c,
               double x0, double y0,
               double x1, double y1) {
    Line l;
    line_set2D(&l, x0, y0, x1, y1);
    line_draw(&l, src, c);
}

int main(int argc, char *argv[]) {
    Image *src;
    Color white = {{1.0, 1.0, 1.0}};

    src = image_create(400, 600);

    /* -------- Car body (front rectangle) -------- */
    draw_line(src, white, 150, 220, 350, 220);
    draw_line(src, white, 350, 220, 350, 280);
    draw_line(src, white, 350, 280, 150, 280);
    draw_line(src, white, 150, 280, 150, 220);

    /* -------- Car body (back rectangle, offset) -------- */
    draw_line(src, white, 120, 190, 320, 190);
    draw_line(src, white, 320, 190, 320, 250);
    draw_line(src, white, 320, 250, 120, 250);
    draw_line(src, white, 120, 250, 120, 190);

    /* -------- Connect front and back (depth lines) -------- */
    draw_line(src, white, 150, 220, 120, 190);
    draw_line(src, white, 350, 220, 320, 190);
    draw_line(src, white, 350, 280, 320, 250);
    draw_line(src, white, 150, 280, 120, 250);

    /* -------- Wheels -------- */
    Circle w1, w2;
    Point p1, p2;

    point_set2D(&p1, 200, 290);
    point_set2D(&p2, 300, 290);

    circle_set(&w1, p1, 20);
    circle_set(&w2, p2, 20);

    circle_draw(&w1, src, white);
    circle_draw(&w2, src, white);

    image_write(src, "car3d.ppm");

    return 0;
}
