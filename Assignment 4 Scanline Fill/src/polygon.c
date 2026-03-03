/*
    Name: Jingyu Wang
    Descrption: This is the implementation of polygon functions for Assignment 4. 
    It includes creating, freeing, initializing, setting, clearing, copying, printing, 
    normalizing, and drawing polygons. The drawing functions include basic outline drawing, scanline fill, and gradient fill. The code uses the scanline algorithm for filling polygons and handles both simple and triangle-specific cases.

*/
#include "polygon.h"
#include "line.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/* constructor, destructor, and utility functions */
Polygon *polygon_create() {
    Polygon *p = malloc(sizeof(Polygon)); // allocate memory for the Polygon struct
    // default to two-sided
    // as if the polygon is a piece of paper with no thickness
    // so it can be seen from both sides.
    p->oneSided = 0; 
    p->nVertex = 0; // initialize number of vertices to 0
    p->vertex = NULL; // initialize vertex pointer to NULL
    return p;
}

/* constructor with vertex list */
Polygon *polygon_createp(int numV, Point *vlist) {
    Polygon *p = polygon_create();
    // set the vertex list using the provided points
    polygon_set(p, numV, vlist);
    return p;
}

/*free the internal data for a Polygon and the Polygon pointer.*/
void polygon_free(Polygon *p) {
    // free the vertex array if it exists
    if (p->vertex != NULL) {
        free(p->vertex);
    }
    free(p);
}

/* initialize the existing Polygon to an empty Polygon. */
void polygon_init(Polygon *p) {
    p->oneSided = 0;
    p->nVertex = 0;
    p->vertex = NULL;
}

/* initialize the vertex array to the points in vlist. */
void polygon_set(Polygon *p, int numV, Point *vlist) {
    // free existing vertex array if it already exists
    if (p->vertex != NULL) {
        free(p->vertex);
    }
    // allocate new vertex array and copy points from vlist
    p->nVertex = numV;
    p->vertex = malloc(numV * sizeof(Point));
    // copy points from vlist to the polygon's vertex array
    for (int i = 0; i < numV; i++) {
        p->vertex[i] = vlist[i];
    }
}

/* free the internal data and reset the fields. */
void polygon_clear(Polygon *p) {
    if (p->vertex != NULL) {
        free(p->vertex);
    }
    p->oneSided = 0;
    p->nVertex = 0;
    p->vertex = NULL;
}

/* set the oneSided flag */
void polygon_setSided(Polygon *p, int oneSided) {
    p->oneSided = oneSided;
}

/* copy the vertex and oneSided data from one polygon to the other. */
void polygon_copy(Polygon *to, Polygon *from) {
    polygon_set(to, from->nVertex, from->vertex);
    to->oneSided = from->oneSided;
}

/* print polygon data to the stream designated by the FILE pointer. */
void polygon_print(Polygon *p, FILE *fp) {
    fprintf(fp, "Polygon: oneSided=%d nVertex=%d\n", p->oneSided, p->nVertex);
    // print each vertex
    for (int i = 0; i < p->nVertex; i++) {
        fprintf(fp, "  Vertex %d: (%f, %f, %f, %f)\n", i,
                p->vertex[i].val[0], p->vertex[i].val[1],
                p->vertex[i].val[2], p->vertex[i].val[3]);
    }
}

/* normalize the x and y values of each vertex by the homogeneous coordinate. */
void polygon_normalize(Polygon *p) {
    // loop through each vertex and normalize by the homogeneous coordinate (val[3])
    for (int i = 0; i < p->nVertex; i++) {
        double w = p->vertex[i].val[3]; // homogeneous coordinate
        // only normalize if w is not zero to avoid division by zero
        if (w != 0) {
            p->vertex[i].val[0] /= w;
            p->vertex[i].val[1] /= w;
            p->vertex[i].val[2] /= w;
            p->vertex[i].val[3] = 1.0;
        }
    }
}

/* draw the outline of the polygon using color c */
void polygon_draw(Polygon *p, Image *src, Color c) {
    if (!p || !src || p->nVertex < 2) return; // need at least 2 vertices to draw a line

    // loop through each edge of the polygon and draw a line between consecutive vertices
    for (int i = 0; i < p->nVertex; i++) {

        Point v1 = p->vertex[i]; // current vertex
        Point v2 = p->vertex[(i + 1) % p->nVertex]; // next vertex (wrap around to the first vertex)

        Line l;
        line_set(&l, v1, v2); // set the line endpoints to the current and next vertex
        line_draw(&l, src, c); // draw the line on the image using the specified color
    }
}

