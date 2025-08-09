#include "triangle_rasterizer.h"
#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

#define DEFAULT_WIDTH   400
#define DEFAULT_HEIGHT  400
#define DEFAULT_CELLS_X 10
#define DEFAULT_CELLS_Y 10

int rand_range(int min, int max) {
    return min + rand() % (max - min + 1);
}

Color random_color() {
    return (Color){
        .r = rand_range(50, 255),
        .g = rand_range(50, 255),
        .b = rand_range(50, 255)
    };
}

void draw_random_triangle_in_cell(TriangleRasterizer* tr, int cell_x, int cell_y, int cell_w, int cell_h) {
    int ox = cell_x * cell_w;
    int oy = cell_y * cell_h;
    Point a = { ox + rand_range(0, cell_w), oy + rand_range(0, cell_h) };
    Point b = { ox + rand_range(0, cell_w), oy + rand_range(0, cell_h) };
    Point c = { ox + rand_range(0, cell_w), oy + rand_range(0, cell_h) };
    Color color = random_color();
    tr_draw_triangle(tr, a, b, c, color);
}

int file_exists(const char* filename) {
    struct stat buffer;
    return (stat(filename, &buffer) == 0);
}

void generate_unique_filename(char* buffer, size_t size) {
    int index = 1;
    do {
        snprintf(buffer, size, "pattern%d.ppm", index);
        index++;
    } while (file_exists(buffer) && index < 10000);
}

int main(int argc, char* argv[]) {
    srand((unsigned)time(NULL));
    int width   = DEFAULT_WIDTH;
    int height  = DEFAULT_HEIGHT;
    int cells_x = DEFAULT_CELLS_X;
    int cells_y = DEFAULT_CELLS_Y;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--width") == 0 && i + 1 < argc) {
            width = atoi(argv[++i]);
        } else if (strcmp(argv[i], "--height") == 0 && i + 1 < argc) {
            height = atoi(argv[++i]);
        } else if (strcmp(argv[i], "--cellsx") == 0 && i + 1 < argc) {
            cells_x = atoi(argv[++i]);
        } else if (strcmp(argv[i], "--cellsy") == 0 && i + 1 < argc) {
            cells_y = atoi(argv[++i]);
        }
    }

    if (width <= 0)   width = DEFAULT_WIDTH;
    if (height <= 0)  height = DEFAULT_HEIGHT;
    if (cells_x <= 0) cells_x = DEFAULT_CELLS_X;
    if (cells_y <= 0) cells_y = DEFAULT_CELLS_Y;

    TriangleRasterizer* tr = tr_create(width, height);
    tr_clear(tr, (Color){0, 0, 0});

    int cell_w = width / cells_x;
    int cell_h = height / cells_y;

    for (int y = 0; y < cells_y; y++) {
        for (int x = 0; x < cells_x; x++) {
            draw_random_triangle_in_cell(tr, x, y, cell_w, cell_h);
        }
    }

    char output_filename[64];
    generate_unique_filename(output_filename, sizeof(output_filename));
    tr_save_ppm(tr, output_filename);
    tr_destroy(tr);

    printf("Imagen generada: %s\n", output_filename);
    return 0;
}
