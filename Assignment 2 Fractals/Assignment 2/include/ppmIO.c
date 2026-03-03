// These functions read and write ppm files in the format output by cqcam and xv. 
// Written by Elizabeth Gordon 6-98
// Modified to read xv output images by Bruce Maxwell 7-98

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ppmIO.h"

#define USECPP 0

// read in rgb values from the ppm file output by cqcam
// Pixel *readPPM(int *rows, int *cols, int * colors, char *filename) {
//    char tag[40];
//    Pixel *image;
//    FILE *fp;
//    int read, num[3], curchar;

//    if(filename != NULL && strlen(filename))
//      fp = fopen(filename, "r");
//    else
//      fp = stdin;

//    if(fp) {
//      fscanf(fp, "%s\n", tag);

//      // Read the "magic number" at the beginning of the ppm
//      if (strncmp(tag, "P6", 40) != 0) {
//        fprintf(stderr, "not a ppm!\n");
//        exit(1);
//      }
     
//      // Read the rows, columns, and color depth output by cqcam
//      // need to read in three numbers and skip any lines that start with a #
//      read = 0;
//      while(read < 3) {
//        curchar = fgetc(fp);
//        if((char)curchar == '#') { // skip this line
// 	 while(fgetc(fp) != '\n')
// 	   /* do nothing */;
//        }
//        else {
// 	 ungetc(curchar, fp);
// 	 fscanf(fp, "%d", &(num[read]));
// 	 read++;
//        }
//      }
//      while(fgetc(fp) != '\n')
//        /* pass the last newline character */;

//      *cols = num[0];
//      *rows = num[1];
//      *colors = num[2];

//      if(*cols > 0 && *rows > 0) {
// #if USECPP
//        image = new Pixel[(*rows) * (*cols)];
// #else
//        image = (Pixel *)malloc(sizeof(Pixel)* (*rows) * (*cols));
// #endif
//        if(image) {
// 	 // Read the data
// 	 fread(image, sizeof(Pixel), (*rows) * (*cols), fp);

// 	 if(fp != stdin)
// 	   fclose(fp);

// 	 return(image);
//        }
//      }

//    }
   
//    return(NULL);
     
// } // end read_ppm


// // Modified to write ppm files in Windows binary format
// void writePPM(Pixel *image, int rows, int cols, int colors, char *filename)
// {
//     FILE *fp;

//     if (filename != NULL && strlen(filename))
//         fp = fopen(filename, "wb");
//     else
//         fp = stdout;

//     if (!fp) {
//         fprintf(stderr, "Unable to open output file\n");
//         return;
//     }

//     fprintf(fp, "P6\n");
//     fprintf(fp, "%d %d\n%d\n", cols, rows, colors);

//     for (int i = 0; i < rows * cols; i++) {
//         fputc(image[i].r, fp);
//         fputc(image[i].g, fp);
//         fputc(image[i].b, fp);
//     }

//     fclose(fp);
// }

// // // Write the modified image out as a ppm in the correct format to be read by 
// // // read_ppm.  xv will read these properly.
// // void writePPM(Pixel *image, int rows, int cols, int colors, char *filename)
// // {
// //   FILE *fp;

// //   if(filename != NULL && strlen(filename))
// //     fp = fopen(filename, "w");
// //   else
// //     fp = stdout;

// //   if(fp) {
// //     fprintf(fp, "P6\n");
// //     fprintf(fp, "%d %d\n%d\n", cols, rows, colors);

// //     fwrite(image, sizeof(Pixel), rows * cols, fp);
// //   }

// //   fclose(fp);

// // } // end write_ppm 


// // Write the modified image out as a pgm in the correct format
// void writePGM(unsigned char *image, long rows, long cols, int intensities, char *filename)
// {
//   FILE *fp;

//   if(filename != NULL && strlen(filename))
//     fp = fopen(filename, "w");
//   else
//     fp = stdout;

//   if(fp) {
//     fprintf(fp, "P5\n");
//     fprintf(fp, "%ld %ld\n%d\n", cols, rows, intensities);

//     fwrite(image, sizeof(unsigned char), rows * cols, fp);
//   }

//   if(fp != stdout)
//     fclose(fp);
// } // end write_pgm 


// // read in intensity values from the pgm file
// unsigned char *readPGM(int *rows, int *cols, int *intensities, char *filename) {
//    char tag[40];
//    unsigned char *image;
//    FILE *fp;
//    int read, num[3], curchar;

//    if(filename != NULL && strlen(filename))
//      fp = fopen(filename, "r");
//    else
//      fp = stdin;

