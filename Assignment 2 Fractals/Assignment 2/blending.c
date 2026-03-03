/*
    blending.c
    
    This program blends a foreground image onto a background image
    using a mask image to determine the transparency of the foreground.
    
    Usage: blending foreground.ppm background.ppm mask.ppm dx dy out.ppm
    
    where dx and dy specify the offset of the foreground image on the background.
*/

#include <stdio.h>
#include <stdlib.h>
#include "ppmIO.h"

#define USECPP 0

int main(int argc, char *argv[]) {
  Pixel *fg, *bg, *mask, *out;
  int fg_rows, fg_cols;
  int bg_rows, bg_cols;
  int mask_rows, mask_cols;
  long bg_size;
  long i;
  int dx, dy;
  int fg_max, bg_max, mask_max;

  if(argc < 7) {
    printf("Usage: %s foreground.ppm background.ppm mask.ppm dx dy out.ppm\n", argv[0]);
    exit(-1);
  }

  dx = atoi(argv[4]);
  dy = atoi(argv[5]);
  float scale = atof(argv[6]);

  /* read in the images */
  fg = readPPM(&fg_rows, &fg_cols, &fg_max, argv[1]);
  if(!fg) {
    fprintf(stderr, "Unable to read %s\n", argv[1]);
    exit(-1);
  }
  bg = readPPM(&bg_rows, &bg_cols, &bg_max, argv[2]);
  if (!bg) {
    fprintf(stderr, "Unable to read %s\n", argv[2]);
    exit(-1);
  }
  mask = readPPM(&mask_rows, &mask_cols, &mask_max, argv[3]);
  if (!mask) {
    fprintf(stderr, "Unable to read %s\n", argv[3]);
    exit(-1);
  }

  /* Size Check*/
  if (fg_rows != mask_rows || fg_cols != mask_cols) {
    fprintf(stderr, "Foreground and mask size mismatch \n");
    exit(-1);
  }
  /* calculate the background size */
  bg_size = (long)bg_rows * (long)bg_cols;

  /* allocate the memory*/
  out = (Pixel *)malloc(bg_size* sizeof(Pixel));
  if (!out) {
    fprintf(stderr, "Unable to allocate output image\n");
    exit(-1);
  }

  /* copy the backgroud*/
  for(i=0;i<bg_size;i++) {
    out[i] = bg[i];
  }

  /* blending  */
  for(int y = 0; y < fg_rows; y++) {
    for (int x = 0; x < fg_cols; x++){
        int X = x + dx;
        int Y = y + dy;
        /* Skip if out of the background's scope*/
        if (X < 0 || X >= bg_cols || Y < 0 || Y >= bg_rows) {
            continue;
        }
        int fg_idx = y * fg_cols + x;
        int mask_idx = fg_idx;
        int bg_idx = Y * bg_cols + X;
    // Since mask is grey scale, rgb is the same number.
    // Here we use red.
    float alpha = mask[mask_idx].r / 255.0f;
    out[bg_idx].r = alpha * fg[fg_idx].r + (1-alpha) * bg[bg_idx].r;
    out[bg_idx].g = alpha * fg[fg_idx].g + (1-alpha) * bg[bg_idx].g;
    out[bg_idx].b = alpha * fg[fg_idx].b + (1-alpha) * bg[bg_idx].b;
        }
    }

  /* write out the resulting image */
  writePPM(out, bg_rows, bg_cols, bg_max, argv[6], 0);

  /* free the image memory */
#if USECPP
  delete[] bg;
  delete[] fg;
  delete[] mask;
  delet[] out;
#else
  free(bg);
  free(fg);
  free(mask);
  free(out);
#endif

  return(0);
}
