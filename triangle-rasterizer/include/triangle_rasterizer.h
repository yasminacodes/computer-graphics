#ifndef TRIANGLE_RASTERIZER_H
#define TRIANGLE_RASTERIZER_H

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    uint8_t r, g, b;
} Color;

typedef struct {
    int x, y;
} Point;

typedef struct {
    int width;
    int height;
    uint8_t* framebuffer;
} TriangleRasterizer;

TriangleRasterizer* tr_create(int width, int height);
void tr_destroy(TriangleRasterizer* tr);

void tr_clear(TriangleRasterizer* tr, Color color);
void tr_draw_triangle(TriangleRasterizer* tr, Point a, Point b, Point c, Color color);
void tr_save_ppm(const TriangleRasterizer* tr, const char* filename);

#endif
