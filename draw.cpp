#include "picture.h"
#include <cmath>
#include <cstdlib>
using namespace std;

void set_pixel(Picture& img, int x, int y, int r, int g, int b) {
    if (x >= 0 && x < img.W && y >= 0 && y < img.H) {
        img.pic[y][x][0] = r;
        img.pic[y][x][1] = g;
        img.pic[y][x][2] = b;
    }
}

void fill_picture(Picture& img, int r, int g, int b) {
    for (int y = 0; y < img.H; y++) {
        for (int x = 0; x < img.W; x++) {
            img.pic[y][x][0] = r;
            img.pic[y][x][1] = g;
            img.pic[y][x][2] = b;
        }
    }
}

void copy_picture(Picture& from, Picture& to) {
    to.W = from.W;
    to.H = from.H;
    for (int y = 0; y < from.H; y++) {
        for (int x = 0; x < from.W; x++) {
            to.pic[y][x][0] = from.pic[y][x][0];
            to.pic[y][x][1] = from.pic[y][x][1];
            to.pic[y][x][2] = from.pic[y][x][2];
        }
    }
}

void dot(Picture& img, int x, int y, int size, int r, int g, int b) {
    if (size <= 1) {
        set_pixel(img, x, y, r, g, b);
        return;
    }

    int radius = size / 2;
    for (int dy = -radius; dy <= radius; dy++) {
        for (int dx = -radius; dx <= radius; dx++) {
            if (dx * dx + dy * dy <= radius * radius + radius) {
                set_pixel(img, x + dx, y + dy, r, g, b);
            }
        }
    }
}

void line(Picture& img, int x1, int y1, int x2, int y2, int size, int r, int g, int b) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    int steps = abs(dx);
    if (abs(dy) > steps) {
        steps = abs(dy);
    }

    if (steps == 0) {
        dot(img, x1, y1, size, r, g, b);
        return;
    }

    for (int i = 0; i <= steps; i++) {
        int x = (int)floor(x1 + (double)dx * i / steps + 0.5);
        int y = (int)floor(y1 + (double)dy * i / steps + 0.5);
        dot(img, x, y, size, r, g, b);
    }
}

void fill_rect(Picture& img, int x1, int y1, int x2, int y2, int r, int g, int b) {
    if (x1 > x2) {
        int t = x1;
        x1 = x2;
        x2 = t;
    }

    if (y1 > y2) {
        int t = y1;
        y1 = y2;
        y2 = t;
    }

    if (x1 < 0) {
        x1 = 0;
    }

    if (y1 < 0) {
        y1 = 0;
    }

    if (x2 > img.W - 1) {
        x2 = img.W - 1;
    }

    if (y2 > img.H - 1) {
        y2 = img.H - 1;
    }

    for (int y = y1; y <= y2; y++) {
        for (int x = x1; x <= x2; x++) {
            img.pic[y][x][0] = r;
            img.pic[y][x][1] = g;
            img.pic[y][x][2] = b;
        }
    }
}

void rectangle(Picture& img, int x1, int y1, int x2, int y2, int size, bool filled, int r, int g, int b) {
    if (x1 > x2) {
        int t = x1;
        x1 = x2;
        x2 = t;
    }

    if (y1 > y2) {
        int t = y1;
        y1 = y2;
        y2 = t;
    }

    if (size < 1) {
        size = 1;
    }

    int width = x2 - x1 + 1;
    int height = y2 - y1 + 1;

    if (filled || size * 2 >= width || size * 2 >= height) {
        fill_rect(img, x1, y1, x2, y2, r, g, b);

        return;
    }

    fill_rect(img, x1, y1, x2, y1 + size - 1, r, g, b);
    fill_rect(img, x1, y2 - size + 1, x2, y2, r, g, b);
    fill_rect(img, x1, y1, x1 + size - 1, y2, r, g, b);
    fill_rect(img, x2 - size + 1, y1, x2, y2, r, g, b);
}

void circle(Picture& img, int cx, int cy, int radius, int size, bool filled, int r, int g, int b) {
    if (radius < 1) {
        dot(img, cx, cy, size, r, g, b);
        return;
    }

    int inner = radius - size;
    if (inner < 0) {
        filled = true;
    }

    int outer_limit = radius * radius + radius;
    int inner_limit = inner * inner + inner;
    int y_start = cy - radius;
    int y_end = cy + radius;

    int x_start = cx - radius;
    int x_end = cx + radius;
    if (y_start < 0) {
        y_start = 0;
    }

    if (x_start < 0) {
        x_start = 0;
    }

    if (y_end > img.H - 1) {
        y_end = img.H - 1;
    }

    if (x_end > img.W - 1) {
        x_end = img.W - 1;
    }

    for (int y = y_start; y <= y_end; y++) {
        for (int x = x_start; x <= x_end; x++) {
            int distance = (x - cx) * (x - cx) + (y - cy) * (y - cy);
            if (distance <= outer_limit) {
                if (filled || distance > inner_limit) {
                    set_pixel(img, x, y, r, g, b);
                }
            }
        }
    }
}