/* helper function for qsort to sort doubles in ascending order */
int compare_double(const void *a, const void *b) {
    double da = *(double*)a;
    double db = *(double*)b;
    if (da < db) return -1;
    if (da > db) return 1;
    return 0;
}

/* draw the filled polygon using color c with the scanline rendering algorithm. */
void polygon_drawFill(Polygon *p, Image *src, Color c) {
    // safety check: need at least 3 vertices to fill a polygon
    if (!p || p->nVertex < 3) return;
    /* find the minimum and maximum y values of the polygon 
    to determine the range of scanlines */
    int i, y;
    int n = p->nVertex;
    double ymin = p->vertex[0].val[1];
    double ymax = ymin;

    for (i = 1; i < n; i++) {
        double vy = p->vertex[i].val[1];
        if (vy < ymin) ymin = vy;
        if (vy > ymax) ymax = vy;
    }

    /* round ymin down and ymax up to get integer scanline range */
    int yStart = (int)floor(ymin);
    int yEnd   = (int)ceil(ymax);

    /* scan each scanline */
    for (y = yStart; y <= yEnd; y++) {

        double xIntersect[1000]; // array to store x-intersections of the scanline with polygon edges
        int count = 0; // count of intersections found

        /* check each edge */
        for (i = 0; i < n; i++) {
            // get the current vertex and the next vertex (wrap around)
            Point v0 = p->vertex[i];
            Point v1 = p->vertex[(i+1)%n];

            // get the y values of the vertices
            double y0 = v0.val[1];
            double y1 = v1.val[1];

            /* check if edge crosses scanline */
            if ((y0 <= y && y1 > y) ||
                (y1 <= y && y0 > y)) {

                double x0 = v0.val[0];
                double x1 = v1.val[0];

                // compute the x coordinate of the intersection of the edge with the scanline
                double x = x0 + (y - y0)*(x1 - x0)/(y1 - y0);
                // store the x-intersection in the array
                xIntersect[count++] = x;
            }
        }

        /* sort intersections */
        qsort(xIntersect, count, sizeof(double), compare_double);

        /* fill between pairs */
        for (i = 0; i < count; i += 2) {

            int xStart = (int)ceil(xIntersect[i]);
            int xEnd   = (int)floor(xIntersect[i+1]);

            for (int x = xStart; x <= xEnd; x++) {
                image_setColor(src, y, x, c);
            }
        }
    }
}

/* draw the filled polygon using color c with the Barycentric coordinates algorithm. */
void polygon_drawFillB(Polygon *p, Image *src, Color c) {
    // safety check: this function only works for triangles
    if (!p || p->nVertex != 3) return;

    /* get the vertices of the triangle */
    Point v0 = p->vertex[0];
    Point v1 = p->vertex[1];
    Point v2 = p->vertex[2];

    /* find the bounding box of the triangle to limit the area we need to check */
    double x0 = v0.val[0];
    double y0 = v0.val[1];
    double x1 = v1.val[0];
    double y1 = v1.val[1];
    double x2 = v2.val[0];
    double y2 = v2.val[1];

    /* compute the bounding box of the triangle */
    double xmin = fmin(x0, fmin(x1, x2));
    double xmax = fmax(x0, fmax(x1, x2));
    double ymin = fmin(y0, fmin(y1, y2));
    double ymax = fmax(y0, fmax(y1, y2));

    /* round the bounding box to integer pixel coordinates */
    int xStart = (int)floor(xmin);
    int xEnd   = (int)ceil(xmax);
    int yStart = (int)floor(ymin);
    int yEnd   = (int)ceil(ymax);

    /* compute the denominator of the barycentric coordinates */
    double denom = (y1 - y2)*(x0 - x2) + (x2 - x1)*(y0 - y2);

    if (denom == 0) return;  // degenerate triangle

    /* check each pixel in the bounding box to see if it's inside the triangle */
    for (int y = yStart; y <= yEnd; y++) {
        // loop through each x coordinate in the bounding box
        for (int x = xStart; x <= xEnd; x++) {

            double px = x + 0.5;
            double py = y + 0.5;
            // compute the barycentric coordinates of the pixel with respect to the triangle
            double alpha = ((y1 - y2)*(px - x2) +
                            (x2 - x1)*(py - y2)) / denom;
            double beta  = ((y2 - y0)*(px - x2) +
                            (x0 - x2)*(py - y2)) / denom;
            double gamma = 1 - alpha - beta;

            // if all barycentric coordinates are non-negative, 
            // the pixel is inside the triangle
            if (alpha >= 0 && beta >= 0 && gamma >= 0) {
                image_setColor(src, y, x, c);
            }
        }
    }
}

