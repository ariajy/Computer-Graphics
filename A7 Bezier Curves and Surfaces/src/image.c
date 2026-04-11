/*
 * Assignment7: Bezier Curves and Surfaces
 * Name: Aria
 *
 * Floating-point framebuffer: row-major FPixel array with PPM P6 export (binary RGB, 8 bits/channel).
 * Row index is vertical (y), column index is horizontal (x); image_setColor(src, row, col, ...).
 */

#include "graphics.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * image_init -- Zero dimensions and clear the data pointer (does not free old storage).
 */
void image_init(Image *src) {
    src->rows = src->cols = 0;
    src->data = NULL;
}

/*
 * image_create -- Allocate an Image wrapper and optionally allocate pixel storage.
 *
 * If rows or cols are non-positive, no buffer is allocated and the Image is returned with
 * zero size (caller may still use the struct as a placeholder).
 *
 * Returns:
 *   Pointer to Image, or NULL if malloc fails at the top level or during image_alloc.
 */
Image *image_create(int rows, int cols) {
    Image *src = (Image *)malloc(sizeof(Image));
    if (!src)
        return NULL;
    image_init(src);
    if (rows <= 0 || cols <= 0) {
        src->rows = src->cols = 0;
        src->data = NULL;
        return src;
    }
    if (image_alloc(src, rows, cols) != 0) {
        free(src);
        return NULL;
    }
    return src;
}

/*
 * image_dealloc -- Free the pixel buffer and reset dimensions to zero.
 */
void image_dealloc(Image *src) {
    if (!src)
        return;
    free(src->data);
    src->data = NULL;
    src->rows = src->cols = 0;
}

/*
 * image_free -- Deallocate the image buffer and the Image struct itself.
 */
void image_free(Image *src) {
    if (!src)
        return;
    image_dealloc(src);
    free(src);
}

/*
 * image_alloc -- (Re)allocate the framebuffer to rows x cols, zero-initialized.
 *
 * Returns:
 *   0 on success, -1 on failure or invalid arguments.
 */
int image_alloc(Image *src, int rows, int cols) {
    if (!src)
        return -1;
    if (rows > 0 && cols > 0) {
        image_dealloc(src);
        src->data = (FPixel *)calloc((size_t)rows * (size_t)cols, sizeof(FPixel));
        if (!src->data)
            return -1;
        src->rows = rows;
        src->cols = cols;
        for (int i = 0; i < rows * cols; i++) {
            src->data[i].rgb[0] = src->data[i].rgb[1] = src->data[i].rgb[2] = 0.0f;
            src->data[i].a = 1.0f;
            src->data[i].z = 1.0f;
        }
        return 0;
    }
    image_dealloc(src);
    src->rows = src->cols = 0;
    return 0;
}

/*
 * image_reset -- Set every pixel to black RGB while preserving dimensions.
 */
void image_reset(Image *src) {
    if (!src || !src->data)
        return;
    for (int i = 0; i < src->rows * src->cols; i++) {
        src->data[i].rgb[0] = src->data[i].rgb[1] = src->data[i].rgb[2] = 0.0f;
        src->data[i].a = 1.0f;
        src->data[i].z = 1.0f;
    }
}

/*
 * image_fillrgb -- Fill the entire image with a uniform (r,g,b) color in [0,1].
 */
void image_fillrgb(Image *src, float r, float g, float b) {
    if (!src || !src->data)
        return;
    for (int i = 0; i < src->rows * src->cols; i++) {
        src->data[i].rgb[0] = r;
        src->data[i].rgb[1] = g;
        src->data[i].rgb[2] = b;
        src->data[i].a = 1.0f;
        src->data[i].z = 1.0f;
    }
}

/*
 * image_getf -- Return the FPixel at (r, c) or a zero-initialized FPixel if out of bounds.
 */
FPixel image_getf(Image *src, int r, int c) {
    FPixel z = {0};
    if (!src || !src->data || r < 0 || c < 0 || r >= src->rows || c >= src->cols)
        return z;
    return src->data[r * src->cols + c];
}

/*
 * image_setf -- Write a full FPixel at (r, c) if within bounds.
 */
void image_setf(Image *src, int r, int c, FPixel val) {
    if (!src || !src->data || r < 0 || c < 0 || r >= src->rows || c >= src->cols)
        return;
    src->data[r * src->cols + c] = val;
}

/*
 * image_setColor -- Set RGB from a Color at (r, c); alpha/z in FPixel are left unchanged except
 * through direct FPixel assignment elsewhere.
 */
void image_setColor(Image *src, int r, int c, Color val) {
    if (!src || !src->data || r < 0 || c < 0 || r >= src->rows || c >= src->cols)
        return;
    FPixel *p = &src->data[r * src->cols + c];
    p->rgb[0] = val.c[0];
    p->rgb[1] = val.c[1];
    p->rgb[2] = val.c[2];
}

/*
 * image_getColor -- Read RGB components into a Color struct at (r, c).
 */
Color image_getColor(Image *src, int r, int c) {
    Color out = {{0, 0, 0}};
    if (!src || !src->data || r < 0 || c < 0 || r >= src->rows || c >= src->cols)
        return out;
    FPixel *p = &src->data[r * src->cols + c];
    out.c[0] = p->rgb[0];
    out.c[1] = p->rgb[1];
    out.c[2] = p->rgb[2];
    return out;
}

/*
 * image_write -- Export the image as a binary PPM (P6): header then raw RGB bytes per pixel.
 *
 * Returns:
 *   0 on success, -1 if file cannot be opened or src is invalid.
 */
int image_write(Image *src, char *filename) {
    if (!src || !src->data || !filename)
        return -1;
    FILE *fp = fopen(filename, "wb");
    if (!fp)
        return -1;
    fprintf(fp, "P6\n%d %d\n255\n", src->cols, src->rows);
    for (int y = 0; y < src->rows; y++) {
        for (int x = 0; x < src->cols; x++) {
            FPixel *p = &src->data[y * src->cols + x];
            unsigned char r = (unsigned char)(fminf(1.0f, fmaxf(0.0f, p->rgb[0])) * 255.0f);
            unsigned char g = (unsigned char)(fminf(1.0f, fmaxf(0.0f, p->rgb[1])) * 255.0f);
            unsigned char b = (unsigned char)(fminf(1.0f, fmaxf(0.0f, p->rgb[2])) * 255.0f);
            fputc(r, fp);
            fputc(g, fp);
            fputc(b, fp);
        }
    }
    fclose(fp);
    return 0;
}
