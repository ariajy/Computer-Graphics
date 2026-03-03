#include "ellipse.h"
#include <math.h>


/*
Initialize an ellipse to location tc and radii ta and tb.
Input: e - pointer to ellipse
       tc - center point
       ta - major axis radius
       tb - minor axis radius
Return: void
*/
void ellipse_set(Ellipse *e, Point tc, double ta, double tb){
    e->c = tc;
    e->ra = ta;
    e->rb = tb;
    e->a = 0.0; // default angle is 0
}

/*
Draw the ellipse into src using color p.
Input: e - pointer to ellipse
       src - pointer to image
       p - color to draw the ellipse with
Return: void
*/
void ellipse_draw(Ellipse *e, Image *src, Color p) {
    int xc = (int)e->c.val[0];
    int yc = (int)e->c.val[1];

    int x = 0;
    int y = (int)e->rb;

    double ra2 = e->ra * e->ra;
    double rb2 = e->rb * e->rb;

    double d1 = rb2 - ra2 * e->rb + 0.25 * ra2;

    // Region 1
    while (rb2 * x <= ra2 * y) {
        // 4-way symmetry
        image_setColor(src, yc + y, xc + x, p);
        image_setColor(src, yc + y, xc - x, p);
        image_setColor(src, yc - y, xc + x, p);
        image_setColor(src, yc - y, xc - x, p);

        if (d1 < 0) {
            d1 += rb2 * (2 * x + 3); // decision parameter is negative, choose E
        } else {
            d1 += rb2 * (2 * x + 3) + ra2 * (-2 * y + 2); // decision parameter is positive, choose SE
            y--;
        }
        x++;
    }

    // Region 2
    double d2 = rb2 * (x + 0.5) * (x + 0.5)
              + ra2 * (y - 1) * (y - 1)
              - ra2 * rb2;

    while (y >= 0) {
        image_setColor(src, yc + y, xc + x, p);
        image_setColor(src, yc + y, xc - x, p);
        image_setColor(src, yc - y, xc + x, p);
        image_setColor(src, yc - y, xc - x, p);

        if (d2 > 0) {
            d2 += ra2 * (-2 * y + 3); // decision parameter is positive, choose S
        } else {
            d2 += rb2 * (2 * x + 2) + ra2 * (-2 * y + 3); // decision parameter is negative, choose SE
            x++;
        }
        y--;
    }
}


/*
Draw a filled ellipse into src using color p.
Input: e - pointer to ellipse
       src - pointer to image
       p - color to draw the ellipse with
Return: void
*/
void ellipse_drawFill(Ellipse *e, Image *src, Color p) {
    int xc = (int)e->c.val[0];
    int yc = (int)e->c.val[1];

    int x = 0;
    int y = (int)e->rb;

    double ra2 = e->ra * e->ra;
    double rb2 = e->rb * e->rb;

    double d1 = rb2 - ra2 * e->rb + 0.25 * ra2;

    // Region 1
    while (rb2 * x <= ra2 * y) {

        // fill horizontal spans
        for (int xi = xc - x; xi <= xc + x; xi++) {
            image_setColor(src, yc + y, xi, p);
            image_setColor(src, yc - y, xi, p);
        }

        if (d1 < 0) {
            d1 += rb2 * (2 * x + 3);
        } else {
            d1 += rb2 * (2 * x + 3) + ra2 * (-2 * y + 2);
            y--;
        }
        x++;
    }

    double d2 = rb2 * (x + 0.5) * (x + 0.5)
              + ra2 * (y - 1) * (y - 1)
              - ra2 * rb2;

    // Region 2
    while (y >= 0) {

        for (int xi = xc - x; xi <= xc + x; xi++) {
            image_setColor(src, yc + y, xi, p);
            image_setColor(src, yc - y, xi, p);
        }

        if (d2 > 0) {
            d2 += ra2 * (-2 * y + 3);
        } else {
            d2 += rb2 * (2 * x + 2) + ra2 * (-2 * y + 3);
            x++;
        }
        y--;
    }
}

