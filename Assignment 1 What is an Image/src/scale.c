/*
  scale.c
    This program scales a PPM image by a specified factor.

*/

#include <stdio.h>
#include <stdlib.h>
#include "ppmIO.h"

#define USECPP 0

int main(int argc, char *argv[]) {
  Pixel *image;
  Pixel *newImage;
  int rows, cols, colors;
  int newRows, newCols;
  float scale;
  long r, c;

  if(argc < 4) {
    printf("Usage: scale <input file> <output file> <scale factor>\n");
    exit(-1);
  }

  scale = atof(argv[3]);

  /* check scaling variable*/
  if (scale <= 0) {
    fprintf(stderr, "Scale factor must be >0 \n");
    exit(-1);
  }

  /* read in the image */
  image = readPPM(&rows, &cols, &colors, argv[1]);
  if(!image) {
    fprintf(stderr, "Unable to read %s\n", argv[1]);
    exit(-1);
  }

  /* calculate new image size */
  newRows = (int) (rows * scale);
  newCols = (int) (cols * scale);

  newImage = (Pixel *) malloc(sizeof(Pixel) * newRows * newCols);
  if (!newImage) {
    fprintf(stderr, "Unable to allocate memory\n");
    exit(-1);
  }
  
  /* scale the image  */
  for (r = 0; r < newRows; r++) {
    for (c = 0; c < newCols; c++) {
        // find the corresponding pixel in the old image
        int oldR = (int)(r/scale);
        int oldC = (int)(c/scale);
        // if out of bounds, set to last pixel
        if (oldR >= rows) oldR = rows - 1;
        if (oldC >= cols) oldC = cols - 1;
    newImage[r*newCols + c] = image[oldR*cols + oldC];
    }
  }

  /* write out the resulting image */
  writePPM(newImage, newRows, newCols, colors, argv[2]);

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
