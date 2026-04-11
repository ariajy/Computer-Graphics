/*
 * Assignment 6: Hirechical Modeling
 * Name: Aria
 */

#ifndef GRAPHICS_H
#define GRAPHICS_H

/*
 * graphics.h — public API for 2D/3D raster graphics, matrices, hierarchical modules, and image I/O.
 * Implementation split across matrix.c, image.c, drawstate.c, module.c.
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

typedef struct {
    double m[4][4];
} Matrix;

typedef struct {
    double val[4];
} Point;

typedef Point Vector;

typedef struct {
    Point a, b;
} Line;

typedef struct {
    int nVertex;
    Point *vertex;
} Polygon;

typedef union {
    struct {
        float r, g, b;
    };
    float rgb[3];
} Color;

typedef enum {
    ShadeFrame = 0
} ShadeMethod;

typedef struct {
    Color color;
    Color bodyColor;
    Color edgeColor;
    float bodyWidth;
    float pointSize;
    ShadeMethod shade;
} DrawState;

typedef struct {
    int nLights;
} Lighting;

typedef struct {
    Point vrp;
    Vector x;
    double dx;
    int screenx, screeny;
} View2D;

typedef struct {
    Point vrp;
    Vector vpn;
    Vector vup;
    double d, du, dv, f, b;
    int screenx, screeny;
} View3D;

extern int module_draw_debug;
/* 1: print "element: ..." lines inside module_draw (reference output often omits these) */
extern int module_draw_debug_elements;
/* 1: print VTM/GTM matrices at start of module_draw (set 0 if test prints its own pipeline) */
extern int module_draw_print_mvp;

typedef struct Image Image;

struct Image {
    int rows, cols;
    Color *data;
};

/* --- Image (row-major RGB framebuffer, P6 PPM write) --- */
Image *image_create(int rows, int cols); /* malloc Image + buffer */
void image_alloc(Image *src, int rows, int cols);
void image_free(Image *src);
void image_clear(Image *src, Color *c);
void image_write(Image *src, const char *filename);
int image_read(Image *src, const char *filename); /* unimplemented stub */

void image_plot(Image *src, int x, int y, Color *c);
void image_plot_sized(Image *src, int x, int y, Color *c, float size);
void image_line(Image *src, int x0, int y0, int x1, int y1, Color *c, float width);
/* Random single-pixel stars (deterministic seed); draw before wireframe scene */
void image_starfield(Image *img, Color *c, int count, unsigned seed);

void color_set(Color *c, float r, float g, float b);

/* --- Matrix (4x4, row-major m[i][j]; multiply out = a*b) --- */
void matrix_identity(Matrix *m);
void matrix_clear(Matrix *m);
void matrix_copy(const Matrix *src, Matrix *dst);
void matrix_multiply(const Matrix *a, const Matrix *b, Matrix *out);
void matrix_translate(Matrix *m, double tx, double ty, double tz);
void matrix_scale(Matrix *m, double sx, double sy, double sz);
void matrix_shear2D(Matrix *m, double shx, double shy);
void matrix_rotateZ(Matrix *m, double radians);
void matrix_rotateX(Matrix *m, double radians);
void matrix_rotateY(Matrix *m, double radians);
void matrix_rotate2D(Matrix *m, double radians); /* same as rotateZ */
void matrix_perspective(Matrix *m, double fovy_deg, double aspect, double znear,
                        double zfar);

void matrix_setView2D_bounds(Matrix *vtm, int cols, int rows,
                             double minx, double maxx, double miny, double maxy);
void matrix_setView2D_view(Matrix *vtm, View2D *view);
/* View: x in [-1,1], y in [-h,h] with h chosen so aspect matches cols:rows (matches reference VTM) */
void matrix_setView2D_aspect(Matrix *vtm, int cols, int rows);
void matrix_setView3D(Matrix *vtm, View3D *view); /* prints pipeline stages */
void matrix_setViewOrtho3D(Matrix *vtm, int cols, int rows,
                           double left, double right, double bottom, double top,
                           double nearp, double farp);
void matrix_setViewPerspective3D(Matrix *vtm, int cols, int rows,
                                 double fovy_deg, double aspect, double znear,
                                 double zfar);

void matrix_multPoint(const Matrix *m, const Point *p, Point *out);
void matrix_print(const Matrix *m);
void matrix_print_pipes(const Matrix *m);

/* --- Point / line / polygon helpers --- */
void point_set(Point *p, double x, double y, double z, double w);
void point_set2D(Point *p, double x, double y);
void point_set3D(Point *p, double x, double y, double z);
void point_copy(Point *to, const Point *from);
double point_dot(const Point *a, const Point *b);
void point_cross(const Point *a, const Point *b, Point *out);
void vector_set(Vector *v, double x, double y, double z);
void line_set(Line *l, Point a, Point b);
void line_set2D(Line *l, double x0, double y0, double x1, double y1);
void line_copy(Line *to, const Line *from);
void polygon_init(Polygon *p);
void polygon_set(Polygon *p, int nVertex, Point *vertex);
void polygon_clear(Polygon *p);
void view2D_set(View2D *view, Point *vrp, double dx, Vector *xaxis, int screenx,
                int screeny);

