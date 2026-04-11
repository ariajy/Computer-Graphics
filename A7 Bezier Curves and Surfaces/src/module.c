/*
 * Assignment7: Bezier Curves and Surfaces
 * Name: Aria
 *
 * Scene graph as a linked list of Elements (lines, polygons, matrices, colors, nested modules).
 * module_draw walks the list, maintains a local modeling matrix (ltm), and projects geometry
 * with VTM * GTM * ltm into pixel coordinates for rasterization.
 */

#include "graphics.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* Element: one drawable or state-change item in a Module's singly linked list. */
typedef struct Element {
    ObjectType type;
    union {
        Point point;
        Line *line;
        Polyline *polyline;
        Polygon *polygon;
        Matrix matrix;
        Color color;
        float bodyWidth;
        float surfaceCoeff;
        Module *child;
    } u;
    struct Element *next;
} Element;

/* Module: head/tail pointers for efficient append. */
struct Module {
    Element *head;
    Element *tail;
};

/*
 * append -- Link element e at the end of module md's list.
 */
static void append(Module *md, Element *e) {
    if (!md->head)
        md->head = e;
    else
        md->tail->next = e;
    md->tail = e;
    e->next = NULL;
}

/*
 * elem_free -- Free one element; Lines and Polygons own heap data; nested modules recurse.
 */
static void elem_free(Element *e) {
    if (!e)
        return;
    if (e->type == ObjLine && e->u.line)
        free(e->u.line);
    if (e->type == ObjPolyline && e->u.polyline)
        polyline_free(e->u.polyline);
    if (e->type == ObjPolygon && e->u.polygon)
        polygon_free(e->u.polygon);
    if (e->type == ObjModule && e->u.child)
        module_delete(e->u.child);
    free(e);
}

/*
 * list_free -- Free an entire linked list of Elements.
 */
static void list_free(Element *e) {
    while (e) {
        Element *n = e->next;
        elem_free(e);
        e = n;
    }
}

/*
 * module_create -- Allocate an empty module (no elements).
 */
Module *module_create(void) {
    return (Module *)calloc(1, sizeof(Module));
}

/*
 * module_clear -- Remove and free all elements from md without freeing md itself.
 */
void module_clear(Module *md) {
    if (!md)
        return;
    list_free(md->head);
    md->head = md->tail = NULL;
}

/*
 * module_delete -- Clear elements and free the Module struct.
 */
void module_delete(Module *md) {
    if (!md)
        return;
    module_clear(md);
    free(md);
}

/*
 * module_module -- Embed a sub-module as a child element (drawn with a pushed GTM).
 */
void module_module(Module *md, Module *sub) {
    Element *e = (Element *)calloc(1, sizeof(Element));
    e->type = ObjModule;
    e->u.child = sub;
    append(md, e);
}

/*
 * module_point -- Append a single point (drawn as a pixel when transformed to screen).
 */
void module_point(Module *md, Point *p) {
    Element *e = (Element *)calloc(1, sizeof(Element));
    e->type = ObjPoint;
    point_copy(&e->u.point, p);
    append(md, e);
}

/*
 * module_line -- Append a line segment (Line is copied to heap).
 */
void module_line(Module *md, Line *p) {
    Element *e = (Element *)calloc(1, sizeof(Element));
    e->type = ObjLine;
    e->u.line = (Line *)malloc(sizeof(Line));
    *e->u.line = *p;
    append(md, e);
}

/*
 * module_polyline -- Append a polyline (deep copy; caller may free its Polyline after return).
 */
void module_polyline(Module *md, Polyline *pl) {
    if (!md || !pl || pl->numVertex < 2 || !pl->vertex)
        return;
    Polyline *copy = polyline_create();
    if (!copy)
        return;
    polyline_set(copy, pl->numVertex, pl->vertex);
    if (!copy->vertex || copy->numVertex < 2) {
        polyline_free(copy);
        return;
    }
    copy->zBuffer = pl->zBuffer;
    Element *e = (Element *)calloc(1, sizeof(Element));
    e->type = ObjPolyline;
    e->u.polyline = copy;
    append(md, e);
}

