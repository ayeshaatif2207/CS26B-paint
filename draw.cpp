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
