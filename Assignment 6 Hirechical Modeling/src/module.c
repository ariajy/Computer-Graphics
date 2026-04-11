/*
 * Assignment 6: Hirechical Modeling
 * Name: Aria
 */

#include "graphics.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * module.c — hierarchical scene graph as a singly linked list of elements (primitives, transforms,
 * draw state, child module pointers). During draw, points follow P_screen = VTM * GTM * LTM * P;
 * nested modules receive GTM_child = GTM * LTM and a copy of DrawState. Primitives copy vertices
 * into the module; child modules are referenced, not duplicated.
 */

/* Runtime debug toggles (see graphics.h extern declarations). */
int module_draw_debug = 1;
int module_draw_debug_elements = 0;
int module_draw_print_mvp = 0;

/* Element kinds stored in the scene list (discriminant for Element.u). */
typedef enum {
    ELEM_POINT,
    ELEM_LINE,
    ELEM_POLYLINE,
    ELEM_POLYGON,
    ELEM_IDENTITY,
    ELEM_PUSHMATRIX,
    ELEM_POPMATRIX,
    ELEM_MATRIX,
    ELEM_COLOR,
    ELEM_BODYCOLOR,
    ELEM_EDGECOLOR,
    ELEM_BODYWIDTH,
    ELEM_POINTSIZE,
    ELEM_MODULE,
} ElemKind;

typedef struct Element {
    ElemKind kind;
    union {
        Point point;
        struct {
            Point a, b;
        } line;
        struct {
            int n;
            Point *pts;
        } polyline;
        struct {
            int n;
            Point *pts;
        } polygon;
        Matrix matrix;
        struct {
            float r, g, b;
        } color;
        float fparm;
        Module *child;
    } u;
    struct Element *next;
} Element;

struct Module {
    Element *head;
    Element *tail;
};

typedef struct {
    Matrix *data;
    int size;
    int capacity;
} MatrixStack;

/* Allocates a zeroed Element and sets its discriminant kind. */
static Element *elem_new(ElemKind k) {
    Element *e = (Element *)calloc(1, sizeof(Element));
    e->kind = k;
    return e;
}

/* Frees a whole element list; frees polyline/polygon vertex arrays when present. */
static void elem_free_list(Element *e) {
    while (e) {
        Element *n = e->next;
        if (e->kind == ELEM_POLYLINE)
            free(e->u.polyline.pts);
        else if (e->kind == ELEM_POLYGON)
            free(e->u.polygon.pts);
        free(e);
        e = n;
    }
}

/* Returns a new empty module (no elements). */
Module *module_create(void) {
    Module *m = (Module *)calloc(1, sizeof(Module));
    return m;
}

/* Removes and frees all elements from md; does not free child Module subtrees. */
void module_clear(Module *md) {
    if (!md)
        return;
    elem_free_list(md->head);
    md->head = md->tail = NULL;
}

/* Clears md and frees the Module struct itself. */
void module_delete(Module *md) {
    if (!md)
        return;
    module_clear(md);
    free(md);
}

/* Appends e to md's list (updates head/tail). */
static void append(Module *md, Element *e) {
    if (!md->head)
        md->head = e;
    else
        md->tail->next = e;
    md->tail = e;
}

/* Matrix stack used during draw for push/pop: start empty. */
static void stack_init(MatrixStack *s) {
    s->data = NULL;
    s->size = 0;
    s->capacity = 0;
}

/* Releases stack storage. */
static void stack_free(MatrixStack *s) {
    free(s->data);
    s->data = NULL;
    s->size = 0;
    s->capacity = 0;
}

/* Pushes a copy of m onto the stack; grows capacity by doubling when full. */
static void stack_push(MatrixStack *s, const Matrix *m) {
    if (s->size >= s->capacity) {
        int new_capacity = s->capacity ? s->capacity * 2 : 8;
        Matrix *new_data = (Matrix *)realloc(s->data, sizeof(Matrix) * (size_t)new_capacity);
        if (!new_data) {
            return;
        }
        s->data = new_data;
        s->capacity = new_capacity;
    }
    matrix_copy(m, &s->data[s->size]);
    s->size++;
}

