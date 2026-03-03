#include <stdio.h>
#include <stdlib.h>

#include "polyline.h"
#include "line.h"
#include "point.h"
#include "image.h"

/*
Create an allocated Polyline pointer initialized so that numVertex is 0 and vertex is NULL.
Input: none
Return: pointer to the created Polyline
*/
Polyline *polyline_create() {
    Polyline *p = (Polyline *)malloc(sizeof(Polyline));
    if (!p) return NULL;

    p->zBuffer = 1;
    p->numVertex = 0;
    p->vertex = NULL;

    return p;
}

/*
Create an allocated Polyline pointer with the vertex list initialized to the points in vlist.
Input: numV - number of vertices
       vlist - pointer to list of points
Return: pointer to the created Polyline
*/
Polyline *polyline_createp(int numV, Point *vlist) {
    Polyline *p = polyline_create();
    if (!p) return NULL;

    polyline_set(p, numV, vlist);
    return p;
}

/*
Free the internal data and the Polyline pointer.
Input: p - pointer to the Polyline to free
Return: none
*/
void polyline_free(Polyline *p) {
    if (!p) return;

    if (p->vertex) {
        free(p->vertex);
    }
    free(p);
}

/*
Initialize the pre-existing Polyline to an empty Polyline.
Input: p - pointer to the Polyline to initialize
Return: none
*/
void polyline_init(Polyline *p) {
    if (!p) return;

    p->zBuffer = 1;
    p->numVertex = 0;
    p->vertex = NULL;
}

/*
Initialize the vertex list to the points in vlist. De-allocates/allocates the vertex list for p, as necessary.
Input: p - pointer to the Polyline to set
       numV - number of vertices
       vlist - pointer to list of points
Return: none
*/
void polyline_set(Polyline *p, int numV, Point *vlist) {
    if (!p) return;

    // clear old data
    if (p->vertex) {
        free(p->vertex);
    }

    p->numVertex = numV;

    // allocate and copy new data
    if (numV > 0) {
        p->vertex = (Point *)malloc(sizeof(Point) * numV);
        for (int i = 0; i < numV; i++) {
            point_copy(&p->vertex[i], &vlist[i]);
        }
    } else {
        p->vertex = NULL;
    }
}

/*
Free the internal data for a Polyline, if necessary, and sets numVertex to 0 and vertex to NULL.
Input: p - pointer to the Polyline to clear
Return: none
*/
void polyline_clear(Polyline *p) {
    if (!p) return;

    if (p->vertex) {
        free(p->vertex);
        p->vertex = NULL;
    }
    p->numVertex = 0;
}

/*Set the z-buffer flag to the given value.
Input: p - pointer to the Polyline to update
       flag - value to set for the z-buffer flag
Return: none
*/
void polyline_zBuffer(Polyline *p, int flag) {
    if (!p) return;
    p->zBuffer = flag;
}

/*
De-allocates/allocates space as necessary in the destination Polyline data structure and copies the vertex data from the source polyline (from) to the destination (to).
Input: to - pointer to the destination Polyline
       from - pointer to the source Polyline
Return: none
*/
void polyline_copy(Polyline *to, Polyline *from) {
    if (!to || !from) return;

    polyline_set(to, from->numVertex, from->vertex);
    to->zBuffer = from->zBuffer;
}

/*
Print Polyline data to the stream designated by the FILE pointer.
Input: p - pointer to the Polyline to print
       fp - pointer to the FILE stream to print to
Return: none
*/
void polyline_print(Polyline *p, FILE *fp) {
    if (!p || !fp) return;

    fprintf(fp, "Polyline: %d vertices\n", p->numVertex);
    for (int i = 0; i < p->numVertex; i++) {
        fprintf(fp, "  ");
        point_print(&p->vertex[i], fp);
    }
}

/*
Normalize the x and y values of each vertex by the homogeneous coordinate.
Input: p - pointer to the Polyline to normalize
Return: none
*/
void polyline_normalize(Polyline *p) {
    if (!p) return;

    for (int i = 0; i < p->numVertex; i++) {
        point_normalize(&p->vertex[i]);
    }
}

/*
Draw the polyline using color c and the z-buffer, if appropriate.
Input: p - pointer to the Polyline to draw
       src - pointer to the Image to draw on
       c - Color to use for drawing
Return: none
*/
void polyline_draw(Polyline *p, Image *src, Color c) {
    if (!p || !src) return; // check for null pointers
    if (p->numVertex < 2) return; // need at least 2 vertices to draw a line

    Line l;
    line_zBuffer(&l, p->zBuffer); // set line z-buffer flag to match polyline

    // draw lines between consecutive vertices
    for (int i = 0; i < p->numVertex - 1; i++) {
        line_set(&l, p->vertex[i], p->vertex[i + 1]);
        line_draw(&l, src, c);
    }
}
