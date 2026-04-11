/*
 * Assignment7: Bezier Curves and Surfaces
 * Name: Aria
 *
 * Core graphics API: framebuffer, color, homogeneous points and vectors, lines with clipping,
 * polygons, 4x4 transforms, orthographic view, Bezier curves/surfaces, scene modules, draw state,
 * and 3D primitives. This header declares all public types and functions implemented in the .c files.
 */

#ifndef GRAPHICS_H
#define GRAPHICS_H

#include <stdio.h>

/*
 * FPixel -- One framebuffer sample: three-channel RGB in float, optional alpha and z for future
 * compositing and depth buffering (not fully wired in all drawing paths).
 */
typedef struct {
    float rgb[3];
    float a;
    float z;
} FPixel;

/*
 * Image -- Raster buffer: height = rows, width = cols; data is row-major (row r, col c) index r*cols+c.
 */
typedef struct {
    int rows, cols;
    FPixel *data;
} Image;

/* Color -- Minimal RGB triple used by line_draw and image_setColor (components typically in [0,1]). */
typedef struct {
    float c[3];
} Color;

/* Point -- Homogeneous 3D point or vector stored as val[0..3] = (x,y,z,w). */
typedef struct {
    double val[4];
} Point;

typedef Point Vector;

typedef struct {
    int zBuffer;
    Point a, b;
} Line;

typedef struct {
    double r;
    Point c;
} Circle;

typedef struct {
    double ra, rb;
    double a;
    Point c;
} Ellipse;

typedef struct {
    int zBuffer;
    int numVertex;
    Point *vertex;
} Polyline;

typedef struct {
    int oneSided;
    int nVertex;
    Point *vertex;
    Color *color;
    Vector *normal;
    int zBuffer;
} Polygon;

typedef struct {
    double m[4][4];
} Matrix;

typedef struct {
    Point vrp;
    Vector vpn;
    Vector vup;
    double d;
    double du;
    double dv;
    double f;
    double b;
    int screenx;
    int screeny;
} View3D;

typedef struct {
    Point vrp;
    float dx;
    Vector x;
    int sx, sy;
} View2D;

typedef enum {
    ShadeFrame,
    ShadeConstant,
    ShadeDepth,
    ShadeFlat,
    ShadeGouraud,
    ShadePhong
} ShadeMethod;

typedef struct {
    Color color;
    Color flatColor;
    Color body;
    Color surface;
    float surfaceCoeff;
    ShadeMethod shade;
    int zBufferFlag;
    Point viewer;
    float bodyWidth;
} DrawState;

typedef struct {
    int nLights;
} Lighting;

typedef struct {
    Point p[4];
    int zBuffer;
} BezierCurve;

typedef struct {
    Point p[4][4];
    int zBuffer;
} BezierSurface;

typedef struct Module Module;

typedef enum {
    ObjNone,
    ObjLine,
    ObjPoint,
    ObjPolyline,
    ObjPolygon,
    ObjIdentity,
    ObjMatrix,
    ObjColor,
    ObjBodyColor,
    ObjSurfaceColor,
    ObjSurfaceCoeff,
    ObjLight,
    ObjModule,
    ObjBodyWidth
} ObjectType;

/* ---------------------------------------------------------------------------
 * Image allocation and I/O (float framebuffer, row-major, PPM P6 export)
 * --------------------------------------------------------------------------- */

/* Allocate Image struct and pixel buffer of size rows x cols; returns NULL on failure. */
Image *image_create(int rows, int cols);
/* Free Image struct and its pixel buffer. */
void image_free(Image *src);
/* Reset dimensions and data pointer without freeing (caller must not use freed data). */
void image_init(Image *src);
/* (Re)allocate rows x cols pixels, zero-filled; returns 0 on success, -1 on failure. */
int image_alloc(Image *src, int rows, int cols);
/* Free pixel buffer only; rows/cols cleared to zero. */
void image_dealloc(Image *src);
/* Write binary PPM P6 to filename; returns 0 on success, -1 if file cannot be written. */
int image_write(Image *src, char *filename);
/* Set all pixels to black RGB while keeping dimensions. */
void image_reset(Image *src);
/* Fill entire image with uniform (r,g,b) in [0,1]. */
void image_fillrgb(Image *src, float r, float g, float b);
/* Read FPixel at row r, column c; returns zeros if out of bounds. */
FPixel image_getf(Image *src, int r, int c);
/* Write full FPixel at (r,c); no-op if out of bounds. */
void image_setf(Image *src, int r, int c, FPixel val);
/* Set RGB channels from Color at (r,c); alpha/z in FPixel unchanged by this call. */
void image_setColor(Image *src, int r, int c, Color val);
/* Read RGB into a Color struct at (r,c); returns black if out of bounds. */
Color image_getColor(Image *src, int r, int c);