/* Pops top matrix into out; returns 0 if stack was empty. */
static int stack_pop(MatrixStack *s, Matrix *out) {
    if (s->size <= 0) {
        return 0;
    }
    s->size--;
    matrix_copy(&s->data[s->size], out);
    return 1;
}

/* Records a single point; copies coordinates into the module. */
void module_insertPoint(Module *md, Point *p) {
    Element *e = elem_new(ELEM_POINT);
    point_copy(&e->u.point, p);
    append(md, e);
}

/* Line segment from a to b; endpoints copied. */
void module_insertLine(Module *md, Point *a, Point *b) {
    Element *e = elem_new(ELEM_LINE);
    point_copy(&e->u.line.a, a);
    point_copy(&e->u.line.b, b);
    append(md, e);
}

/* Open polyline through n vertices; allocates and copies vlist. */
void module_insertPolyline(Module *md, int n, Point *vlist) {
    Element *e = elem_new(ELEM_POLYLINE);
    e->u.polyline.n = n;
    e->u.polyline.pts = (Point *)malloc(sizeof(Point) * (size_t)n);
    for (int i = 0; i < n; i++)
        point_copy(&e->u.polyline.pts[i], &vlist[i]);
    append(md, e);
}

/* Closed polygon with n vertices; allocates and copies vlist. */
void module_insertPolygon(Module *md, int n, Point *vlist) {
    Element *e = elem_new(ELEM_POLYGON);
    e->u.polygon.n = n;
    e->u.polygon.pts = (Point *)malloc(sizeof(Point) * (size_t)n);
    for (int i = 0; i < n; i++)
        point_copy(&e->u.polygon.pts[i], &vlist[i]);
    append(md, e);
}

/* Resets LTM to identity at this point in the list when drawn. */
void module_insertIdentity(Module *md) {
    append(md, elem_new(ELEM_IDENTITY));
}

/* Saves current LTM on an internal stack (paired with pop). */
void module_insertPushMatrix(Module *md) {
    append(md, elem_new(ELEM_PUSHMATRIX));
}

/* Restores LTM from stack; identity if pop unmatched. */
void module_insertPopMatrix(Module *md) {
    append(md, elem_new(ELEM_POPMATRIX));
}

/* Appends a matrix element (copy of m). */
static void append_matrix(Module *md, const Matrix *m) {
    Element *e = elem_new(ELEM_MATRIX);
    matrix_copy(m, &e->u.matrix);
    append(md, e);
}

/* 2D translation (z=0) as a matrix element. */
void module_insertTranslate2D(Module *md, double tx, double ty) {
    Matrix m;
    matrix_translate(&m, tx, ty, 0.0);
    append_matrix(md, &m);
}

/* 2D scale (sz=1). */
void module_insertScale2D(Module *md, double sx, double sy) {
    Matrix m;
    matrix_scale(&m, sx, sy, 1.0);
    append_matrix(md, &m);
}

/* Rotation about Z (2D rotation in XY). */
void module_insertRotateZ(Module *md, double radians) {
    Matrix m;
    matrix_rotateZ(&m, radians);
    append_matrix(md, &m);
}

/* Alias for module_insertRotateZ. */
void module_insertRotate2D(Module *md, double radians) {
    module_insertRotateZ(md, radians);
}

/* 2D shear matrix element. */
void module_insertShear2D(Module *md, double shx, double shy) {
    Matrix m;
    matrix_shear2D(&m, shx, shy);
    append_matrix(md, &m);
}

/* Arbitrary 4x4 matrix element (copied). */
void module_insertMatrix(Module *md, Matrix *m) {
    append_matrix(md, m);
}

/* 3D translation matrix element. */
void module_insertTranslate3D(Module *md, double tx, double ty, double tz) {
    Matrix m;
    matrix_translate(&m, tx, ty, tz);
    append_matrix(md, &m);
}

/* 3D scale matrix element. */
void module_insertScale3D(Module *md, double sx, double sy, double sz) {
    Matrix m;
    matrix_scale(&m, sx, sy, sz);
    append_matrix(md, &m);
}

/* Rotation about X axis. */
void module_insertRotateX(Module *md, double radians) {
    Matrix m;
    matrix_rotateX(&m, radians);
    append_matrix(md, &m);
}

