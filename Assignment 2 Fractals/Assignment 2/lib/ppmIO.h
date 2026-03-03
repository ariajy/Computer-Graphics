#ifndef PPMIO_H

#define PPMIO_H

typedef struct {
  unsigned char r;
  unsigned char g;
  unsigned char b;
} Pixel;

// Read a PPM file (supports both P3 ASCII and P6 binary formats)
Pixel *readPPM(int *rows, int *cols, int *colors, char *filename);

// Write a PPM file
// ascii = 1 → output P3 ASCII
// ascii = 0 → output P6 binary
void writePPM(Pixel *image, int rows, int cols, int colors, char *filename, int ascii);

// Read a PGM file
unsigned char *readPGM(int *rows, int *cols, int *intensities, char *filename);

// Write a PGM file
void writePGM(unsigned char *image, long rows, long cols, int intensities, char *filename);

#endif
