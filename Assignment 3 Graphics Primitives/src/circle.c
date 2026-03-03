#include "circle.h"
#include <math.h>

/*
Initialize a circle to location tc and radius tr.
Input: c - pointer to circle
       tc - center point
       tr - radius
Return: void    
*/
void circle_set(Circle *c, Point tc, double tr) {
    point_copy(&c->c, &tc);
    c->r = tr;
}

/* 
Draw the circle into src using color p.
Input: c - pointer to circle
       src - pointer to image
       p - color to draw the circle with
Return: void
*/
void circle_draw(Circle *c, Image *src, Color p) {
    int xc = c->c.val[0];
    int xy = c->c.val[1];
    int r = c->r;

    int x = 0;
    int y = r;
    int d = 1 - r; // initial decision parameter

    while (x <= y) {
        // Draw the eight octants
        image_setColor(src, xy + y, xc + x, p);
        image_setColor(src, xy + y, xc - x, p);
        image_setColor(src, xy - y, xc + x, p);
        image_setColor(src, xy - y, xc - x, p);

        image_setColor(src, xy + x, xc + y, p);
        image_setColor(src, xy + x, xc - y, p);
        image_setColor(src, xy - x, xc + y, p);
        image_setColor(src, xy - x, xc - y, p);

        if(d < 0) {
            d += 2 * x + 3; // choose East pixel
        } else {
            d += 2 * (x - y) + 5; // choose South-East pixel
            y--;
        }
        x++;
    }
}

 /*
Draw a filled circle into src using color p.
Input: c - pointer to circle
       src - pointer to image
       p - color to draw the circle with
Return: void
*/
void circle_drawFill(Circle *c, Image *src, Color p) {
    int xc = c->c.val[0];
    int xy = c->c.val[1];
    int r = c->r;

    int x = 0;
    int y = r;
    int d = 1 - r; // initial decision parameter

    while (x <= y) {
        // Draw horizontal lines between the octants
        for (int i = xc - x; i <= xc + x; i++) {
            image_setColor(src, xy + y, i, p); // draw upper half
            image_setColor(src, xy - y, i, p); // draw lower half
        }
        for (int i = xc - y; i <= xc + y; i++) {
            image_setColor(src, xy + x, i, p); // draw upper half
            image_setColor(src, xy - x, i, p); // draw lower half
        }

        if(d < 0) {
            d += 2 * x + 3; // choose East pixel
        } else {
            d += 2 * (x - y) + 5; // choose South-East pixel
            y--;
        }
        x++;
    }
}