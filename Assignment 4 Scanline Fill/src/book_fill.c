/*
Name: Jingyu Wang
Description: This is the implementation of the book cover drawing program for Assignment 4.
*/

#include "polygon.h"
#include "image.h"
#include "graphics.h"

int main() {
    int width = 500, height = 500;

    // create image
    Image *img = image_create(height, width);

    // Front cover (trapezoid)
    Point front[4] = {{200,150}, {350,150}, {340,350}, {190,350}};

    // Top edge of pages (thin trapezoid)
    Point top[4] = {{200,350}, {340,350}, {330,360}, {210,360}};

    // define colors
    Color pink, cream;
    color_set(&pink, 1.0, 0.6, 0.8);
    color_set(&cream, 1.0, 0.95, 0.8);

    Polygon *poly = polygon_create(4);

    // draw top edge (pages)
    polygon_set(poly, 4, top);
    polygon_drawFill(poly, img, cream);

    // draw front cover
    polygon_set(poly, 4, front);
    polygon_drawFill(poly, img, pink);

    // write image
    image_write(img, "book.ppm");

    // free resources
    polygon_free(poly);
    image_free(img);

    return 0;
}