/*
 * module_polygon -- Append a polygon (ownership transfers to the module; freed on delete).
 */
void module_polygon(Module *md, Polygon *p) {
    Element *e = (Element *)calloc(1, sizeof(Element));
    e->type = ObjPolygon;
    e->u.polygon = p;
    append(md, e);
}

/*
 * module_identity -- Reset the local transformation matrix to identity at this point in traversal.
 */
void module_identity(Module *md) {
    Element *e = (Element *)calloc(1, sizeof(Element));
    e->type = ObjIdentity;
    append(md, e);
}

/*
 * append_matrix -- Append a generic 4x4 matrix multiply on the current ltm (post-multiply style order).
 */
static void append_matrix(Module *md, const Matrix *m) {
    Element *e = (Element *)calloc(1, sizeof(Element));
    e->type = ObjMatrix;
    matrix_copy(&e->u.matrix, m);
    append(md, e);
}

/*
 * module_translate2D -- 2D translation matrix element.
 */
void module_translate2D(Module *md, double tx, double ty) {
    Matrix m;
    matrix_identity(&m);
    m.m[0][3] = tx;
    m.m[1][3] = ty;
    append_matrix(md, &m);
}

/*
 * module_scale2D -- 2D scaling matrix element.
 */
void module_scale2D(Module *md, double sx, double sy) {
    Matrix m;
    matrix_identity(&m);
    m.m[0][0] = sx;
    m.m[1][1] = sy;
    append_matrix(md, &m);
}

/*
 * module_rotateZ -- Rotation about Z; pass cos(theta) and sin(theta).
 */
void module_rotateZ(Module *md, double cth, double sth) {
    Matrix m;
    matrix_identity(&m);
    m.m[0][0] = cth;
    m.m[0][1] = -sth;
    m.m[1][0] = sth;
    m.m[1][1] = cth;
    append_matrix(md, &m);
}

/*
 * module_shear2D -- 2D shear matrix element.
 */
void module_shear2D(Module *md, double shx, double shy) {
    Matrix m;
    matrix_identity(&m);
    m.m[0][1] = shx;
    m.m[1][0] = shy;
    append_matrix(md, &m);
}

/*
 * module_translate -- 3D translation.
 */
void module_translate(Module *md, double tx, double ty, double tz) {
    Matrix m;
    matrix_identity(&m);
    m.m[0][3] = tx;
    m.m[1][3] = ty;
    m.m[2][3] = tz;
    append_matrix(md, &m);
}

/*
 * module_scale -- 3D scaling.
 */
void module_scale(Module *md, double sx, double sy, double sz) {
    Matrix m;
    matrix_identity(&m);
    m.m[0][0] = sx;
    m.m[1][1] = sy;
    m.m[2][2] = sz;
    append_matrix(md, &m);
}

/*
 * module_rotateX -- Rotation about the X axis.
 */
void module_rotateX(Module *md, double cth, double sth) {
    Matrix m;
    matrix_identity(&m);
    m.m[1][1] = cth;
    m.m[1][2] = -sth;
    m.m[2][1] = sth;
    m.m[2][2] = cth;
    append_matrix(md, &m);
}

/*
 * module_rotateY -- Rotation about the Y axis.
 */
void module_rotateY(Module *md, double cth, double sth) {
    Matrix m;
    matrix_identity(&m);
    m.m[0][0] = cth;
    m.m[0][2] = sth;
    m.m[2][0] = -sth;
    m.m[2][2] = cth;
    append_matrix(md, &m);
}

/*
 * module_rotateXYZ -- Arbitrary orthonormal basis as rows of the upper 3x3 (column vectors u,v,w).
 */
void module_rotateXYZ(Module *md, Vector *u, Vector *v, Vector *w) {
    Matrix m;
    matrix_identity(&m);
    m.m[0][0] = u->val[0];
    m.m[0][1] = u->val[1];
    m.m[0][2] = u->val[2];
    m.m[1][0] = v->val[0];
    m.m[1][1] = v->val[1];
    m.m[1][2] = v->val[2];
    m.m[2][0] = w->val[0];
    m.m[2][1] = w->val[1];
    m.m[2][2] = w->val[2];
    append_matrix(md, &m);
}