/* --- Draw state & lighting placeholder --- */
void drawstate_init(DrawState *ds);
void drawstate_copy(DrawState *dst, const DrawState *src);
DrawState *drawstate_create(void);
void drawstate_setColor(DrawState *ds, Color c);

void lighting_init(Lighting *L, int nLights);

typedef struct Module Module;

/* --- Module scene graph (insert* = low-level; module_* = course wrappers / helpers) --- */
Module *module_create(void);
void module_delete(Module *md);
void module_clear(Module *md);

void module_insertPoint(Module *md, Point *p);
void module_insertLine(Module *md, Point *a, Point *b);
void module_insertPolyline(Module *md, int n, Point *vlist);
void module_insertPolygon(Module *md, int n, Point *vlist);

void module_insertIdentity(Module *md);
void module_insertPushMatrix(Module *md);
void module_insertPopMatrix(Module *md);
void module_insertTranslate2D(Module *md, double tx, double ty);
void module_insertScale2D(Module *md, double sx, double sy);
void module_insertRotate2D(Module *md, double radians);
void module_insertShear2D(Module *md, double shx, double shy);
void module_insertRotateZ(Module *md, double radians);
void module_insertMatrix(Module *md, Matrix *m);

void module_insertTranslate3D(Module *md, double tx, double ty, double tz);
void module_insertScale3D(Module *md, double sx, double sy, double sz);
void module_insertRotateX(Module *md, double radians);
void module_insertRotateY(Module *md, double radians);

void module_color_4(Module *md, float r, float g, float b);
void module_color_2(Module *md, Color *c);
void module_bodyColor(Module *md, float r, float g, float b);
void module_edgeColor(Module *md, float r, float g, float b);
void module_bodyWidth(Module *md, float w);
void module_pointSize(Module *md, float s);

void module_insertModule(Module *md, Module *sub);
void module_circle(Module *md, double radius, int sides);
void module_ellipse(Module *md, double rx, double ry, int sides);
void module_point(Module *md, Point *p);
void module_line(Module *md, Line *l);
void module_polygon(Module *md, Polygon *p);
void module_identity(Module *md);
void module_pushMatrix(Module *md);
void module_popMatrix(Module *md);
void module_translate2D(Module *md, double tx, double ty);
void module_scale2D(Module *md, double sx, double sy);
void module_translate(Module *md, double tx, double ty, double tz);
void module_scale(Module *md, double sx, double sy, double sz);
void module_module(Module *md, Module *sub);
void module_rotateX_2(Module *md, double radians);
void module_rotateX_3(Module *md, double cth, double sth);
void module_rotateY_2(Module *md, double radians);
void module_rotateY_3(Module *md, double cth, double sth);
void module_rotateZ_2(Module *md, double radians);
void module_rotateZ_3(Module *md, double cth, double sth);

void module_cube(Module *md);

void module_draw(Module *md, Matrix *vtm, Matrix *gtm, DrawState *ds,
                 Lighting *light, Image *src);

#define GFX_NARGS_IMPL(_1, _2, _3, _4, _5, _6, _7, N, ...) N
#define GFX_NARGS(...) GFX_NARGS_IMPL(__VA_ARGS__, 7, 6, 5, 4, 3, 2, 1, 0)
#define GFX_CAT_IMPL(a, b) a##b
#define GFX_CAT(a, b) GFX_CAT_IMPL(a, b)

#define matrix_setView2D(...) GFX_CAT(matrix_setView2D_, GFX_NARGS(__VA_ARGS__))(__VA_ARGS__)
#define matrix_setView2D_2 matrix_setView2D_view
#define matrix_setView2D_7 matrix_setView2D_bounds

#define module_color(...) GFX_CAT(module_color_, GFX_NARGS(__VA_ARGS__))(__VA_ARGS__)

#define module_rotateX(...) GFX_CAT(module_rotateX_, GFX_NARGS(__VA_ARGS__))(__VA_ARGS__)
#define module_rotateY(...) GFX_CAT(module_rotateY_, GFX_NARGS(__VA_ARGS__))(__VA_ARGS__)
#define module_rotateZ(...) GFX_CAT(module_rotateZ_, GFX_NARGS(__VA_ARGS__))(__VA_ARGS__)

#if defined(_WIN32)
/* Minimal drand48/srand48 for Windows (POSIX compatibility). */
void srand48(long seedval);
double drand48(void);
#endif

#endif
