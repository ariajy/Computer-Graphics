#include "image.h"
#include "fractals.h"

/**
 * Main program: generate fractal noise images.
 *
 * Produces two images:
 * 1. noise.ppm   - Raw fractal noise (grayscale), required for assignment
 * 2. terrain.ppm - Colored fractal noise for a terrain-style visual effect
 */
int main() {
    Image *img;

    // Generate raw fractal noise (grayscale)
    img = image_create(750, 1000);
    image_fractal_noise(img, 6, 0.5); // 6 octaves, persistence = 0.5
    image_write(img, "noise.ppm");
    image_free(img);

    // Generate colored terrain-style fractal noise
    img = image_create(400, 400);
    image_fractal_noise(img, 7, 0.55);

    // Map grayscale noise values to terrain colors: water, land, mountains
    for (int i = 0; i < img->rows; i++) {
        for (int j = 0; j < img->cols; j++) {
            float v = image_getc(img, i, j, 0);
            
            // water
            if (v < 0.4) {
                image_setc(img, i, j, 0, 0.0);
                image_setc(img, i, j, 1, 0.2);
                image_setc(img, i, j, 2, 0.6);
            }
            // land
            else if (v < 0.7) {
                image_setc(img, i, j, 0, 0.2);
                image_setc(img, i, j, 1, 0.6);
                image_setc(img, i, j, 2, 0.3);
            }
            // mountains
            else {
                image_setc(img, i, j, 0, v);
                image_setc(img, i, j, 1, v);
                image_setc(img, i, j, 2, v);
            }
        }
    }

    // Save image
    image_write(img, "terrain.ppm");
    image_free(img);

    return 0;
}