/* ---------------------------------------------------------------------------
 * Color (three floats [0,1], no alpha in Color struct)
 * --------------------------------------------------------------------------- */

/* Set destination Color to (r,g,b). */
void color_set(Color *to, float r, float g, float b);
/* Copy all three components from source to destination. */
void color_copy(Color *to, Color *from);

/* ---------------------------------------------------------------------------
 * Point (homogeneous x,y,z,w; typically w=1 for affine points)
 * --------------------------------------------------------------------------- */

/* Set point to (x,y) with z=0, w=1. */
void point_set2D(Point *p, double x, double y);
/* Set point to (x,y,z) with w=1. */
void point_set3D(Point *p, double x, double y, double z);
/* Set all four homogeneous components including arbitrary w. */
void point_set(Point *p, double x, double y, double z, double h);
/* Copy four components from from to to. */
void point_copy(Point *to, const Point *from);
/* Divide x and y by w only; leave z unchanged; set w=1 (for depth / 1/z after projection). */
void point_normalize(Point *p);
/* Plot one pixel at projected (val[0],val[1]) with depth val[2]; zBuffer non-zero enables depth test. */
void point_draw(Point *p, Image *src, Color c, int zBuffer);

/* ---------------------------------------------------------------------------
 * Vector (same storage as Point; use w=0 for directions)
 * --------------------------------------------------------------------------- */

/* Set direction (x,y,z) with w=0 (no translation). */
void vector_set(Vector *v, double x, double y, double z);
void vector_copy(Vector *dest, Vector *src);
/* Dot product using x,y,z only. */
double vector_dot(Vector *a, Vector *b);
/* Cross product a x b into c; c.w = 0. */
void vector_cross(Vector *a, Vector *b, Vector *c);
/* Euclidean length of (x,y,z). */
double vector_length(Vector *v);
/* In-place scale to unit length; returns early if length is near zero. */
void vector_normalize(Vector *v);

/* ---------------------------------------------------------------------------
 * Line (two endpoints; optional zBuffer flag reserved)
 * --------------------------------------------------------------------------- */

/* Initialize Line with endpoints ta, tb (copied by value). */
void line_set(Line *l, Point ta, Point tb);
/* Enable (non-zero) per-line depth test in line_draw when endpoints carry val[2] depth. */
void line_zBuffer(Line *l, int flag);
/* Rasterize line in image space: val[0],val[1] are pixel coordinates; clips with Liang-Barsky. */
void line_draw(Line *l, Image *src, Color c);

/* ---------------------------------------------------------------------------
 * Polygon (vertex array; outline in polygon_draw; filled shading via polygon_drawShade in module_draw)
 * --------------------------------------------------------------------------- */

/* Allocate empty polygon (calloc). */
Polygon *polygon_create(void);
/* Build polygon from copied vertices; numV must be positive and vlist non-NULL for full copy. */
Polygon *polygon_createp(int numV, Point *vlist);
/* Free vertex array and polygon. */
void polygon_free(Polygon *p);
/* Draw polygon boundary by iterating edges in 2D screen space (expects projected coords). */
void polygon_draw(Polygon *p, Image *src, Color c);
/* Enable (non-zero) or disable per-polygon z-buffer tests during fill. */
void polygon_zBuffer(Polygon *p, int flag);
/* Filled scanline rasterization with constant color (uses polygon_drawShade internally). */
void polygon_drawFill(Polygon *p, Image *src, Color c);
/* Filled scanline rasterization: ShadeConstant uses ds->color; ShadeDepth uses linearized z. */
void polygon_drawShade(Polygon *p, Image *src, DrawState *ds);

/* ---------------------------------------------------------------------------
 * Polyline (vertex chain; optional z-buffer when drawing segments)
 * --------------------------------------------------------------------------- */

Polyline *polyline_create(void);
void polyline_free(Polyline *pl);
void polyline_clear(Polyline *pl);
void polyline_set(Polyline *pl, int numV, Point *vlist);
void polyline_zBuffer(Polyline *pl, int flag);
void polyline_draw(Polyline *pl, Image *src, Color c);

/* ---------------------------------------------------------------------------
 * Matrix (4x4 row-major; column vectors multiply on the right: q = M * p)
 * --------------------------------------------------------------------------- */