/* Rotation about Y axis. */
void module_insertRotateY(Module *md, double radians) {
    Matrix m;
    matrix_rotateY(&m, radians);
    append_matrix(md, &m);
}

/* Sets color, bodyColor, and edgeColor together when drawn. */
void module_color_4(Module *md, float r, float g, float b) {
    Element *e = elem_new(ELEM_COLOR);
    e->u.color.r = r;
    e->u.color.g = g;
    e->u.color.b = b;
    append(md, e);
}

/* Same as module_color_4 from a Color struct. */
void module_color_2(Module *md, Color *c) {
    module_color_4(md, c->r, c->g, c->b);
}

/* Body/fill color state element. */
void module_bodyColor(Module *md, float r, float g, float b) {
    Element *e = elem_new(ELEM_BODYCOLOR);
    e->u.color.r = r;
    e->u.color.g = g;
    e->u.color.b = b;
    append(md, e);
}

/* Edge color state element. */
void module_edgeColor(Module *md, float r, float g, float b) {
    Element *e = elem_new(ELEM_EDGECOLOR);
    e->u.color.r = r;
    e->u.color.g = g;
    e->u.color.b = b;
    append(md, e);
}

/* Line width for wireframe drawing. */
void module_bodyWidth(Module *md, float w) {
    Element *e = elem_new(ELEM_BODYWIDTH);
    e->u.fparm = w;
    append(md, e);
}

/* Pixel radius for plotted points. */
void module_pointSize(Module *md, float s) {
    Element *e = elem_new(ELEM_POINTSIZE);
    e->u.fparm = s;
    append(md, e);
}

/* Child module pointer (not copied — shared instance). */
void module_insertModule(Module *md, Module *sub) {
    Element *e = elem_new(ELEM_MODULE);
    e->u.child = sub;
    append(md, e);
}

/* Regular polygon approximation to a circle in local XY; inserted as polygon copy. */
void module_circle(Module *md, double radius, int sides) {
    if (sides < 3) {
        sides = 24;
    }
    Point *pts = (Point *)malloc(sizeof(Point) * (size_t)sides);
    if (!pts) {
        return;
    }
    for (int i = 0; i < sides; i++) {
        double ang = 2.0 * M_PI * (double)i / (double)sides;
        point_set3D(&pts[i], radius * cos(ang), radius * sin(ang), 0.0);
    }
    module_insertPolygon(md, sides, pts);
    free(pts);
}

/* Regular polygon approximation to an axis-aligned ellipse in local XY. */
void module_ellipse(Module *md, double rx, double ry, int sides) {
    if (sides < 3) {
        sides = 24;
    }
    Point *pts = (Point *)malloc(sizeof(Point) * (size_t)sides);
    if (!pts) {
        return;
    }
    for (int i = 0; i < sides; i++) {
        double ang = 2.0 * M_PI * (double)i / (double)sides;
        point_set3D(&pts[i], rx * cos(ang), ry * sin(ang), 0.0);
    }
    module_insertPolygon(md, sides, pts);
    free(pts);
}

/* Initializes a Line from two Points. */
void line_set(Line *l, Point a, Point b) {
    point_copy(&l->a, &a);
    point_copy(&l->b, &b);
}

/* Line from four scalar coordinates (2D endpoints). */
void line_set2D(Line *l, double x0, double y0, double x1, double y1) {
    point_set2D(&l->a, x0, y0);
    point_set2D(&l->b, x1, y1);
}

/* Copies both endpoints. */
void line_copy(Line *to, const Line *from) {
    point_copy(&to->a, &from->a);
    point_copy(&to->b, &from->b);
}

/* Empty polygon (no vertices, null pointer). */
void polygon_init(Polygon *p) {
    p->nVertex = 0;
    p->vertex = NULL;
}

/* Replaces polygon vertices with a deep copy of vertex[0..nVertex-1]. */
void polygon_set(Polygon *p, int nVertex, Point *vertex) {
    free(p->vertex);
    p->nVertex = nVertex;
    p->vertex = (Point *)malloc(sizeof(Point) * (size_t)nVertex);
    for (int i = 0; i < nVertex; i++) {
        point_copy(&p->vertex[i], &vertex[i]);
    }
}

