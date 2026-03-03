/*
  makemask.c

  This program reads in a PPM image file and creates a mask image
  where green screen pixels are turned to black and all other pixels
  are turned to white.

  Usage: makemask <input file> <output file>

  where <input file> is the name of the PPM image to read and
  <output file> is the name of the PPM image to write.

*/

#include <stdio.h>
#include <stdlib.h>
#include "ppmIO.h"

#define USECPP 0

int main(int argc, char *argv[]) {
  Pixel *image;
  int rows, cols, colors;
  long imagesize;
  long i;

  if(argc < 3) {
    printf("Usage: makemask <input file> <output file>\n");
    exit(-1);
  }

  /* read in the image */
  image = readPPM(&rows, &cols, &colors, argv[1]);
  if(!image) {
    fprintf(stderr, "Unable to read %s\n", argv[1]);
    exit(-1);
  }

  /* calculate the image size */
  imagesize = (long)rows * (long)cols;

  /* mess with the image here  */
  for(i=0;i<imagesize;i++) {
    unsigned char R = image[i].r;
    unsigned char G = image[i].g;
    unsigned char B = image[i].b;

    int maxRB = (R > B) ? R : B;

    if (
        G > 50 &&              
        G - maxRB > 30          
    ) {
        image[i].r = 0;
        image[i].g = 0;
        image[i].b = 0;   // green screen → black
    }
    else {
        image[i].r = 255;
        image[i].g = 255;
        image[i].b = 255; // foreground → white
    }
  }

  /* write out the resulting image */
  writePPM(image, rows, cols, colors /* s/b 255 */, argv[2]);

  /* free the image memory */
#if USECPP
  delete[] image;
#else
  free(image);
#endif

  return(0);
}
