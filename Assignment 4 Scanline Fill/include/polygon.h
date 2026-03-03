/*
    Name: Jingyu Wang
    Descrption: This is the header file for polygon functions for Assignment 4. 
    It defines the Polygon struct and declares functions for creating, freeing, 
    initializing, setting, clearing, copying, printing, normalizing, and drawing polygons. 
    The drawing functions include basic outline drawing, scanline fill, and gradient fill. 
    The code uses the scanline algorithm for filling polygons and handles both simple and triangle-specific cases.
*/

#include "point.h"
#ifndef POLYGON_H
#define POLYGON_H

typedef struct {
    int oneSided;
    int nVertex;
    Point *vertex;
    // No need for this project, but it would be useful for later projects
    // Color *color;
    // Vector *normal;
    // int zBuffer;
} Polygon;

// returns an allocated Polygon pointer initialized so that numVertex is 0 and vertex is NULL.
Polygon *polygon_create();

// returns an allocated Polygon pointer with the vertex list initialized to a copy of the points in vlist.
Polygon *polygon_createp(int numV, Point *vlist);

// frees the internal data for a Polygon and the Polygon pointer.
void polygon_free(Polygon *p);


// initializes the existing Polygon to an empty Polygon.
void polygon_init(Polygon *p);

// initializes the vertex array to the points in vlist.
void polygon_set(Polygon *p, int numV, Point *vlist);

// frees the internal data and resets the fields.
void polygon_clear(Polygon *p);

// sets the oneSided field to the value.
void polygon_setSided(Polygon *p, int oneSided);


// De-allocates/allocates space and copies the vertex and color data from one polygon to the other.
void polygon_copy(Polygon *to, Polygon *from);

// prints polygon data to the stream designated by the FILE pointer.
void polygon_print(Polygon *p, FILE *fp);

// normalize the x and y values of each vertex by the homogeneous coord.
void polygon_normalize( Polygon *p );

// draw the outline of the polygon using color c
void polygon_draw(Polygon *p, Image *src, Color c);

// draw the filled polygon using color c with the scanline z-buffer rendering algorithm.
void polygon_drawFill(Polygon *p, Image *src, Color c);

// draw the filled polygon using color c with the Barycentric coordinates algorithm.
void polygon_drawFillB(Polygon *p, Image *src, Color c);

// draw the filled polygon using color c with a pattern (e.g. checkerboard).
void polygon_drawFillPattern(Polygon *p, Image *src, Color c, int pattern[][8]);

// draw the filled polygon using a gradient between c0 and c1 with the scanline z-buffer rendering algorithm.
void polygon_drawFillGradient(Polygon *p, Image *src, Color c0, Color c1);

// draw the filled polygon using a gradient between c0 and c1 with the Barycentric coordinates algorithm.
void polygon_drawFillGradientB(Polygon *p, Image *src, Color c0, Color c1);

#endif