/* Frees vertex buffer and resets count. */
void polygon_clear(Polygon *p) {
    free(p->vertex);
    p->vertex = NULL;
    p->nVertex = 0;
}

/* Wrapper for module_insertPoint (course API). */
void module_point(Module *md, Point *p) {
    module_insertPoint(md, p);
}

/* Wrapper for module_insertLine. */
void module_line(Module *md, Line *l) {
    module_insertLine(md, &l->a, &l->b);
}

/* Wrapper for module_insertPolygon. */
void module_polygon(Module *md, Polygon *p) {
    module_insertPolygon(md, p->nVertex, p->vertex);
}

/* Wrapper for module_insertIdentity. */
void module_identity(Module *md) {
    module_insertIdentity(md);
}

/* Wrapper for module_insertPushMatrix. */
void module_pushMatrix(Module *md) {
    module_insertPushMatrix(md);
}

/* Wrapper for module_insertPopMatrix. */
void module_popMatrix(Module *md) {
    module_insertPopMatrix(md);
}

/* Wrapper for module_insertTranslate2D. */
void module_translate2D(Module *md, double tx, double ty) {
    module_insertTranslate2D(md, tx, ty);
}

/* Wrapper for module_insertScale2D. */
void module_scale2D(Module *md, double sx, double sy) {
    module_insertScale2D(md, sx, sy);
}

/* Wrapper for module_insertTranslate3D. */
void module_translate(Module *md, double tx, double ty, double tz) {
    module_insertTranslate3D(md, tx, ty, tz);
}

/* Wrapper for module_insertScale3D. */
void module_scale(Module *md, double sx, double sy, double sz) {
    module_insertScale3D(md, sx, sy, sz);
}

/* Wrapper for module_insertModule. */
void module_module(Module *md, Module *sub) {
    module_insertModule(md, sub);
}

/* Rotate X; macro overload with two args (angle in radians). */
void module_rotateX_2(Module *md, double radians) {
    module_insertRotateX(md, radians);
}

/* Rotate X from cosine/sine (angle = atan2(sth, cth)). */
void module_rotateX_3(Module *md, double cth, double sth) {
    module_insertRotateX(md, atan2(sth, cth));
}

/* Rotate Y; radians overload. */
void module_rotateY_2(Module *md, double radians) {
    module_insertRotateY(md, radians);
}

/* Rotate Y from cosine/sine. */
void module_rotateY_3(Module *md, double cth, double sth) {
    module_insertRotateY(md, atan2(sth, cth));
}

/* Rotate Z; radians overload. */
void module_rotateZ_2(Module *md, double radians) {
    module_insertRotateZ(md, radians);
}

/* Rotate Z from cosine/sine. */
void module_rotateZ_3(Module *md, double cth, double sth) {
    module_insertRotateZ(md, atan2(sth, cth));
}

/* Unit cube centered at origin as 12 line segments (wireframe). */
void module_cube(Module *md) {
    double o[8][3] = {
        {0, 0, 0}, {1, 0, 0}, {1, 1, 0}, {0, 1, 0},
        {0, 0, 1}, {1, 0, 1}, {1, 1, 1}, {0, 1, 1},
    };
    int edges[12][2] = {
        {0, 1}, {1, 2}, {2, 3}, {3, 0},
        {4, 5}, {5, 6}, {6, 7}, {7, 4},
        {0, 4}, {1, 5}, {2, 6}, {3, 7},
    };
    for (int i = 0; i < 12; i++) {
        Point a, b;
        point_set(&a, o[edges[i][0]][0] - 0.5, o[edges[i][0]][1] - 0.5,
                  o[edges[i][0]][2] - 0.5, 1.0);
        point_set(&b, o[edges[i][1]][0] - 0.5, o[edges[i][1]][1] - 0.5,
                  o[edges[i][1]][2] - 0.5, 1.0);
        module_insertLine(md, &a, &b);
    }
}

/*
 * Full chain from model point to pixel column/row: multiply by GTM*LTM then VTM, divide by w,
 * round to int. Used for all drawable primitives.
 */
