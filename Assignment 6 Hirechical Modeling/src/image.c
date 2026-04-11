/*
 * Assignment 6: Hirechical Modeling
 * Name: Aria
 */

/*
 * image.c — row-major RGB framebuffer, PPM export, Bresenham lines, and optional starfield.
 * Pixel (x,y) lives at data[y * cols + x]. Coordinates are integer column/row with origin top-left.
 */

#include "graphics.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(_WIN32)
static unsigned long long gfx_rand48_state = 0x1234abcd330eULL;

/* Windows lacks POSIX drand48; reseed the 48-bit LCG state (used if anything calls drand48). */
void srand48(long seedval) {
    gfx_rand48_state = (((unsigned long long)(unsigned long)seedval) << 16) + 0x330eULL;
}

/* Returns [0,1) uniform from a portable 48-bit multiplicative congruential generator. */
double drand48(void) {
    gfx_rand48_state = (0x5deece66dULL * gfx_rand48_state + 0xbULL) & ((1ULL << 48) - 1ULL);
    return (double)gfx_rand48_state / (double)(1ULL << 48);
}
#endif

/*
 * Allocates the Image wrapper and calls image_alloc. Returns NULL on malloc failure.
 * Caller should use image_free when done (frees pixel buffer and wrapper if heap-allocated).
 */
Image *image_create(int rows, int cols) {
    Image *src = (Image *)malloc(sizeof(Image));
    if (!src) {
        return NULL;
    }
    image_alloc(src, rows, cols);
    return src;
}

/* Sets dimensions and allocates a zeroed Color buffer of rows*cols pixels. */
void image_alloc(Image *src, int rows, int cols) {
    src->rows = rows;
    src->cols = cols;
    src->data = (Color *)calloc((size_t)rows * (size_t)cols, sizeof(Color));
}

/* Frees the pixel buffer and clears dimensions (does not free src if src was stack-allocated). */
void image_free(Image *src) {
    free(src->data);
    src->data = NULL;
    src->rows = src->cols = 0;
}

/* Fills every pixel with the same color *c. */
void image_clear(Image *src, Color *c) {
    for (int i = 0; i < src->rows * src->cols; i++)
        src->data[i] = *c;
}

/* Stub: reading images from disk is not implemented (returns -1). */
int image_read(Image *src, const char *filename) {
    (void)src;
    (void)filename;
    return -1;
}

/* Writes one pixel if (x,y) is inside the image bounds; otherwise no-op. */
void image_plot(Image *src, int x, int y, Color *c) {
    if (x < 0 || y < 0 || x >= src->cols || y >= src->rows)
        return;
    src->data[y * src->cols + x] = *c;
}

/*
 * Deterministic “stars”: LCG-based positions, count samples, seed 0 replaced by 1.
 * Draw before the wireframe scene so stars sit behind geometry.
 */
void image_starfield(Image *img, Color *c, int count, unsigned seed) {
    unsigned s = seed ? seed : 1u;
    for (int i = 0; i < count; i++) {
        s = s * 1103515245u + 12345u;
        int x = (int)(s % (unsigned int)(img->cols > 0 ? img->cols : 1));
        s = s * 1103515245u + 12345u;
        int y = (int)(s % (unsigned int)(img->rows > 0 ? img->rows : 1));
        image_plot(img, x, y, c);
    }
}

/* Filled square brush of roughly size×size pixels centered on (x,y). */
void image_plot_sized(Image *src, int x, int y, Color *c, float size) {
    int half = (int)floorf(size / 2.0f);
    if (half < 0)
        half = 0;
    for (int dy = -half; dy <= half; dy++)
        for (int dx = -half; dx <= half; dx++)
            image_plot(src, x + dx, y + dy, c);
}

/* Internal: stamp a (2*half+1)^2 block for anti-aliased-thick point sampling along a line. */
static void plot_thick(Image *src, int x, int y, Color *c, int half) {
    for (int dy = -half; dy <= half; dy++)
        for (int dx = -half; dx <= half; dx++)
            image_plot(src, x + dx, y + dy, c);
}

/*
 * Integer Bresenham line from (x0,y0) to (x1,y1) with stroke width.
 * Each visited pixel is expanded by floor(width/2) using plot_thick.
 */
void image_line(Image *src, int x0, int y0, int x1, int y1, Color *c, float width) {
    int half = (int)floorf(width / 2.0f);
    if (half < 0)
        half = 0;
    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx - dy;
    int x = x0, y = y0;
    for (;;) {
        plot_thick(src, x, y, c, half);
        if (x == x1 && y == y1)
            break;
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x += sx;
        }
        if (e2 < dx) {
            err += dx;
            y += sy;
        }
    }
}

/*
 * Writes a binary P6 PPM: header then rows×cols RGB bytes (clamped 0–255).
 * Silently returns if fopen fails.
 */
void image_write(Image *src, const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (!fp)
        return;
    fprintf(fp, "P6\n%d %d\n255\n", src->cols, src->rows);
    for (int y = 0; y < src->rows; y++) {
        for (int x = 0; x < src->cols; x++) {
            Color *c = &src->data[y * src->cols + x];
            unsigned char r = (unsigned char)(fminf(1.0f, fmaxf(0.0f, c->r)) * 255.0f);
            unsigned char g = (unsigned char)(fminf(1.0f, fmaxf(0.0f, c->g)) * 255.0f);
            unsigned char b = (unsigned char)(fminf(1.0f, fmaxf(0.0f, c->b)) * 255.0f);
            fputc(r, fp);
            fputc(g, fp);
            fputc(b, fp);
        }
    }
    fclose(fp);
}