void matrix_print(Matrix *m, FILE *fp);
void matrix_clear(Matrix *m);
void matrix_identity(Matrix *m);
double matrix_get(Matrix *m, int r, int c);
void matrix_set(Matrix *m, int r, int c, double v);
void matrix_copy(Matrix *dest, const Matrix *src);
void matrix_transpose(Matrix *m);
void matrix_multiply(const Matrix *left, const Matrix *right, Matrix *m);
void matrix_xformPoint(const Matrix *m, const Point *p, Point *q);

/* Left-multiply m by 2D translation in the xy plane (homogeneous). */
void matrix_translate2D(Matrix *m, double tx, double ty);
void matrix_scale2D(Matrix *m, double sx, double sy);
void matrix_rotateZ(Matrix *m, double cth, double sth);
void matrix_shear2D(Matrix *m, double shx, double shy);

void matrix_translate(Matrix *m, double tx, double ty, double tz);
void matrix_scale(Matrix *m, double sx, double sy, double sz);
void matrix_rotateX(Matrix *m, double cth, double sth);
void matrix_rotateY(Matrix *m, double cth, double sth);
void matrix_shearZ(Matrix *m, double shx, double shy);
void matrix_perspective(Matrix *m, double d);

void matrix_setView2D(Matrix *vtm, View2D *view);
void matrix_setView3D(Matrix *vtm, View3D *view);
/* Orthographic view: maps [left,right]x[bottom,top]x[near,far] to pixels cols x rows (y flipped). */
void matrix_setViewOrtho3D(Matrix *vtm, int cols, int rows, double left, double right,
                           double bottom, double top, double nearp, double farp);

/* ---------------------------------------------------------------------------
 * Bezier curves and surfaces (cubic / bicubic tensor product)
 * --------------------------------------------------------------------------- */

void bezierCurve_init(BezierCurve *b);
void bezierSurface_init(BezierSurface *b);
void bezierCurve_set(BezierCurve *b, Point *vlist);
void bezierSurface_set(BezierSurface *b, Point *vlist);
void bezierCurve_zBuffer(BezierCurve *p, int flag);
void bezierSurface_zBuffer(BezierSurface *p, int flag);
void bezierCurve_draw(BezierCurve *b, Image *src, Color c);
void bezierCurve_drawTrace(BezierCurve *b, Image *src, Color c, float lineWidth, double threshold,
                           int verbose);

void module_bezierCurve(Module *m, BezierCurve *b, int divisions);
void module_bezierSurface(Module *m, BezierSurface *b, int divisions, int solid);

/* ---------------------------------------------------------------------------
 * Module scene graph (linked list of primitives and matrices; module_draw traverses)
 * --------------------------------------------------------------------------- */

Module *module_create(void);
void module_clear(Module *md);
void module_delete(Module *md);
void module_module(Module *md, Module *sub);
void module_point(Module *md, Point *p);
void module_line(Module *md, Line *p);
void module_polyline(Module *md, Polyline *pl);
void module_polygon(Module *md, Polygon *p);
void module_identity(Module *md);
void module_translate2D(Module *md, double tx, double ty);
void module_scale2D(Module *md, double sx, double sy);
void module_rotateZ(Module *md, double cth, double sth);
void module_shear2D(Module *md, double shx, double shy);
void module_translate(Module *md, double tx, double ty, double tz);
void module_scale(Module *md, double sx, double sy, double sz);
void module_rotateX(Module *md, double cth, double sth);
void module_rotateY(Module *md, double cth, double sth);
void module_rotateXYZ(Module *md, Vector *u, Vector *v, Vector *w);
void module_cube(Module *md, int solid);
void module_color(Module *md, Color *c);
void module_bodyColor(Module *md, Color *c);
void module_surfaceColor(Module *md, Color *c);
void module_surfaceCoeff(Module *md, float coeff);
void module_bodyWidth(Module *md, float w);

void module_cylinder(Module *md, int subdivisions);
void module_pyramid(Module *md);
void module_sphere(Module *md, int slices, int stacks);
void module_teapot(Module *md, int surfaceDivisions);

void module_draw(Module *md, Matrix *VTM, Matrix *GTM, DrawState *ds, Lighting *lighting,
                 Image *src);

/* ---------------------------------------------------------------------------
 * DrawState (colors and line width for module_draw; lighting placeholder)
 * --------------------------------------------------------------------------- */

DrawState *drawstate_create(void);
void drawstate_free(DrawState *s);
void drawstate_setColor(DrawState *s, Color c);
void drawstate_setBody(DrawState *s, Color c);
void drawstate_setSurface(DrawState *s, Color c);
void drawstate_setSurfaceCoeff(DrawState *s, float f);
/* Enable (non-zero) global z-buffer tests for module_draw rasterization paths. */
void drawstate_setZBuffer(DrawState *s, int flag);
void drawstate_copy(DrawState *to, DrawState *from);

#endif