static void xform_to_screen(const Matrix *vtm, const Matrix *gtm, const Matrix *ltm,
                            const Point *org, int *sx, int *sy) {
    Matrix g_l, v_g_l;
    matrix_multiply(gtm, ltm, &g_l);
    matrix_multiply(vtm, &g_l, &v_g_l);
    Point tmp;
    matrix_multPoint(&v_g_l, org, &tmp);
    double w = tmp.val[3];
    if (fabs(w) < 1e-12)
        w = 1.0;
    *sx = (int)round(tmp.val[0] / w);
    *sy = (int)round(tmp.val[1] / w);
}

/* Prints 2*depth spaces for nested debug logs. */
static void dbg_indent(int depth) {
    for (int i = 0; i < depth; i++)
        printf("  ");
}

/* Optional printf when module_draw_debug is set. */
static void dbg_line_segment(int x0, int y0, int x1, int y1) {
    if (module_draw_debug)
        printf("drawing line (%.2f %.2f) to (%.2f %.2f)\n", (double)x0, (double)y0,
               (double)x1, (double)y1);
}

/* Human-readable element tag for debug printing. */
static const char *elem_kind_name(ElemKind k) {
    switch (k) {
    case ELEM_POINT:
        return "Point";
    case ELEM_LINE:
        return "Line";
    case ELEM_POLYLINE:
        return "Polyline";
    case ELEM_POLYGON:
        return "Polygon";
    case ELEM_IDENTITY:
        return "Identity";
    case ELEM_PUSHMATRIX:
        return "PushMatrix";
    case ELEM_POPMATRIX:
        return "PopMatrix";
    case ELEM_MATRIX:
        return "Matrix";
    case ELEM_COLOR:
        return "Color";
    case ELEM_BODYCOLOR:
        return "BodyColor";
    case ELEM_EDGECOLOR:
        return "EdgeColor";
    case ELEM_BODYWIDTH:
        return "BodyWidth";
    case ELEM_POINTSIZE:
        return "PointSize";
    case ELEM_MODULE:
        return "Module";
    default:
        return "?";
    }
}

/* Draws consecutive segments (open); does not close from last to first. */
static void draw_polyline_outline(Image *src, int n, Point *pts,
                                  const Matrix *vtm, const Matrix *gtm,
                                  const Matrix *ltm, Color *c, float width) {
    for (int i = 0; i < n - 1; i++) {
        int x0, y0, x1, y1;
        xform_to_screen(vtm, gtm, ltm, &pts[i], &x0, &y0);
        xform_to_screen(vtm, gtm, ltm, &pts[i + 1], &x1, &y1);
        image_line(src, x0, y0, x1, y1, c, width);
    }
}

/* Wireframe outline: edge between each vertex and the next, closing back to start. */
static void draw_polygon_outline(Image *src, int n, Point *pts,
                                 const Matrix *vtm, const Matrix *gtm,
                                 const Matrix *ltm, Color *c, float width) {
    for (int i = 0; i < n; i++) {
        int j = (i + 1) % n;
        int x0, y0, x1, y1;
        xform_to_screen(vtm, gtm, ltm, &pts[i], &x0, &y0);
        xform_to_screen(vtm, gtm, ltm, &pts[j], &x1, &y1);
        image_line(src, x0, y0, x1, y1, c, width);
    }
}

/* Prints polygon vertices in world space (GTM * LTM) for debugging. */
static void print_polygon_debug(int n, Point *pts, const Matrix *gtm, const Matrix *ltm) {
    Matrix world;
    matrix_multiply(gtm, ltm, &world);
    printf("Polygon: %d vertices\n", n);
    for (int i = 0; i < n; i++) {
        Point tp;
        double w;
        matrix_multPoint(&world, &pts[i], &tp);
        w = fabs(tp.val[3]) < 1e-12 ? 1.0 : tp.val[3];
        printf("  ( %.3f, %.3f, %.3f )\n", tp.val[0] / w, tp.val[1] / w, tp.val[2] / w);
    }
}

/*
 * Core scene-graph traversal: walks md's element list, updates LTM and local DrawState,
 * rasterizes primitives, recurses into child modules with updated GTM and copied state.
 */