/*
 * module_color -- Set the current drawing color for subsequent primitives.
 */
void module_color(Module *md, Color *c) {
    Element *e = (Element *)calloc(1, sizeof(Element));
    e->type = ObjColor;
    color_copy(&e->u.color, c);
    append(md, e);
}

/*
 * module_bodyColor -- Set body color (reserved for shading).
 */
void module_bodyColor(Module *md, Color *c) {
    Element *e = (Element *)calloc(1, sizeof(Element));
    e->type = ObjBodyColor;
    color_copy(&e->u.color, c);
    append(md, e);
}

/*
 * module_surfaceColor -- Set surface highlight color.
 */
void module_surfaceColor(Module *md, Color *c) {
    Element *e = (Element *)calloc(1, sizeof(Element));
    e->type = ObjSurfaceColor;
    color_copy(&e->u.color, c);
    append(md, e);
}

/*
 * module_surfaceCoeff -- Set surface coefficient.
 */
void module_surfaceCoeff(Module *md, float coeff) {
    Element *e = (Element *)calloc(1, sizeof(Element));
    e->type = ObjSurfaceCoeff;
    e->u.surfaceCoeff = coeff;
    append(md, e);
}

/*
 * module_bodyWidth -- Set line width hint (outline path may ignore; reserved).
 */
void module_bodyWidth(Module *md, float w) {
    Element *e = (Element *)calloc(1, sizeof(Element));
    e->type = ObjBodyWidth;
    e->u.bodyWidth = w;
    append(md, e);
}

/*
 * xform_to_screen_depth -- VTM * GTM * LTM * org; store pixel x,y in val[0],val[1] and depth z/w in val[2].
 */
static void xform_to_screen_depth(const Matrix *vtm, const Matrix *gtm, const Matrix *ltm,
                                  const Point *org, Point *out) {
    Matrix g_l, v_g_l;
    matrix_multiply(gtm, ltm, &g_l);
    matrix_multiply(vtm, &g_l, &v_g_l);
    Point tmp;
    matrix_xformPoint(&v_g_l, org, &tmp);
    double wv = tmp.val[3];
    if (fabs(wv) < 1e-12)
        wv = 1.0;
    out->val[0] = tmp.val[0] / wv;
    out->val[1] = tmp.val[1] / wv;
    out->val[2] = tmp.val[2] / wv;
    out->val[3] = 1.0;
}

/*
 * draw_poly_outline -- Transform each polygon vertex to screen space and stroke edges with line_draw.
 * zLine: non-zero if line segments should use the z-buffer (primitive flag AND global draw state).
 */
static void draw_poly_outline(Image *src, Polygon *poly, const Matrix *vtm, const Matrix *gtm,
                              const Matrix *ltm, Color c, float width, int zLine) {
    if (!poly || poly->nVertex < 2)
        return;
    for (int i = 0; i < poly->nVertex; i++) {
        int j = (i + 1) % poly->nVertex;
        Point pa, pb;
        xform_to_screen_depth(vtm, gtm, ltm, &poly->vertex[i], &pa);
        xform_to_screen_depth(vtm, gtm, ltm, &poly->vertex[j], &pb);
        Line L2;
        line_set(&L2, pa, pb);
        line_zBuffer(&L2, zLine);
        line_draw(&L2, src, c);
        (void)width;
    }
}

/*
 * module_draw -- Traverse the scene graph: update ltm for matrices, colors for state, rasterize
 * primitives into src. Child modules recurse with GTM replaced by GTM * ltm.
 *
 * VTM: view/projection to pixel space; GTM: global model transform; ds: draw state (colors, width).
 */
