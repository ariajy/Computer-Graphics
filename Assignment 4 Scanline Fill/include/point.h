#ifndef POINT_H
#define POINT_H
#include "image.h"
#include <stdio.h>

// Define a structure for a point in 3D space with homogeneous coordinates
typedef struct {
    double val[4];
} Point;

// Set the first two values of the vector to x and y. Set the third value to 0.0 and the fourth value to 1.0.
void point_set2D(Point *p, double x, double y);
// Set the point’s values to x and y and z. Set the homogeneous coordinate to 1.0.
void point_set3D(Point *p, double x, double y, double z);
// Set the four values of the vector to x, y, z, and h, respectively.
void point_set(Point *p, double x, double y, double z, double h);
// Normalize the x and y values of a point by its homogeneous coordinate: x = x/h, y = y/h.
void point_normalize(Point *p);
// Copy the point data structure.
void point_copy(Point *to, Point *from);
// Draw the point into src using color c.
void point_draw(Point *p, Image *src, Color c);
// Draw the p into src using FPixel c.
void point_drawf(Point *p, Image *src, FPixel c);
// use fprintf to print the contents of the Point to the stream fp. The FILE pointer fp can be an actual
// file opened using fopen or a standard output stream like stdout or stderr, both defined in stdio.h. The
// point print function doesn’t care which it is, it just uses fprintf, which takes a FILE pointer as the first
// argument
void point_print(Point *p, FILE *fp);

#endif