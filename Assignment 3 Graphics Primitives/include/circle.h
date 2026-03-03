#ifndef CIRCLE_H
#define CIRCLE_H
#include "image.h"
#include "point.h"

typedef struct {
    Point c; // center
    double r; // radius
} Circle;

// initialize to center tc and radius tr.
void circle_set(Circle *c, Point tc, double tr);
// draw the circle into src using color p.
void circle_draw(Circle *c, Image *src, Color p);
// draw a filled circle into src using color p.
void circle_drawFill(Circle *c, Image *src, Color p);


#endif