#include "image.h"
#include "fractals.h"

/**
 * Main program: generate and save Mandelbrot fractal images.
 *
 * Creates two images:
 * 1. mandelbrot_grey.ppm  - Grayscale Mandelbrot set
 * 2. mandelbrot_color.ppm - Colored Mandelbrot set
 *
 * Each image has resolution 1000x750 pixels and covers the classic view
 * of the Mandelbrot set in the complex plane: [-1.5, 2.5] x [-1.5, 2.5].
 */
int main() {
    Image *img_grey, *img_col;
    int rows = 750;
    int cols = 1000;

    //Create empty image
    img_grey = image_create(rows, cols);
    img_col = image_create(rows, cols);

    // classic Mandelbrot view
    mandelbrot_grayscale(img_grey, -1.5, -1.5, 4);
    mandelbrot_color(img_col, -1.5, -1.5, 4);

    // Save
    image_write(img_grey, "mandelbrot_grey.ppm");
    image_write(img_col, "mandelbrot_color.ppm");

    // Free allocated memory
    image_free(img_grey);
    image_free(img_col);

    return 0;
}