/* Extension1: draw the filled polygon using a gradient between c0 and c1 with the scanline rendering algorithm. */
void polygon_drawFillPattern(Polygon *p, Image *src, Color c, int pattern[][8]) {

    // Safety checks
    if(!p || !src) return;
    if(p->nVertex < 3) return;   // A polygon needs at least 3 vertices

    int i, j;
    int n = p->nVertex;

    /* ------------------------------------------------------------
       1. Find the minimum and maximum y values of the polygon
    ------------------------------------------------------------ */
    int ymin = (int)p->vertex[0].val[1];
    int ymax = (int)p->vertex[0].val[1];

    // Loop through vertices to find ymin and ymax
    for(i = 1; i < n; i++) {
        if((int)p->vertex[i].val[1] < ymin) ymin = (int)p->vertex[i].val[1];
        if((int)p->vertex[i].val[1] > ymax) ymax = (int)p->vertex[i].val[1];
    }

    /* ------------------------------------------------------------
       2. Process each scanline from ymin to ymax
    ------------------------------------------------------------ */
    for(int y = ymin; y <= ymax; y++) {

        double intersections[1000];   // Stores x-intersections
        int count = 0;

        /* --------------------------------------------------------
           3. Compute intersections between scanline and edges
        -------------------------------------------------------- */
        for(i = 0; i < n; i++) {

            Point p1 = p->vertex[i];
            Point p2 = p->vertex[(i + 1) % n];


            // Ignore horizontal edges
            if(p1.val[1] == p2.val[1])
                continue;

            // Check if scanline intersects the edge
            if((y >= (int)p1.val[1] && y < (int)p2.val[1]) || (y >= (int)p2.val[1] && y < (int)p1.val[1])) {

                // Compute x-coordinate of intersection
                double x = p1.val[0] + (double)(y - (int)p1.val[1]) *
                          (p2.val[0] - p1.val[0]) / (double)((int)p2.val[1] - (int)p1.val[1]);

                intersections[count++] = x;
            }
        }

        /* --------------------------------------------------------
           4. Sort intersection x-values (ascending order)
        -------------------------------------------------------- */
        for(i = 0; i < count - 1; i++) {
            for(j = i + 1; j < count; j++) {
                if(intersections[i] > intersections[j]) {
                    double tmp = intersections[i];
                    intersections[i] = intersections[j];
                    intersections[j] = tmp;
                }
            }
        }

        /* --------------------------------------------------------
           5. Fill pixels between pairs of intersections
        -------------------------------------------------------- */
        for(i = 0; i < count; i += 2) {

            if(i + 1 >= count)
                break;

            int xStart = (int)ceil(intersections[i]);
            int xEnd   = (int)floor(intersections[i + 1]);

            for(int x = xStart; x <= xEnd; x++) {

                /* ------------------------------------------------
                   6. Apply 8×8 repeating pattern
                ------------------------------------------------ */

                int px = x % 8;
                int py = y % 8;

                // Ensure positive modulo (important if coordinates are negative)
                if(px < 0) px += 8;
                if(py < 0) py += 8;

                // Only fill if pattern cell is active (non-zero)
                if(pattern[py][px]) {
                    image_setColor(src, y, x, c);
                }
            }
        }
    }
}

