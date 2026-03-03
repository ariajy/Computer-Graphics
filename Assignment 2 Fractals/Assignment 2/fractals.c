#include <math.h>
#include <stdio.h>
#include "fractals.h"
#include "image.h"

/* Mandelbrot Set Functions */

/**
 * Compute the number of iterations for a single point (x, y) in the Mandelbrot set.
 *
 * @param x      Real part of the complex coordinate
 * @param y      Imaginary part of the complex coordinate
 * @param maxIter Maximum number of iterations to test for divergence
 * @return       Iteration count before divergence (used for coloring)
 */

int mandelbrot_iter(float x, float y, int maxIter) {
    float zx = 0.0f;
    float zy = 0.0f;
    int iter = 0;

    // Iterate the Mandelbrot recurrence: z = z^2 + c
    while (zx*zx + zy*zy < 4.0f && iter < maxIter) {
        float xt = zx*zx - zy*zy + x;
        float yt = 2.0f*zx*zy + y;
        zx = xt;
        zy = yt;
        iter++;
    }

    return iter;
}

/**
 * Generate a grayscale Mandelbrot fractal image.
 *
 * @param dst Destination image
 * @param x0  Left boundary of the view in the complex plane
 * @param y0  Top boundary of the view in the complex plane
 * @param dx  Width of the view in the complex plane
 */
void mandelbrot_grayscale(Image *dst, float x0, float y0, float dx) {
    int i, j;
    int maxIter = 100;
    float dy = dx * dst->rows / dst->cols; // preserve aspect ratio

    for (i = 0; i < dst->rows; i++) {
        for (j = 0; j < dst->cols; j++) {
            float x = x0 + dx * j / dst->cols;
            float y = y0 + dy * i / dst->rows;

            int iter = mandelbrot_iter(x, y, maxIter);
            float t = (float)iter / maxIter;

            // Set pixel as grayscale (same value for R, G, B channels)
            image_setc(dst, i, j, 0, t);
            image_setc(dst, i, j, 1, t);
            image_setc(dst, i, j, 2, t);
        }
    }
}

/**
 * Generate a colored Mandelbrot fractal image using a smooth gradient.
 *
 * @param dst Destination image
 * @param x0  Left boundary of the view in the complex plane
 * @param y0  Top boundary of the view in the complex plane
 * @param dx  Width of the view in the complex plane
 */

void mandelbrot_color(Image *dst, float x0, float y0, float dx) {
    int i, j;
    int maxIter = 100;
    float dy = dx * dst->rows / dst->cols;

    for (i = 0; i < dst->rows; i++) {
        for (j = 0; j < dst->cols; j++) {
            float x = x0 + dx * j / dst->cols;
            float y = y0 + dy * i / dst->rows;

            int iter = mandelbrot_iter(x, y, maxIter);
            float t = (float)iter / maxIter;

            // Map iteration count to RGB using smooth polynomial gradients
            float r = 9.0f  * (1 - t) * t * t * t;
            float g = 15.0f * (1 - t) * (1 - t) * t * t;
            float b = 8.5f  * (1 - t) * (1 - t) * (1 - t) * t;

            image_setc(dst, i, j, 0, r);
            image_setc(dst, i, j, 1, g);
            image_setc(dst, i, j, 2, b);
        }
    }
}

/* Julia Set Functions */

/**
 * Generate a Julia set fractal (grayscale) for a fixed parameter c.
 *
 * @param dst Destination image
 * @param x0  Left boundary of the view in the complex plane
 * @param y0  Top boundary of the view in the complex plane
 * @param dx  Width of the view in the complex plane
 */
void julia1(Image *dst, float x0, float y0, float dx) {
    int i, j;
    int maxIter = 200;

    // Fixed Julia set parameter (c = cx + i*cy)
    float cx = 0.7454054f;
    float cy = 0.1130063f;

    float dy = dx * dst->rows / dst->cols;

    for (i = 0; i < dst->rows; i++) {
        for (j = 0; j < dst->cols; j++) {

            float zx = x0 + dx * j / dst->cols;
            float zy = y0 + dy * i / dst->rows;

            int iter = 0;

            // Iterate the Julia recurrence: z = z^2 - c
            while (zx*zx + zy*zy < 4.0f && iter < maxIter) {
                float xt = zx*zx - zy*zy - cx; //real part update
                zy = 2.0f*zx*zy - cy; //imaginary part update
                zx = xt;
                iter++;
            }

            // Set greyscale pixel 
            float t = (float)iter / maxIter;
            image_setc(dst, i, j, 0, t);
            image_setc(dst, i, j, 1, t);
            image_setc(dst, i, j, 2, t);
        }
    }
}

/**
 * Extension: Generate a Julia set fractal (different parameter c) in grayscale.
 */
void julia2(Image *dst, float x0, float y0, float dx) {
    int i, j;
    int maxIter = 200;

    float cx = -0.7f;
    float cy = 0.27015f;

    float dy = dx * dst->rows / dst->cols;

    for (i = 0; i < dst->rows; i++) {
        for (j = 0; j < dst->cols; j++) {

            float zx = x0 + dx * j / dst->cols;
            float zy = y0 + dy * i / dst->rows;

            int iter = 0;

            // Iterate the Julia recurrence: z = z^2 + c
            while (zx*zx + zy*zy < 4.0f && iter < maxIter) {
                float xt = zx*zx - zy*zy + cx;
                zy = 2.0f*zx*zy + cy;
                zx = xt;
                iter++;
            }

            float t = (float)iter / maxIter;
            image_setc(dst, i, j, 0, t);
            image_setc(dst, i, j, 1, t);
            image_setc(dst, i, j, 2, t);
        }
    }
}

