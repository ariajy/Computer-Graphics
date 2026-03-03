#include <stdio.h>
#include "graphics.h"

int main(int argc, char *argv[]) {

    Image *src;
    Line l;
    Color white;

    color_set(&white, 1.0, 1.0, 1.0);

    // Create image
    src = image_create(400, 600);

    /* --------- Normal dashed line (no AA comparison) --------- */
    line_set2D(&l, 50, 50, 550, 150);
    line_draw(&l, src, white);

    /* --------- Anti-aliased dashed line (same slope) --------- */
    line_set2D(&l, 50, 100, 550, 200);
    line_draw(&l, src, white);

    image_write(src, "test_antialias.ppm");

    image_free(src);

    return 0;
}