/* Extension2: draw the filled polygon using a gradient between c0 and c1 with the Barycentric coordinates algorithm. */
void polygon_drawFillGradient(Polygon *p, Image *src, Color c0, Color c1) {

    // Safety checks
    if(!p || !src) return;
    if(p->nVertex < 3) return;

    int i, j;
    int n = p->nVertex;

    /* ------------------------------------------------------------
       1. Find vertical bounds of polygon
    ------------------------------------------------------------ */
    int ymin = p->vertex[0].val[1];
    int ymax = p->vertex[0].val[1];

    for(i = 1; i < n; i++) {
        if(p->vertex[i].val[1] < ymin) ymin = p->vertex[i].val[1];
        if(p->vertex[i].val[1] > ymax) ymax = p->vertex[i].val[1];
    }

    if(ymax == ymin) return;  // avoid divide by zero

    /* ------------------------------------------------------------
       2. Process each scanline
    ------------------------------------------------------------ */
    for(int y = ymin; y <= ymax; y++) {

        double intersections[1000];
        int count = 0;

        /* --------------------------------------------------------
           3. Compute edge intersections
        -------------------------------------------------------- */
        for(i = 0; i < n; i++) {

            Point p1 = p->vertex[i];
            Point p2 = p->vertex[(i + 1) % n];

            // Ignore horizontal edges
            if(p1.val[1] == p2.val[1])
                continue;

            if((y >= p1.val[1] && y < p2.val[1]) || (y >= p2.val[1] && y < p1.val[1])) {

                double x = p1.val[0] + (double)(y - p1.val[1]) *
                          (p2.val[0] - p1.val[0]) / (double)(p2.val[1] - p1.val[1]);

                intersections[count++] = x;
            }
        }

        /* --------------------------------------------------------
           4. Sort intersection x values
        -------------------------------------------------------- */
        for(i = 0; i < count - 1; i++) {
            for(j = i + 1; j < count; j++) {
                if(intersections[i] > intersections[j]) {
                    double tmp = intersections[i];
                    intersections[i] = intersections[j];
                    intersections[j] = tmp;
                }
            }
        }

        /* --------------------------------------------------------
           5. Compute gradient parameter for this scanline
        -------------------------------------------------------- */
        double t = (double)(y - ymin) / (double)(ymax - ymin);

        Color current;
        current.c[0] = (1 - t) * c0.c[0] + t * c1.c[0];
        current.c[1] = (1 - t) * c0.c[1] + t * c1.c[1];
        current.c[2] = (1 - t) * c0.c[2] + t * c1.c[2];

        /* --------------------------------------------------------
           6. Fill between intersection pairs
        -------------------------------------------------------- */
        for(i = 0; i < count; i += 2) {

            if(i + 1 >= count)
                break;

            int xStart = (int)ceil(intersections[i]);
            int xEnd   = (int)floor(intersections[i + 1]);

            for(int x = xStart; x <= xEnd; x++) {
                image_setColor(src, y, x, current);
            }
        }
    }
}

/* Extension3: draw the filled polygon using a gradient between c0 and c1 with the Barycentric coordinates algorithm. */
void polygon_drawFillGradientB(Polygon *p, Image *src, Color c0, Color c1) {

    // Safety checks
    if(!p || !src) return;
    if(p->nVertex != 3) return;  // Barycentric fill assumes triangle

    Point v0 = p->vertex[0];
    Point v1 = p->vertex[1];
    Point v2 = p->vertex[2];

    /* ------------------------------------------------------------
       1. Compute bounding box of triangle
    ------------------------------------------------------------ */
    int xmin = v0.val[0], xmax = v0.val[0];
    int ymin = v0.val[1], ymax = v0.val[1];

    if(v1.val[0] < xmin) xmin = v1.val[0];
    if(v2.val[0] < xmin) xmin = v2.val[0];
    if(v1.val[0] > xmax) xmax = v1.val[0];
    if(v2.val[0] > xmax) xmax = v2.val[0];

    if(v1.val[1] < ymin) ymin = v1.val[1];
    if(v2.val[1] < ymin) ymin = v2.val[1];
    if(v1.val[1] > ymax) ymax = v1.val[1];
    if(v2.val[1] > ymax) ymax = v2.val[1];

    /* ------------------------------------------------------------
       2. Precompute denominator for barycentric formula
    ------------------------------------------------------------ */
    double denom = (double)((v1.val[1] - v2.val[1])*(v0.val[0] - v2.val[0]) +
                            (v2.val[0] - v1.val[0])*(v0.val[1] - v2.val[1]));

    if(denom == 0) return;  // Degenerate triangle

    /* ------------------------------------------------------------
       3. Loop over bounding box pixels
    ------------------------------------------------------------ */
    for(int y = ymin; y <= ymax; y++) {
        for(int x = xmin; x <= xmax; x++) {

            // Compute barycentric coordinates
            double alpha = ((v1.val[1] - v2.val[1])*(x - v2.val[0]) +
                            (v2.val[0] - v1.val[0])*(y - v2.val[1])) / denom;

            double beta  = ((v2.val[1] - v0.val[1])*(x - v2.val[0]) +
                            (v0.val[0] - v2.val[0])*(y - v2.val[1])) / denom;

            double gamma = 1.0 - alpha - beta;

            // Check if point is inside triangle
            if(alpha >= 0 && beta >= 0 && gamma >= 0) {

                // Interpolate color using barycentric weights
                Color result;

                result.c[0] = alpha * c0.c[0] + beta * c1.c[0] + gamma * c0.c[0];
                result.c[1] = alpha * c0.c[1] + beta * c1.c[1] + gamma * c0.c[1];
                result.c[2] = alpha * c0.c[2] + beta * c1.c[2] + gamma * c0.c[2];

                image_setColor(src, y, x, result);
            }
        }
    }
}

