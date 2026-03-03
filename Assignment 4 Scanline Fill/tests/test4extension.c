/*
    Name: Jingyu Wang
    Description: This is the test program for the extension part of Assignment 4. 
    It creates an image and demonstrates three different polygon filling techniques: 
    pattern fill, scanline gradient fill, and barycentric gradient fill. 
    The program defines polygons with specified vertices and colors, 
    applies the filling techniques, and saves the resulting images as PPM files.
*/


#include <stdio.h>
#include "polygon.h"
#include "image.h"
#include "graphics.h"

int main() {
    int width = 500, height = 500;

    // Create image
    Image *img = image_create(height, width);

    if(!img) {
        printf("Failed to create image\n");
        return 1;
    }

    // Define colors
    Color red, blue, green;
    color_set(&red, 1.0, 0.0, 0.0);
    color_set(&blue, 0.0, 0.0, 1.0);
    color_set(&green, 0.0, 1.0, 0.0);

    // 8x8 checker pattern (1 = colored, 0 = skip)
    int checker[8][8] = {
        {1,0,1,0,1,0,1,0},
        {0,1,0,1,0,1,0,1},
        {1,0,1,0,1,0,1,0},
        {0,1,0,1,0,1,0,1},
        {1,0,1,0,1,0,1,0},
        {0,1,0,1,0,1,0,1},
        {1,0,1,0,1,0,1,0},
        {0,1,0,1,0,1,0,1}
    };

    // -------------------------------
    // 1. Pattern Fill Polygon
    // -------------------------------
    Polygon *polyPattern = polygon_create(4);
    Point pts1[4] = {{50,50},{200,80},{180,200},{60,180}};
    polygon_set(polyPattern, 4, pts1);

    polygon_drawFillPattern(polyPattern, img, red, checker);
    image_write(img, "pattern_fill.ppm");

    // Clear image for next
    image_clear(img);

    // -------------------------------
    // 2. Scanline Gradient Polygon
    // -------------------------------
    Polygon *polyGradient = polygon_create(4);
    Point pts2[4] = {{250,50},{400,50},{420,200},{260,200}};
    polygon_set(polyGradient, 4, pts2);

    polygon_drawFillGradient(polyGradient, img, blue, green);
    image_write(img, "scanline_gradient.ppm");

    // Clear image for next
    image_clear(img);

    // -------------------------------
    // 3. Barycentric Gradient Triangle
    // -------------------------------
    Polygon *polyBary = polygon_create(3);
    Point pts3[3] = {{150,300},{400,350},{250,450}};
    polygon_set(polyBary, 3, pts3);

    polygon_drawFillGradientB(polyBary, img, red, blue);
    image_write(img, "barycentric_gradient.ppm");

    // Cleanup
    polygon_free(polyPattern);
    polygon_free(polyGradient);
    polygon_free(polyBary);
    image_free(img);

    printf("Generated three extension images!\n");
    return 0;
}