/*
Name: Jingyu Wang
Description: This is the implementation of the logo drawing program for Assignment 4.
It creates a simple logo image featuring an icy shard with a frost aura using polygons.
The program defines the shapes and colors, applies gradient fills, and saves the resulting image as a
*/

#include "polygon.h"
#include "image.h"
#include "graphics.h"

int main() {
    int width = 500, height = 500;

    // create image
    Image *img = image_create(height, width);

    // ---- colors ----
    Color lightBlue, white, cyan;
    color_set(&lightBlue, 0.6, 0.8, 1.0);  // icy shard
    color_set(&white, 1.0, 1.0, 1.0);      // highlight
    color_set(&cyan, 0.5, 1.0, 1.0);       // frost aura

    // ---- center ----
    int cx = 250, cy = 250;

    // ---- define triangles ----
    Point shard1[3] = {{cx, cy}, {cx+20, cy+60}, {cx-20, cy+60}};
    Point shard2[3] = {{cx, cy}, {cx+60, cy+20}, {cx+60, cy-20}};
    Point shard3[3] = {{cx, cy}, {cx-60, cy+20}, {cx-60, cy-20}};
    Point shard4[3] = {{cx, cy}, {cx+30, cy-50}, {cx-30, cy-50}};

    // ---- frost aura (background glow) ----
    Point aura[4] = {{cx-80, cy-80}, {cx+80, cy-80}, {cx+80, cy+80}, {cx-80, cy+80}};

    // ---- create polygon ----
    Polygon *poly = polygon_create(3);

    // 1. draw frost aura using scanline fill
    polygon_set(poly, 4, aura);
    polygon_drawFillGradient(poly, img, cyan, lightBlue);

    // 2. draw triangles using barycentric fill + gradient
    polygon_set(poly, 3, shard1);
    polygon_drawFillGradientB(poly, img, lightBlue, white);

    polygon_set(poly, 3, shard2);
    polygon_drawFillGradientB(poly, img, lightBlue, white);

    polygon_set(poly, 3, shard3);
    polygon_drawFillGradientB(poly, img, lightBlue, white);

    polygon_set(poly, 3, shard4);
    polygon_drawFillGradientB(poly, img, lightBlue, white);

    // ---- save image ----
    image_write(img, "logo.ppm");

    // ---- free resources ----
    polygon_free(poly);
    image_free(img);

    return 0;
}