static void module_draw_inner(Module *md, Matrix *vtm, Matrix *gtm, DrawState *ds,
                              Lighting *light, Image *src, int depth) {
    (void)light;
    if (!md)
        return;
    Matrix ltm;
    MatrixStack stack;
    matrix_identity(&ltm);
    stack_init(&stack);
    DrawState local = *ds;

    for (Element *e = md->head; e; e = e->next) {
        if (module_draw_debug && module_draw_debug_elements) {
            dbg_indent(depth);
            printf("element: %s\n", elem_kind_name(e->kind));
        }
        switch (e->kind) {
        case ELEM_IDENTITY:
            matrix_identity(&ltm);
            break;
        case ELEM_PUSHMATRIX:
            stack_push(&stack, &ltm);
            break;
        case ELEM_POPMATRIX:
            if (!stack_pop(&stack, &ltm)) {
                matrix_identity(&ltm);
            }
            break;
        case ELEM_MATRIX: {
            Matrix tmp;
            matrix_multiply(&e->u.matrix, &ltm, &tmp);
            ltm = tmp;
            break;
        }
        case ELEM_COLOR:
            local.color.r = local.bodyColor.r = local.edgeColor.r = e->u.color.r;
            local.color.g = local.bodyColor.g = local.edgeColor.g = e->u.color.g;
            local.color.b = local.bodyColor.b = local.edgeColor.b = e->u.color.b;
            break;
        case ELEM_BODYCOLOR:
            local.bodyColor.r = e->u.color.r;
            local.bodyColor.g = e->u.color.g;
            local.bodyColor.b = e->u.color.b;
            break;
        case ELEM_EDGECOLOR:
            local.edgeColor.r = e->u.color.r;
            local.edgeColor.g = e->u.color.g;
            local.edgeColor.b = e->u.color.b;
            break;
        case ELEM_BODYWIDTH:
            local.bodyWidth = e->u.fparm;
            break;
        case ELEM_POINTSIZE:
            local.pointSize = e->u.fparm;
            break;
        case ELEM_MODULE: {
            Matrix gtm_child;
            matrix_multiply(gtm, &ltm, &gtm_child);
            DrawState child_ds = local;
            module_draw_inner(e->u.child, vtm, &gtm_child, &child_ds, NULL, src,
                              depth + 1);
            break;
        }
        case ELEM_POINT: {
            int sx, sy;
            xform_to_screen(vtm, gtm, &ltm, &e->u.point, &sx, &sy);
            if (module_draw_debug) {
                dbg_indent(depth);
                printf("plot point at (%.2f %.2f)\n", (double)sx, (double)sy);
            }
            image_plot_sized(src, sx, sy, &local.color, local.pointSize);
            break;
        }
        case ELEM_LINE: {
            int x0, y0, x1, y1;
            xform_to_screen(vtm, gtm, &ltm, &e->u.line.a, &x0, &y0);
            xform_to_screen(vtm, gtm, &ltm, &e->u.line.b, &x1, &y1);
            dbg_line_segment(x0, y0, x1, y1);
            /* Wireframe: use DrawState.color (module_color); matches course "current color" */
            image_line(src, x0, y0, x1, y1, &local.color, local.bodyWidth);
            break;
        }
        case ELEM_POLYLINE:
            draw_polyline_outline(src, e->u.polyline.n, e->u.polyline.pts, vtm,
                                  gtm, &ltm, &local.color, local.bodyWidth);
            break;
        case ELEM_POLYGON:
            if (module_draw_debug) {
                print_polygon_debug(e->u.polygon.n, e->u.polygon.pts, gtm, &ltm);
            }
            draw_polygon_outline(src, e->u.polygon.n, e->u.polygon.pts, vtm,
                                 gtm, &ltm, &local.color, local.bodyWidth);
            break;
        }
    }
    stack_free(&stack);
}

/* Entry point: optional VTM/GTM print, then module_draw_inner at depth 0. */
void module_draw(Module *md, Matrix *vtm, Matrix *gtm, DrawState *ds,
                 Lighting *light, Image *src) {
    if (module_draw_debug && module_draw_print_mvp) {
        printf("VTM:\n");
        matrix_print_pipes(vtm);
        printf("GTM:\n");
        matrix_print_pipes(gtm);
    }
    module_draw_inner(md, vtm, gtm, ds, light, src, 0);
}
