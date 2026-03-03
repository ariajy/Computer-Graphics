// #include "polygon.h" 
// #include "image.h"
// #include "graphics.h"

// int main() {
//     int width = 500, height = 500;

//     Image *img = image_create(height, width);

//     // ---- Colors ----
//     Color bright, mid, dark;
//     color_set(&bright, 1.0, 1.0, 0.8);  // 中心亮色
//     color_set(&mid, 1.0, 0.6, 0.3);     // 中间色
//     color_set(&dark, 0.8, 0.2, 0.0);    // 外围暗色

//     // ---- Diamond base coordinates ----
//     Point top = {250, 450};
//     Point right = {450, 250};
//     Point bottom = {250, 50};
//     Point left = {50, 250};
//     Point innerTopRight = {325, 325};
//     Point innerBottomRight = {325, 175};
//     Point innerBottomLeft = {175, 175};
//     Point innerTopLeft = {175, 325};
//     Point center = {250, 250};  // 中心点

//     Polygon *poly = polygon_create(3);

//     // ---- Four outer triangles (尖芒) ----
//     Point facet1[3] = {top, innerTopLeft, innerTopRight};
//     Point facet2[3] = {right, innerTopRight, innerBottomRight};
//     Point facet3[3] = {bottom, innerBottomRight, innerBottomLeft};
//     Point facet4[3] = {left, innerBottomLeft, innerTopLeft};

//     polygon_set(poly, 3, facet1);
//     polygon_drawFillGradientB(poly, img, mid, dark);

//     polygon_set(poly, 3, facet2);
//     polygon_drawFillGradientB(poly, img, mid, dark);

//     polygon_set(poly, 3, facet3);
//     polygon_drawFillGradientB(poly, img, mid, dark);

//     polygon_set(poly, 3, facet4);
//     polygon_drawFillGradientB(poly, img, mid, dark);

//     // ---- Center triangles (光泽感) ----
//     Point centerTri1[3] = {center, innerTopLeft, innerTopRight};
//     Point centerTri2[3] = {center, innerTopRight, innerBottomRight};
//     Point centerTri3[3] = {center, innerBottomRight, innerBottomLeft};
//     Point centerTri4[3] = {center, innerBottomLeft, innerTopLeft};

//     polygon_set(poly, 3, centerTri1);
//     polygon_drawFillGradientB(poly, img, bright, mid);

//     polygon_set(poly, 3, centerTri2);
//     polygon_drawFillGradientB(poly, img, bright, mid);

//     polygon_set(poly, 3, centerTri3);
//     polygon_drawFillGradientB(poly, img, bright, mid);

//     polygon_set(poly, 3, centerTri4);
//     polygon_drawFillGradientB(poly, img, bright, mid);

//     // ---- Save image ----
//     image_write(img, "creative_gem.ppm");

//     polygon_free(poly);
//     image_free(img);

//     return 0;
// }

#include "polygon.h"
#include "image.h"
#include "graphics.h"

int main() {
    int width = 500, height = 300;
    Image *img = image_create(height, width);

    // ---- Colors ----
    Color gold, darkGold;
    color_set(&gold, 1.0, 0.85, 0.0);     // 主色
    color_set(&darkGold, 0.8, 0.6, 0.0);  // 阴影色

    Polygon *poly = polygon_create(3);

    // ---- Crown base rectangle ----
    Point base[4] = {{100, 100}, {400, 100}, {400, 150}, {100, 150}};
    polygon_set(poly, 4, base);
    polygon_drawFillGradientB(poly, img, darkGold, gold);

    // ---- Crown points (triangles) ----
    Point tip1[3] = {{100,150}, {140,150}, {120,200}};
    Point tip2[3] = {{180,150}, {220,150}, {200,220}};
    Point tip3[3] = {{260,150}, {300,150}, {280,210}};
    Point tip4[3] = {{340,150}, {380,150}, {360,200}};

    polygon_set(poly,3, tip1);
    polygon_drawFillGradientB(poly, img, gold, darkGold);
    polygon_set(poly,3, tip2);
    polygon_drawFillGradientB(poly, img, gold, darkGold);
    polygon_set(poly,3, tip3);
    polygon_drawFillGradientB(poly, img, gold, darkGold);
    polygon_set(poly,3, tip4);
    polygon_drawFillGradientB(poly, img, gold, darkGold);

    // ---- Save image ----
    image_write(img, "crown_simple.ppm");

    polygon_free(poly);
    image_free(img);
    return 0;
}