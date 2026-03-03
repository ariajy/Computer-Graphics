#ifndef ELLIPSE_H
#define ELLIPSE_H
#include "graphics.h"

typedef struct {
    double ra; // major axis radius
    double rb; // minor axis radius
    Point c; // center
    double a; // angle of major axis relative to the X-axis
} Ellipse;

// initialize an ellipse to location tc and radii ta and tb.
void ellipse_set(Ellipse *e, Point tc, double ta, double tb);

// draw into src using color p.
void ellipse_draw(Ellipse *e, Image *src, Color p);

// draw a filled ellipse into src using color p.
void ellipse_drawFill(Ellipse *e, Image *src, Color p);

#endif
