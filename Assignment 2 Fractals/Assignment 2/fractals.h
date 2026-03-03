#ifndef FRACTALS_H
#define FRACTALS_H

#include "image.h"

// Fill an image with fractal noise
void image_fractal_noise(
    Image *img,
    int octaves,
    double persistence
);

int mandelbrot_iter(float x, float y, int maxIter);
void mandelbrot_grayscale(Image *dst, float x0, float y0, float dx);
void mandelbrot_color(Image *dst, float x0, float y0, float dx);
void julia1(Image *src, float x0, float y0, float dx);
void julia2(Image *src, float x0, float y0, float dx);
void julia2_color(Image *src, float x0, float y0, float dx);

#endif
