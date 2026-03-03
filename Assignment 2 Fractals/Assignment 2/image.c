#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "image.h"

/* constructor */
Image *image_create(int rows, int cols) {
    Image *img = (Image *)malloc(sizeof(Image));
    if (!img) return NULL;

    img->rows = 0;
    img->cols = 0;
    img->data = NULL;

    // Allocate pixel data if dimensions are valid
    if (rows > 0 && cols > 0) {
        image_alloc(img, rows, cols);
    }

    return img;
}

/* Destructor */
void image_free(Image *src) {
    if (!src) return;
    image_dealloc(src);
    free(src);
}

/* 
   Allocate pixel data for an Image
   Returns 1 if successful, 0 otherwise.
   Initializes all pixels to black (0,0,0). 
*/
int image_alloc(Image *src, int rows, int cols) {
    if (!src) return 0;

    src->rows = rows;
    src->cols = cols;
    src->data = (FPixel *)malloc(sizeof(FPixel) * rows * cols);

    // Check allocation
    if (!src->data) {
        src->rows = 0;
        src->cols = 0;
        return 0;
    }

    // Initialize to black
    for (int i = 0; i < rows * cols; i++) {
        src->data[i].rgb[0] = 0.0f;
        src->data[i].rgb[1] = 0.0f;
        src->data[i].rgb[2] = 0.0f;
    }

    return 1;
}

/* 
   Deallocate pixel array of an Image
   Resets rows and cols to 0 and sets data pointer to NULL.
*/
void image_dealloc(Image *src) {
    if (!src) return;

    if (src->data) {
        free(src->data);
        src->data = NULL;
    }

    src->rows = 0;
    src->cols = 0;
}

/* 
   Write image to a PPM file
   Each pixel's RGB values are converted from float [0,1] to integer [0,255].
   Returns 1 if successful, 0 otherwise. 
*/
int image_write(Image *src, char *filename) {
    if (!src || !filename) return 0;

    FILE *fp = fopen(filename, "w");
    if (!fp) return 0;

    fprintf(fp, "P3\n");
    fprintf(fp, "%d %d\n", src->cols, src->rows);
    fprintf(fp, "255\n");

    // Write pixel data
    for (int i = 0; i < src->rows; i++) {
        for (int j = 0; j < src->cols; j++) {
            FPixel p = image_getf(src, i, j);

            // Convert float RGB to int and clamp to [0,255]
            int r = (int)(255.0f * p.rgb[0]);
            int g = (int)(255.0f * p.rgb[1]);
            int b = (int)(255.0f * p.rgb[2]);

            if (r < 0) r = 0; if (r > 255) r = 255;
            if (g < 0) g = 0; if (g > 255) g = 255;
            if (b < 0) b = 0; if (b > 255) b = 255;

            fprintf(fp, "%d %d %d ", r, g, b);
        }
        fprintf(fp, "\n");
    }

    fclose(fp);
    return 1;
}

/* 
   Access pixel value (as FPixel) at row r, column c
   Returns black pixel if out-of-bounds or src is NULL. 
*/
FPixel image_getf(Image *src, int r, int c) {
    FPixel p = {{0.0f, 0.0f, 0.0f}};
    if (!src) return p;
    if (r < 0 || r >= src->rows || c < 0 || c >= src->cols) return p;

    return src->data[r * src->cols + c];
}

/*
   Set pixel value (as FPixel) at row r, column c
   Does nothing if out-of-bounds or src is NULL.
*/
void image_setf(Image *src, int r, int c, FPixel val) {
    if (!src) return;
    if (r < 0 || r >= src->rows || c < 0 || c >= src->cols) return;

    src->data[r * src->cols + c] = val;
}

/* Fill the entire image with a given FPixel value */
void image_fill(Image *src, FPixel val) {
    if (!src || !src->data) return;

    for (int i = 0; i < src->rows * src->cols; i++) {
        src->data[i] = val;
    }
}

/* Fill the entire image with a given RGB color */
void image_fillrgb(Image *src, float r, float g, float b) {
    if (!src || !src->data) return;

    for (int i = 0; i < src->rows * src->cols; i++) {
        src->data[i].rgb[0] = r;
        src->data[i].rgb[1] = g;
        src->data[i].rgb[2] = b;
    }
}

/* Set Color struct */
void color_set(Color *to, float r, float g, float b) {
    if (!to) return;
    to->c[0] = r;
    to->c[1] = g;
    to->c[2] = b;
}

/* Set pixel color using Color struct*/
void image_setColor(Image *src, int r, int c, Color val) {
    if (!src) return;
    if (r < 0 || r >= src->rows || c < 0 || c >= src->cols) return;

    src->data[r * src->cols + c].rgb[0] = val.c[0];
    src->data[r * src->cols + c].rgb[1] = val.c[1];
    src->data[r * src->cols + c].rgb[2] = val.c[2];
}

/* Get pixel color as Color struct*/
Color image_getColor(Image *src, int r, int c) {
    Color col = {{0.0f, 0.0f, 0.0f}};
    if (!src) return col;
    if (r < 0 || r >= src->rows || c < 0 || c >= src->cols) return col;

    col.c[0] = src->data[r * src->cols + c].rgb[0];
    col.c[1] = src->data[r * src->cols + c].rgb[1];
    col.c[2] = src->data[r * src->cols + c].rgb[2];

    return col;
}

/* Set individual RGB channel of a pixel
   b = 0 (R), 1 (G), 2 (B)*/
void image_setc(Image *src, int r, int c, int b, float val) {
    if (!src || !src->data) return;
    if (r < 0 || r >= src->rows || c < 0 || c >= src->cols) return;
    if (b < 0 || b > 2) return;

    src->data[r * src->cols + c].rgb[b] = val;
}

/* Reset entire image to black */
void image_reset(Image *src) {
    if (!src || !src->data) return;

    for (int i = 0; i < src->rows * src->cols; i++) {
        src->data[i].rgb[0] = 0.0f;
        src->data[i].rgb[1] = 0.0f;
        src->data[i].rgb[2] = 0.0f;
    }
}

/* Get individual RGB channel value of a pixel */
float image_getc(Image *src, int r, int c, int b) {
    return src->data[r * src->cols + c].rgb[b];
}

