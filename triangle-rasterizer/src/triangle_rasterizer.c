#include "triangle_rasterizer.h"

static void set_pixel(TriangleRasterizer* tr, int x, int y, Color color) {
    if (x < 0 || x >= tr->width || y < 0 || y >= tr->height) return;

    int i = (y * tr->width + x) * 3;
    tr->framebuffer[i]     = color.r;
    tr->framebuffer[i + 1] = color.g;
    tr->framebuffer[i + 2] = color.b;
}

static int edge_function(Point a, Point b, Point p) {
    return (b.x - a.x)*(p.y - a.y) - (b.y - a.y)*(p.x - a.x);
}

static bool point_in_triangle(Point p, Point a, Point b, Point c) {
    int w0 = edge_function(b, c, p);
    int w1 = edge_function(c, a, p);
    int w2 = edge_function(a, b, p);
    return (w0 >= 0 && w1 >= 0 && w2 >= 0);
}

TriangleRasterizer* tr_create(int width, int height) {
    TriangleRasterizer* tr = malloc(sizeof(TriangleRasterizer));
    tr->width = width;
    tr->height = height;
    tr->framebuffer = calloc(width * height * 3, sizeof(uint8_t));
    return tr;
}

void tr_destroy(TriangleRasterizer* tr) {
    if (tr) {
        free(tr->framebuffer);
        free(tr);
    }
}

void tr_clear(TriangleRasterizer* tr, Color color) {
    for (int y = 0; y < tr->height; y++) {
        for (int x = 0; x < tr->width; x++) {
            set_pixel(tr, x, y, color);
        }
    }
}

void tr_draw_triangle(TriangleRasterizer* tr, Point a, Point b, Point c, Color color) {
    int min_x = fmin(fmin(a.x, b.x), c.x);
    int max_x = fmax(fmax(a.x, b.x), c.x);
    int min_y = fmin(fmin(a.y, b.y), c.y);
    int max_y = fmax(fmax(a.y, b.y), c.y);

    for (int y = min_y; y <= max_y; y++) {
        for (int x = min_x; x <= max_x; x++) {
            Point p = {x, y};
            if (point_in_triangle(p, a, b, c)) {
                set_pixel(tr, x, y, color);
            }
        }
    }
}

void tr_save_ppm(const TriangleRasterizer* tr, const char* filename) {
    FILE* f = fopen(filename, "wb");
    if (!f) {
        perror("File cannot be open");
        exit(1);
    }

    fprintf(f, "P6\n%d %d\n255\n", tr->width, tr->height);
    fwrite(tr->framebuffer, 1, tr->width * tr->height * 3, f);
    fclose(f);
}
