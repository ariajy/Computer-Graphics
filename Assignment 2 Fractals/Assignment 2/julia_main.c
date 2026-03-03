#include "image.h"
#include "fractals.h"

/**
 * Main program: generate and save Julia set fractal images.
 *
 * Creates three images:
 * 1. julia1.ppm       - Julia set with parameter set 1 (grayscale)
 * 2. julia2.ppm       - Julia set with parameter set 2 (grayscale)
 * 3. julia2_color.ppm - Julia set with parameter set 2 (colored)
 *
 * Each image is 400x400 pixels.
 */
int main() {
    Image *img1, *img2, *img2_col;
    int rows = 400;
    int cols = 400;

    img1 = image_create(rows, cols);
    img2 = image_create(rows, cols);
    img2_col = image_create(rows, cols);
    
    julia1(img1, -0.1f, -0.1f, 0.2f);
    julia2(img2, -0.1f, -0.1f, 0.2f);
    julia2_color(img2_col, -0.1f, -0.1f, 0.2f);

    image_write(img1, "julia1.ppm");
    image_write(img2, "julia2.ppm");
    image_write(img2_col, "julia2_color.ppm");

    image_free(img1);
    image_free(img2);
    image_free(img2_col);

    return 0;
}
