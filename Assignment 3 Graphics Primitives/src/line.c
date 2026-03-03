#include <stdio.h>
#include <stdlib.h>
#include "line.h"
#include "image.h"
#include "point.h"
/*
Initialize a 2D line.
Input: l - pointer to line
       x0, y0 - coordinates of first endpoint
       x1, y1 - coordinates of second endpoint
Return: void
*/
void line_set2D(Line *l, double x0, double y0, double x1, double y1){
    point_set2D(&l->a, x0, y0);
    point_set2D(&l->b, x1, y1);
}

/*
Set line to ta and tb.
Input: l - pointer to line
        ta - first endpoint
        tb - second endpoint
Return: void
*/
void line_set(Line *l, Point ta, Point tb) {
    point_copy(&l->a,&ta);
    point_copy(&l->b,&tb);
}
/* 
Set the z-buffer flag to the given value. 
Input: l - pointer to line
       flag - value to set the z-buffer flag to
Return: void
*/
void line_zBuffer(Line *l, int flag) {
    l->zBuffer = flag;
}

/*
Normalize the x and y values of the endpoints by their homogeneous coordinate.
Input: l - pointer to line
Return: void
*/
void line_normalize(Line *l) {
    point_normalize(&l->a);
    point_normalize(&l->b);
}

/*
Copy the line data structure.
Input: to - pointer to destination line
       from - pointer to source line
Return: void
*/
void line_copy(Line *to, Line *from) {
    to->zBuffer = from->zBuffer;
    point_copy(&to->a, &from->a);
    point_copy(&to->b, &from->b);
}

/*
Antialiasing helper function to draw a pixel with a thicker line effect.
Input: src - pointer to the Image to draw on
       x, y - coordinates of the pixel
       c - Color to use for drawing
       dx, dy - differences in x and y coordinates of the line endpoints
Return: none
*/
static inline void draw_thick_pixel(
    Image *src, int x, int y, Color c,
    int dx, int dy
) {
    // Draw the main pixel
    image_setColor(src, y, x, c);

    // Draw a lighter pixel next to the main pixel to create a thicker line effect
    Color light;
    light.c[0] = c.c[0] * 0.5f;
    light.c[1] = c.c[1] * 0.5f;
    light.c[2] = c.c[2] * 0.5f;

    if (dx >= dy) {
        // Line is more horizontal → expand vertically
        image_setColor(src, y + 1, x, light);
    } else {
        // Line is more vertical → expand horizontally
        image_setColor(src, y, x + 1, light);
    }
}

/*
Helper function to draw a dashed pixel based on the current step in the dash pattern.
Input: src - pointer to the Image to draw on
       x, y - coordinates of the pixel
       c - Color to use for drawing
       step - pointer to the current step in the dash pattern
       dashLen - length of the dash segment
       period - total length of the dash pattern (dash + gap)
       dx, dy - differences in x and y coordinates of the line endpoints
Return: none
*/
static inline void draw_dashed_pixel(
    Image *src, int x, int y, Color c,
    int *step, int dashLen, int period,
    int dx, int dy
) {
    if ((*step) % period < dashLen) {
        draw_thick_pixel(src, x, y, c, dx, dy);
    }
    (*step)++;
}


/* 
Draw the line into src using color c and the z-buffer, if appropriate.
Input: l - pointer to line
       src - pointer to image
       c - color to draw the line with
Return: void
*/
void line_draw(Line *l, Image *src, Color c) {
    
    int x0, y0, x1, y1;
    // Get the integer coordinates of the endpoints
    x0 = (int)l->a.val[0];
    y0 = (int)l->a.val[1];
    x1 = (int)l->b.val[0];
    y1 = (int)l->b.val[1];

    if (x0 == x1 && y0 == y1) {
        // If the line is a single point, just set that pixel
        image_setColor(src, y0, x0, c);
        return;
    }

    // Bresenham's line algorithm
    int dx = x1 - x0;
    int dy = y1 - y0;

    // Determine the direction of the line
    int sx;
    int sy;
    if (dx >= 0) 
        sx = 1;
    else
        sx = -1;
    if (dy >= 0)
        sy = 1;
    else
        sy = -1;

    dx = abs(dx);
    dy = abs(dy);

    int x = x0;
    int y = y0;

    // Dash parameters
    int dashLen = 6;
    int gapLen  = 4;
    int period  = dashLen + gapLen;
    int step = 0;

    // Draw the line
    if(dx >= dy) { // slope <= 1, iterate over x
        int d = 2*dy - dx; // initial decision parameter
        for (int i = 0; i <= dx; i++) {
            draw_dashed_pixel(src, x, y, c, &step, dashLen, period, dx, dy);
            if (d > 0) { // if decision parameter is positive， increment y
                y += sy;
                d -= 2*dx;
            }
            d += 2*dy;
            x += sx; // increment x
        }
    } else { // slope > 1, iterate over y
        int d = 2*dx - dy; // initial decision parameter
        for (int i = 0; i <= dy; i++) {
            draw_dashed_pixel(src, x, y, c, &step, dashLen, period, dx, dy);
            if (d > 0) {
                x += sx;
                d -= 2*dy;
            }
            d += 2*dx;
            y += sy; // increment y
        }
    }
}