//    if(fp) {
//      fscanf(fp, "%s\n", tag);

//      // Read the "magic number" at the beginning of the ppm
//      if (strncmp(tag, "P5", 40) != 0) {
//        fprintf(stderr, "not a ppm!\n");
//        exit(1);
//      }
     
//      // Read the rows, columns, and color depth output by cqcam
//      // need to read in three numbers and skip any lines that start with a #
//      read = 0;
//      while(read < 3) {
//        curchar = fgetc(fp);
//        if((char)curchar == '#') { // skip this line
// 	 while(fgetc(fp) != '\n')
// 	   /* do nothing */;
//        }
//        else {
// 	 ungetc(curchar, fp);
// 	 fscanf(fp, "%d", &(num[read]));
// 	 read++;
//        }
//      }
//      while(fgetc(fp) != '\n')
//        /* pass the last newline character */;

//      *cols = num[0];
//      *rows = num[1];
//      *intensities = num[2];

//      if(*intensities != 255) {
//        printf("Unable to read this file correctly\n");
//        return(NULL);
//      }

//      if(*cols > 0 && *rows > 0) {
// #if USECPP
//        image = new unsigned char[(*rows) * (*cols)];
// #else
//        image = (unsigned char *)malloc(sizeof(unsigned char) * (*rows) * (*cols));
// #endif
//        if(image) {
// 	 // Read the data
// 	 fread(image, sizeof(unsigned char), (*rows) * (*cols), fp);

// 	 if(fp != stdin)
// 	   fclose(fp);

// 	 return(image);
//        }
//      }

//    }
   
//    return(NULL);
     
// } // end read_pgm

Pixel *readPPM(int *rows, int *cols, int *colors, char *filename) {
    char tag[3];
    Pixel *image = NULL;
    FILE *fp;
    int read, num[3], curchar;

    if(filename != NULL && strlen(filename))
        fp = fopen(filename, "r");
    else
        fp = stdin;

    if(!fp) return NULL;

    fscanf(fp, "%2s", tag);  // magic number P3 or P6

    if(strcmp(tag, "P6") != 0 && strcmp(tag, "P3") != 0) {
        fprintf(stderr, "not a ppm!\n");
        fclose(fp);
        return NULL;
    }

    // Read width, height, max color
    read = 0;
    while(read < 3) {
        curchar = fgetc(fp);
        if((char)curchar == '#') {
            while(fgetc(fp) != '\n'); // skip comment line
        } else {
            ungetc(curchar, fp);
            fscanf(fp, "%d", &(num[read]));
            read++;
        }
    }
    while(fgetc(fp) != '\n'); // skip last newline

    *cols = num[0];
    *rows = num[1];
    *colors = num[2];

    if(*cols <= 0 || *rows <= 0) {
        fclose(fp);
        return NULL;
    }

#if USECPP
    image = new Pixel[(*rows) * (*cols)];
#else
    image = (Pixel *)malloc(sizeof(Pixel) * (*rows) * (*cols));
#endif

    if(!image) {
        fclose(fp);
        return NULL;
    }

    if(strcmp(tag, "P6") == 0) {
        // Binary read
        fread(image, sizeof(Pixel), (*rows) * (*cols), fp);
    } else {
        // ASCII read
        for(long i = 0; i < (long)(*rows) * (*cols); i++) {
            int r, g, b;
            fscanf(fp, "%d %d %d", &r, &g, &b);
            image[i].r = r;
            image[i].g = g;
            image[i].b = b;
        }
    }

    if(fp != stdin)
        fclose(fp);

    return image;
}

void writePPM(Pixel *image, int rows, int cols, int colors, char *filename, int ascii) {
    FILE *fp;

    if(filename != NULL && strlen(filename))
        fp = fopen(filename, ascii ? "w" : "wb");
    else
        fp = ascii ? stdout : stdout;

    if(!fp) {
        fprintf(stderr, "Unable to open output file\n");
        return;
    }

    if(ascii) {
        fprintf(fp, "P3\n");
        fprintf(fp, "%d %d\n%d\n", cols, rows, colors);
        for(int i = 0; i < rows * cols; i++)
            fprintf(fp, "%d %d %d\n", image[i].r, image[i].g, image[i].b);
    } else {
        fprintf(fp, "P6\n");
        fprintf(fp, "%d %d\n%d\n", cols, rows, colors);
        for(int i = 0; i < rows * cols; i++) {
            fputc(image[i].r, fp);
            fputc(image[i].g, fp);
            fputc(image[i].b, fp);
        }
    }

    fclose(fp);
}
