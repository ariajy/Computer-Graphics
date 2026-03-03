/*
    Name: Jingyu Wang
    Description: This is the implementation of the ice cream drawing program for Assignment 4. 
    It creates a simple image of an ice cream cone with a scoop on top using polygons. 
    The cone is represented as a triangle and the scoop is approximated as a semicircle using multiple triangles. 
    The program uses the polygon drawing functions to fill the shapes with specified colors and saves the resulting image as a PPM file.
*/

#include "polygon.h" 
#include "image.h"
#include "graphics.h"
#include <math.h>

int main() {
    int width = 500, height = 500;
    Image *img = image_create(height, width);

    // Colors
    Color coneColor;  // Light brown cone color
    color_set(&coneColor, 0.9, 0.7, 0.5);

    Color iceColor;   // Light pink ice cream color
    color_set(&iceColor, 1.0, 0.7, 0.8);

    Polygon *poly = polygon_create();

    // ---- Cone ----
    Point cone[3] = {
        {250, 300, 0, 1},  // Tip at the bottom
        {300, 200, 0, 1},  // Top right
        {200, 200, 0, 1}   // Top left
    };
    polygon_set(poly, 3, cone);
    polygon_drawFillB(poly, img, coneColor);

    // ---- Ice cream scoop (semi-circle along the X-axis) ----
    int centerX = 250;
    int centerY = 200;  // Center of the scoop above the cone
    int radius = 50;
    int segments = 12;  // Use 12 triangles to approximate a semicircle

    for(int i = 0; i < segments; i++) {
        // Calculate the angles for the current segment
        double theta1 = M_PI * i / segments; // Start angle        
        double theta2 = M_PI * (i + 1) / segments; // End angle

        // Triangle vertices in clockwise order
        Point tri[3] = {
            {centerX, centerY, 0, 1},  // Center of the scoop
            // formula is based on parametric equations of a circle: x = centerX + radius * cos(theta), y = centerY - radius * sin(theta)
            // Note that we use theta2 first to maintain clockwise order for correct normal direction
            {centerX + radius * cos(theta2), centerY - radius * sin(theta2), 0, 1},  // Right point
            {centerX + radius * cos(theta1), centerY - radius * sin(theta1), 0, 1}   // Left point
        };

        polygon_set(poly, 3, tri);
        polygon_drawFillB(poly, img, iceColor);
    }

    // Save the image
    image_write(img, "ice_cream.ppm");

    polygon_free(poly);
    image_free(img);
    return 0;
}