/*
  rotate.c
  This program rotates a PPM image by a specified angle.
*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "ppmIO.h"

#define USECPP 0

int main(int argc, char *argv[]) {
  Pixel *image;
  Pixel *newImage;
  int rows, cols, colors;
  float angle;
  float theta;
  long r, c;

  if(argc < 4) {
    printf("Usage: rotate <input file> <output file> <angle in degrees>\n");
    exit(-1);
  }

  angle = atof(argv[3]);
  theta = angle * M_PI / 180.0; //degrees to radians

  /* read in the image */
  image = readPPM(&rows, &cols, &colors, argv[1]);
  if(!image) {
    fprintf(stderr, "Unable to read %s\n", argv[1]);
    exit(-1);
  }

  newImage = (Pixel *) malloc(sizeof(Pixel) * rows * cols);
  if (!newImage) {
    fprintf(stderr, "Unable to allocate memory\n");
    exit(-1);
  }
  
  float cx = cols / 2.0;
  float cy = rows / 2.0;

  /* rotate the image  */
  for (r = 0; r < rows; r++) {
    for (c = 0; c < cols; c++) {
        // coordinates relative to center
        float x = c - cx;
        float y = r - cy;
        // formula for the rotation and inverse mapping
        int oldC = (int)( x * cos(theta) + y * sin(theta)+ cx);
        int oldR = (int)(-x * sin(theta) + y * cos(theta)+ cy);

        if (oldR < 0 || oldR >= rows || oldC < 0 || oldC >= cols) {
            newImage[r*cols + c].r = 0;
            newImage[r*cols + c].g = 0;
            newImage[r*cols + c].b = 0; // outside original image → black
            continue;
        }
    newImage[r * cols + c] = image[oldR * cols + oldC];
    }
  }

  /* write out the resulting image */
  writePPM(newImage, rows, cols, colors, argv[2]);

  /* free the image memory */
#if USECPP
  delete[] image;
  delete[] newImage;
#else
  free(image);
  free(newImage);
#endif

  return(0);
}
