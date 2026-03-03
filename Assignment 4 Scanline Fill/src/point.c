#include <stdio.h>
#include "point.h"
#include "image.h"


/*
Set 2D point
Input: p - pointer to point
         x, y - coordinates of the point
Return: void
*/
void point_set2D(Point *p, double x, double y) {
    p->val[0] = x;
    p->val[1] = y;
    p->val[2] = 0;
    p->val[3] = 1;
}

/*
Set the point’s values to x and y and z. Set the homogeneous coordinate to 1.0.
Input: p - pointer to point
            x, y, z - coordinates of the point
Return: void
*/
void point_set3D(Point *p, double x, double y, double z) {
    p->val[0] = x;
    p->val[1] = y;
    p->val[2] = z;
    p->val[3] = 1;
}

/*
Set the four values of the vector to x, y, z, and h, respectively.
Input: p - pointer to point
            x, y, z, h - values to set the point to
Return: void
*/
void point_set(Point *p, double x, double y, double z, double h) {
    p->val[0] = x;
    p->val[1] = y;
    p->val[2] = z;
    p->val[3] = h;
}

/*
Normalize the x and y values of a point by its homogeneous coordinate: x = x/h, y = y/h
Input: p - pointer to point
Return: void
*/
void point_normalize(Point *p) {
    p->val[0] = p->val[0]/p->val[3];
    p->val[1] = p->val[1]/p->val[3];
    p->val[2] = p->val[2]/p->val[3];
    p->val[3] = 1;
}

/*
Copy the point data structure.
Input: to - pointer to destination point
            from - pointer to source point
Return: void
*/
void point_copy(Point *to, Point *from) {
    to->val[0] = from->val[0];
    to->val[1] = from->val[1];
    to->val[2] = from->val[2];
    to->val[3] = from->val[3];
}

/*
Draw the point into src using color c.
Input: p - pointer to point
            src - pointer to image
            c - color to draw
Return: void
*/
void point_draw(Point *p, Image *src, Color c) {
    int x = (int)p->val[0];
    int y = (int)p->val[1];
    // check the boundry as the index should be less than column and rows 
    if (x < 0 || x >= src->cols || y < 0 || y >= src->rows) return;
    // Compute the index
    int index = src->cols * y + x;
    // Draw the color
    src->data[index].rgb[0] = c.c[0];
    src->data[index].rgb[1] = c.c[1];
    src->data[index].rgb[2] = c.c[2];
}

/*
Draw the p into src using FPixel c.
Input: p - pointer to point
            src - pointer to image
            c - FPixel color to draw
Return: void
*/
void point_drawf(Point *p, Image *src, FPixel c) {
    int x = (int)p->val[0];
    int y = (int)p->val[1];
    // check the boundry as the index should be less than column and rows 
    if (x < 0 || x >= src->cols || y < 0 || y >= src->rows) return;
    int index = src->cols * y + x;
    src->data[index].rgb[0] = c.rgb[0];
    src->data[index].rgb[1] = c.rgb[1];
    src->data[index].rgb[2] = c.rgb[2];
}

/*
Print the contents of the Point to the stream fp. The FILE pointer fp can be an actual
file opened using fopen or a standard output stream like stdout or stderr, both defined in stdio.h. The point print function doesn’t care which it is, it just uses fprintf, which takes a FILE pointer as the first argument
Input: p - pointer to point
            fp - pointer to file stream
Return: void
*/
void point_print(Point *p, FILE *fp) {
    fprintf(fp,"Point: (%f, %f, %f, %f)\n", p->val[0], p->val[1], p->val[2], p->val[3]);
}