void module_draw(Module *md, Matrix *VTM, Matrix *GTM, DrawState *ds, Lighting *lighting, Image *src) {
    (void)lighting;
    if (!md)
        return;
    Matrix ltm;
    matrix_identity(&ltm);
    DrawState local_stack;
    if (ds)
        drawstate_copy(&local_stack, ds);
    else {
        color_set(&local_stack.color, 1.0f, 1.0f, 1.0f);
        color_set(&local_stack.flatColor, 1.0f, 1.0f, 1.0f);
        color_set(&local_stack.body, 1.0f, 1.0f, 1.0f);
        color_set(&local_stack.surface, 1.0f, 1.0f, 1.0f);
        local_stack.surfaceCoeff = 0.0f;
        local_stack.shade = ShadeFrame;
        local_stack.zBufferFlag = 1;
        point_set3D(&local_stack.viewer, 0.0, 0.0, 0.0);
        local_stack.bodyWidth = 1.0f;
    }
    DrawState *local = &local_stack;

    for (Element *e = md->head; e; e = e->next) {
        switch (e->type) {
        case ObjIdentity:
            matrix_identity(&ltm);
            break;
        case ObjMatrix: {
            Matrix tmp;
            matrix_multiply(&e->u.matrix, &ltm, &tmp);
            ltm = tmp;
            break;
        }
        case ObjColor:
            color_copy(&local->color, &e->u.color);
            break;
        case ObjBodyColor:
            color_copy(&local->body, &e->u.color);
            break;
        case ObjSurfaceColor:
            color_copy(&local->surface, &e->u.color);
            break;
        case ObjSurfaceCoeff:
            local->surfaceCoeff = e->u.surfaceCoeff;
            break;
        case ObjBodyWidth:
            local->bodyWidth = e->u.bodyWidth;
            break;
        case ObjModule: {
            Matrix gtm_child;
            matrix_multiply(GTM, &ltm, &gtm_child);
            DrawState child_ds;
            drawstate_copy(&child_ds, local);
            module_draw(e->u.child, VTM, &gtm_child, &child_ds, NULL, src);
            break;
        }
        case ObjPoint: {
            Point tp;
            xform_to_screen_depth(VTM, GTM, &ltm, &e->u.point, &tp);
            point_draw(&tp, src, local->color, local->zBufferFlag);
            break;
        }
        case ObjLine: {
            Point pa, pb;
            xform_to_screen_depth(VTM, GTM, &ltm, &e->u.line->a, &pa);
            xform_to_screen_depth(VTM, GTM, &ltm, &e->u.line->b, &pb);
            Line L2;
            line_set(&L2, pa, pb);
            line_zBuffer(&L2, e->u.line->zBuffer && local->zBufferFlag);
            line_draw(&L2, src, local->color);
            break;
        }
        case ObjPolyline: {
            Polyline *pl = e->u.polyline;
            if (!pl || !pl->vertex || pl->numVertex < 2)
                break;
            int nv = pl->numVertex;
            Point *tv = (Point *)malloc(sizeof(Point) * (size_t)nv);
            if (!tv)
                break;
            for (int i = 0; i < nv; i++)
                xform_to_screen_depth(VTM, GTM, &ltm, &pl->vertex[i], &tv[i]);
            Polyline P2;
            P2.numVertex = nv;
            P2.vertex = tv;
            P2.zBuffer = pl->zBuffer && local->zBufferFlag;
            polyline_draw(&P2, src, local->color);
            free(tv);
            break;
        }
        case ObjPolygon: {
            Polygon *pp = e->u.polygon;
            if (!pp || !pp->vertex || pp->nVertex < 2)
                break;
            int zOutline = pp->zBuffer && local->zBufferFlag;
            if (local->shade == ShadeFrame || pp->nVertex < 3) {
                draw_poly_outline(src, pp, VTM, GTM, &ltm, local->color, local->bodyWidth, zOutline);
                break;
            }
            int nv = pp->nVertex;
            Point *tv = (Point *)malloc(sizeof(Point) * (size_t)nv);
            if (!tv)
                break;
            for (int i = 0; i < nv; i++)
                xform_to_screen_depth(VTM, GTM, &ltm, &pp->vertex[i], &tv[i]);
            Polygon P2;
            P2.nVertex = nv;
            P2.vertex = tv;
            P2.zBuffer = pp->zBuffer;
            P2.oneSided = pp->oneSided;
            P2.color = pp->color;
            P2.normal = pp->normal;
            polygon_drawShade(&P2, src, local);
            free(tv);
            break;
        }
        default:
            break;
        }
    }
}