/**
 * Generate a colored Julia set using sinusoidal gradient mapping.
 */
void julia2_color(Image *dst, float x0, float y0, float dx) {
    int i, j;
    int maxIter = 200;

    // Julia set parameter c = cx + i*cy
    float cx = -0.7f;
    float cy = 0.27015f;

    // Scale dy to preserve aspect ratio
    float dy = dx * dst->rows / dst->cols;

    for (i = 0; i < dst->rows; i++) {
        for (j = 0; j < dst->cols; j++) {

            // Map pixel to complex plane
            float zx = x0 + dx * j / dst->cols;
            float zy = y0 + dy * i / dst->rows;

            int iter = 0;

            // Iterate the Julia recurrence: z = z^2 + c
            while (zx*zx + zy*zy < 4.0f && iter < maxIter) {
                float xt = zx*zx - zy*zy + cx;   // real part
                zy = 2.0f*zx*zy + cy;           // imaginary part
                zx = xt;
                iter++;
            }

            // Normalize iteration count
            float t = (float)iter / maxIter;

            // Map iteration to color channels for gradient effect
            float r = 0.0f;                              
            float g = 0.2f + 0.2f * sin(t * 3.1415f);   
            float b = 0.5f + 0.5f * cos(t * 3.1415f);


            // Set pixel color
            image_setc(dst, i, j, 0, r);
            image_setc(dst, i, j, 1, g);
            image_setc(dst, i, j, 2, b);
        }
    }
}



/* Noise */

/**
 * Linear interpolation between two values a and b.
 * 
 * @param a Start value
 * @param b End value
 * @param t Interpolation factor in [0,1]
 * @return Interpolated value at fraction t between a and b
 *
 * When t=0, returns a; when t=1, returns b. Values in between 
 * are linearly scaled.
 */
static double lerp(double a, double b, double t) {
    return a + t * (b - a);
}

/**
 * Smoothstep function to smooth the interpolation factor.
 *
 * @param t Input value in [0,1]
 * @return Smoothed output in [0,1]
 *
 * This applies a cubic polynomial t*t*(3-2*t) which starts 
 * and ends with zero slope, creating smooth transitions without sharp edges.
 */
static double smoothstep(double t) {
    return t * t * (3.0 - 2.0 * t);
}

/**
 * Simple deterministic hash function mapping integer coordinates to [0,1].
 *
 * @param x X coordinate (integer)
 * @param y Y coordinate (integer)
 * @return Pseudo-random value in [0,1]
 *
 * Uses bitwise operations and large prime multipliers to scramble
 * integer inputs. Result is normalized to [0,1] for use in noise functions.
 */
static double hash(int x, int y) {
    int n = x * 374761393 + y * 668265263;
    n = (n ^ (n >> 13)) * 1274126177;
    return (n & 0x7fffffff) / (double)0x7fffffff;
}

/**
 * Compute 2D value noise at fractional coordinates (x, y).
 *
 * @param x X coordinate (double)
 * @param y Y coordinate (double)
 * @return Noise value in [0,1]
 *
 * 1. Identify the integer grid cell containing (x, y).
 * 2. Compute fractional position inside the cell (sx, sy) and smooth it.
 * 3. Hash the four corners of the cell to get pseudo-random values.
 * 4. Bilinearly interpolate these corner values using sx and sy.
 * 5. Result is smooth noise with continuous transitions.
 */
static double value_noise(double x, double y) {
    int x0 = (int)floor(x); // integer cell start
    int y0 = (int)floor(y);
    int x1 = x0 + 1; // neighboring cell
    int y1 = y0 + 1;

    double sx = smoothstep(x - x0); // smooth fractional position in x
    double sy = smoothstep(y - y0); // smooth fractional position in y  

    // hash corner points
    double n00 = hash(x0, y0);
    double n10 = hash(x1, y0);
    double n01 = hash(x0, y1);
    double n11 = hash(x1, y1);

    // interpolate along x at top and bottom edges
    double ix0 = lerp(n00, n10, sx);
    double ix1 = lerp(n01, n11, sx);

    // interpolate along y between top and bottom
    return lerp(ix0, ix1, sy);
}

/**
 * Generate fractal noise (multi-octave value noise) for an image.
 *
 * @param img         Pointer to Image to write to
 * @param octaves     Number of noise layers to combine
 * @param persistence Factor to reduce amplitude for each higher octave
 *
 * - Fractal noise is created by combining several layers of value noise 
 *   at increasing frequency and decreasing amplitude.
 * - Each pixel's value is normalized to [0,1] and written to all RGB channels
 *   to produce a grayscale image.
 */
void image_fractal_noise(Image *img, int octaves, double persistence) {
    int i, j, o;

    // Loop over all pixels
    for (i = 0; i < img->rows; i++) {
        for (j = 0; j < img->cols; j++) {

            double amplitude = 1.0; // starting amplitude for first octave
            double frequency = 0.02; // starting frequency (spatial scale)
            double value = 0.0; // accumulated noise
            double maxValue = 0.0; // sum of amplitudes (for normalization)

            // Combine multiple octaves
            for (o = 0; o < octaves; o++) {
                double x = j * frequency; // scale coordinate by frequency
                double y = i * frequency;

                value += value_noise(x, y) * amplitude; // weighted noise
                maxValue += amplitude; // track total amplitude

                amplitude *= persistence; // reduce amplitude for next octave
                frequency *= 2.0; // double frequency for next octave
            }

            value /= maxValue;   // normalize to [0,1]

            // Write grayscale value to all RGB channels
            image_setc(img, i, j, 0, value);
            image_setc(img, i, j, 1, value);
            image_setc(img, i, j, 2, value);
        }
    }
}
