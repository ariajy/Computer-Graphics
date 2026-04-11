/*
 * Assignment7: Bezier Curves and Surfaces
 * Name: Aria
 *
 * Rotating "disco ball": high-subdivision latitude/longitude sphere with alternating metallic line
 * colors (checkerboard on the grid), many frames with very slow cumulative Y rotation. Writes
 * image/frame/disco-frame000.ppm … Combine frames with ImageMagick or ffmpeg to GIF/MP4.
 */

#include "graphics.h"
#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/* Radians per frame — small for slow spin (larger divisor = slower). */
#define DISCO_ROT_PER_FRAME (M_PI / 1000.0)
/* Number of output frames (more frames = longer clip at the same angular speed). */
#define DISCO_NUM_FRAMES 120

/*
 * add_disco_sphere -- Append wireframe sphere geometry (same layout as module_sphere) to md, but
 *                     set two alternating colors per grid cell so adjacent facets read as mirrored
 *                     tiles. Radius 0.5, centered at origin.
 *
 * Parameters:
 *   md     - Scene module to append lines and colors to.
 *   slices - Longitudinal meridians (minimum 4); use 24–36 for a dense disco grid.
 *   stacks - Latitudinal bands (minimum 2); use 16–24 with slices for many small quads.
 */
static void add_disco_sphere(Module *md, int slices, int stacks) {
    /* Set the minimum number of slices and stacks to 4 and 2 */
    int sl = slices < 4 ? 4 : slices;
    int st = stacks < 2 ? 2 : stacks;
    double r = 0.5;
    /* Set the colors for the bright and dim cells */
    Color bright, dim;
    color_set(&bright, 0.92f, 0.93f, 0.96f);
    color_set(&dim, 0.55f, 0.58f, 0.65f);

    /* Loop through each stack and slice to create the sphere */
    for (int i = 0; i < st; i++) {
        /* Polar angle bounds for stack i: band between two parallels (north pole = 0, south = pi). */
        double phi0 = M_PI * (double)i / (double)st;
        double phi1 = M_PI * (double)(i + 1) / (double)st;
        /* For each longitudinal slice j around the Y axis (0 .. sl-1). */
        for (int j = 0; j < sl; j++) {
            /* Azimuth bounds for slice j: sector between two meridians (full turn = 2*pi). */
            double th0 = 2.0 * M_PI * (double)j / (double)sl;       /* azimuth (rad) at the first meridian of this slice */
            double th1 = 2.0 * M_PI * (double)(j + 1) / (double)sl; /* azimuth (rad) at the next meridian (end of sector) */

            /* Latitude part: sin(phi) scales xz radius; cos(phi) is height along +Y (phi from north pole). */
            double sp0 = sin(phi0), sp1 = sin(phi1); /* sp* = horizontal radius factor for lower/upper ring */
            double cp0 = cos(phi0), cp1 = cos(phi1); /* cp* = Y component for lower/upper ring */

            /* Longitude part: direction in the xz plane for each meridian boundary. */
            double c0 = cos(th0), c1 = cos(th1); /* cos(theta) -> x scale */
            double s0 = sin(th0), s1 = sin(th1); /* sin(theta) -> z scale */

            /* Four corners of one surface cell: names are (latitude index, longitude index). */
            Point p00, p01, p10, p11;
            /* Lower ring (phi0), between meridians th0 and th1: x=r*sin(phi)*cos(th), y=r*cos(phi), z=r*sin(phi)*sin(th). */
            point_set3D(&p00, r * sp0 * c0, r * cp0, r * sp0 * s0); /* corner at (phi0, th0) */
            point_set3D(&p01, r * sp0 * c1, r * cp0, r * sp0 * s1); /* corner at (phi0, th1) */
            point_set3D(&p10, r * sp1 * c0, r * cp1, r * sp1 * s0); /* corner at (phi1, th0) */
            point_set3D(&p11, r * sp1 * c1, r * cp1, r * sp1 * s1); /* corner at (phi1, th1) */

            /* Three line segments forming an “U”: bottom edge, top edge, and one vertical side (open quad outline). */
            Line L1, L2, L3;
            line_set(&L1, p00, p01); /* horizontal arc along lower latitude between th0 and th1 */
            line_set(&L2, p10, p11); /* horizontal arc along upper latitude between th0 and th1 */
            line_set(&L3, p00, p10); /* vertical-ish meridian segment connecting the two latitudes */

            /* Checkerboard: even (i+j) uses bright color, odd uses dim (adjacent cells alternate). */
            Color *cell = (((i + j) & 1) == 0) ? &bright : &dim;
            module_color(md, cell);   /* set current draw color for following geometry */
            module_line(md, &L1);     /* emit lower parallel segment into the scene module */
            module_color(md, cell);   /* re-apply color (module may reset per primitive) */
            module_line(md, &L2);     /* emit upper parallel segment */
            module_color(md, cell);
            module_line(md, &L3);     /* emit side segment; other edges come from neighboring cells */
        }
    }
}

/*
 * main -- Build disco ball module, render DISCO_NUM_FRAMES with slow world Y rotation (GTM), export PPMs.
 */
int main(void) {
    int frame;
    int rows = 400, cols = 500;
    Image *src = image_create(rows, cols);
    if (!src)
        return 1;

    Module *ball = module_create();
    module_bodyWidth(ball, 1.35f);
    add_disco_sphere(ball, 32, 22);

    DrawState *ds = drawstate_create();
    Color fallback;
    color_set(&fallback, 1.0f, 1.0f, 1.0f);
    drawstate_setColor(ds, fallback);

    Matrix VTM, GTM;
    matrix_identity(&GTM);
    matrix_rotateY(&GTM, cos(M_PI / 10.0), sin(M_PI / 10.0));

    View3D view;
    point_set3D(&view.vrp, 0.0, 0.2, -2.8);
    vector_set(&view.vpn, 0.0, 0.0, 1.0);
    vector_set(&view.vup, 0.0, 1.0, 0.0);
    view.d = 1.0;
    view.du = 1.0;
    view.dv = 1.0 * rows / cols;
    view.screeny = rows;
    view.screenx = cols;
    view.f = 0.1;
    view.b = 4.0;

    matrix_setView3D(&VTM, &view);

    if (mkdir("image/frame", 0755) != 0 && errno != EEXIST) {
        perror("mkdir image/frame");
        drawstate_free(ds);
        image_free(src);
        module_delete(ball);
        return 1;
    }

    printf("Rendering %d disco-ball frames (very slow Y rotation) to image/frame/disco-frame%%03d.ppm\n",
           DISCO_NUM_FRAMES);

    for (frame = 0; frame < DISCO_NUM_FRAMES; frame++) {
        char buffer[256];
        image_reset(src);
        matrix_rotateY(&GTM, cos(DISCO_ROT_PER_FRAME), sin(DISCO_ROT_PER_FRAME));
        module_draw(ball, &VTM, &GTM, ds, NULL, src);
        sprintf(buffer, "image/frame/disco-frame%03d.ppm", frame);
        image_write(src, buffer);
    }

    printf("Done. Example GIF (slow playback): convert -delay 12 -loop 0 "
           "image/frame/disco-frame*.ppm image/disco.gif\n");

    drawstate_free(ds);
    image_free(src);
    module_delete(ball);
    return 0;
}
