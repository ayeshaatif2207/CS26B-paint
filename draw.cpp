//BSCS25110 Ayesha Atif 
#include "picture.h"
#include <cmath>
#include <cstdlib>
using namespace std;

const double PI = 3.14159265358979;

const char font_letters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.,:;-_/\\%!?()+='<> ";

const char font[56][36] = {
    ".###." "#...#" "#...#" "#####" "#...#" "#...#" "#...#",
    "####." "#...#" "#...#" "####." "#...#" "#...#" "####.",
    ".###." "#...#" "#...." "#...." "#...." "#...#" ".###.",
    "####." "#...#" "#...#" "#...#" "#...#" "#...#" "####.",
    "#####" "#...." "#...." "####." "#...." "#...." "#####",
    "#####" "#...." "#...." "####." "#...." "#...." "#....",
    ".###." "#...#" "#...." "#.###" "#...#" "#...#" ".####",
    "#...#" "#...#" "#...#" "#####" "#...#" "#...#" "#...#",
    ".###." "..#.." "..#.." "..#.." "..#.." "..#.." ".###.",
    "..###" "...#." "...#." "...#." "...#." "#..#." ".##..",
    "#...#" "#..#." "#.#.." "##..." "#.#.." "#..#." "#...#",
    "#...." "#...." "#...." "#...." "#...." "#...." "#####",
    "#...#" "##.##" "#.#.#" "#.#.#" "#...#" "#...#" "#...#",
    "#...#" "#...#" "##..#" "#.#.#" "#..##" "#...#" "#...#",
    ".###." "#...#" "#...#" "#...#" "#...#" "#...#" ".###.",
    "####." "#...#" "#...#" "####." "#...." "#...." "#....",
    ".###." "#...#" "#...#" "#...#" "#.#.#" "#..#." ".##.#",
    "####." "#...#" "#...#" "####." "#.#.." "#..#." "#...#",
    ".####" "#...." "#...." ".###." "....#" "....#" "####.",
    "#####" "..#.." "..#.." "..#.." "..#.." "..#.." "..#..",
    "#...#" "#...#" "#...#" "#...#" "#...#" "#...#" ".###.",
    "#...#" "#...#" "#...#" "#...#" "#...#" ".#.#." "..#..",
    "#...#" "#...#" "#...#" "#.#.#" "#.#.#" "#.#.#" ".#.#.",
    "#...#" "#...#" ".#.#." "..#.." ".#.#." "#...#" "#...#",
    "#...#" "#...#" ".#.#." "..#.." "..#.." "..#.." "..#..",
    "#####" "....#" "...#." "..#.." ".#..." "#...." "#####",
    ".###." "#...#" "#..##" "#.#.#" "##..#" "#...#" ".###.",
    "..#.." ".##.." "..#.." "..#.." "..#.." "..#.." ".###.",
    ".###." "#...#" "....#" "...#." "..#.." ".#..." "#####",
    "####." "....#" "....#" ".###." "....#" "....#" "####.",
    "...#." "..##." ".#.#." "#..#." "#####" "...#." "...#.",
    "#####" "#...." "####." "....#" "....#" "#...#" ".###.",
    ".###." "#...." "#...." "####." "#...#" "#...#" ".###.",
    "#####" "....#" "...#." "..#.." ".#..." ".#..." ".#...",
    ".###." "#...#" "#...#" ".###." "#...#" "#...#" ".###.",
    ".###." "#...#" "#...#" ".####" "....#" "....#" ".###.",
    "....." "....." "....." "....." "....." ".##.." ".##..",
    "....." "....." "....." "....." ".##.." "..#.." ".#...",
    "....." ".##.." ".##.." "....." ".##.." ".##.." ".....",
    "....." ".##.." ".##.." "....." ".##.." "..#.." ".#...",
    "....." "....." "....." ".###." "....." "....." ".....",
    "....." "....." "....." "....." "....." "....." "#####",
    "....#" "....#" "...#." "..#.." ".#..." "#...." "#....",
    "#...." "#...." ".#..." "..#.." "...#." "....#" "....#",
    "##..#" "##..#" "...#." "..#.." ".#..." "#..##" "#..##",
    "..#.." "..#.." "..#.." "..#.." "..#.." "....." "..#..",
    ".###." "#...#" "....#" "...#." "..#.." "....." "..#..",
    "...#." "..#.." ".#..." ".#..." ".#..." "..#.." "...#.",
    ".#..." "..#.." "...#." "...#." "...#." "..#.." ".#...",
    "....." "..#.." "..#.." "#####" "..#.." "..#.." ".....",
    "....." "....." "#####" "....." "#####" "....." ".....",
    "..#.." "..#.." "....." "....." "....." "....." ".....",
    "...#." "..#.." ".#..." "#...." ".#..." "..#.." "...#.",
    ".#..." "..#.." "...#." "....#" "...#." "..#.." ".#...",
    "....." "....." "....." "....." "....." "....." ".....",
    "#####" "#####" "#####" "#####" "#####" "#####" "#####"
};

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
    if (inner <= 0) {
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

void triangle(Picture& img, int x1, int y1, int x2, int y2, int x3, int y3, int size, bool filled, int r, int g, int b) {
    if (!filled) {
        line(img, x1, y1, x2, y2, size, r, g, b);
        line(img, x2, y2, x3, y3, size, r, g, b);
        line(img, x3, y3, x1, y1, size, r, g, b);
        return;
    }

    int left = x1;
    int right = x1;

    int top = y1;
    int bottom = y1;
    if (x2 < left) {
        left = x2;
    }

    if (x3 < left) {
        left = x3;
    }

    if (x2 > right) {
        right = x2;
    }

    if (x3 > right) {
        right = x3;
    }

    if (y2 < top) {
        top = y2;
    }

    if (y3 < top) {
        top = y3;
    }

    if (y2 > bottom) {
        bottom = y2;
    }

    if (y3 > bottom) {
        bottom = y3;
    }

    if (left < 0) {
        left = 0;
    }

    if (top < 0) {
        top = 0;
    }

    if (right > img.W - 1) {
        right = img.W - 1;
    }

    if (bottom > img.H - 1) {
        bottom = img.H - 1;
    }

    for (int y = top; y <= bottom; y++) {
        for (int x = left; x <= right; x++) {
            int side1 = (x2 - x1) * (y - y1) - (y2 - y1) * (x - x1);
            int side2 = (x3 - x2) * (y - y2) - (y3 - y2) * (x - x2);
            int side3 = (x1 - x3) * (y - y3) - (y1 - y3) * (x - x3);

            bool all_positive = side1 >= 0 && side2 >= 0 && side3 >= 0;
            bool all_negative = side1 <= 0 && side2 <= 0 && side3 <= 0;

            if (all_positive || all_negative) {
                set_pixel(img, x, y, r, g, b);
            }
        }
    }
}

void arc(Picture& img, int x1, int y1, int x2, int y2, int size, bool filled, int r, int g, int b) {
    double cx = (x1 + x2) / 2.0;
    double cy = (y1 + y2) / 2.0;
    double radius = sqrt((double)(x2 - x1) * (x2 - x1) + (double)(y2 - y1) * (y2 - y1)) / 2.0;
    if (radius < 1) {
        dot(img, x1, y1, size, r, g, b);

        return;
    }

    double start = atan2(y1 - cy, x1 - cx);

    if (filled) {
        double middle_x = cos(start + PI / 2);
        double middle_y = sin(start + PI / 2);
        int top = (int)(cy - radius) - 1;
        int bottom = (int)(cy + radius) + 1;
        int left = (int)(cx - radius) - 1;

        int right = (int)(cx + radius) + 1;

        for (int y = top; y <= bottom; y++) {
            for (int x = left; x <= right; x++) {
                double dx = x - cx;
                double dy = y - cy;

                bool inside_circle = dx * dx + dy * dy <= radius * radius;
                bool right_side = dx * middle_x + dy * middle_y >= 0;
                if (inside_circle && right_side) {
                    set_pixel(img, x, y, r, g, b);
                }
            }
        }

        return;
    }

    int steps = (int)(radius * 2) + 8;
    int old_x = x1;
    int old_y = y1;
    for (int i = 1; i <= steps; i++) {
        double angle = start + PI * i / steps;
        int new_x = (int)floor(cx + radius * cos(angle) + 0.5);
        int new_y = (int)floor(cy + radius * sin(angle) + 0.5);
        line(img, old_x, old_y, new_x, new_y, size, r, g, b);
        old_x = new_x;
        old_y = new_y;
    }
}

void shape(Picture& img, int cx, int cy, int x2, int y2, int sides, int size, bool filled, int r, int g, int b) {
    if (sides < 3) {
        sides = 3;
    }

    if (sides > 12) {
        sides = 12;
    }

    double radius = sqrt((double)(x2 - cx) * (x2 - cx) + (double)(y2 - cy) * (y2 - cy));
    double start = atan2(y2 - cy, x2 - cx);
    int corner_x[13];

    int corner_y[13];
    for (int i = 0; i <= sides; i++) {
        double angle = start + 2 * PI * i / sides;
        corner_x[i] = (int)floor(cx + radius * cos(angle) + 0.5);
        corner_y[i] = (int)floor(cy + radius * sin(angle) + 0.5);
    }

    for (int i = 0; i < sides; i++) {
        if (filled) {
            triangle(img, cx, cy, corner_x[i], corner_y[i], corner_x[i + 1], corner_y[i + 1], size, true, r, g, b);
        } else {
            line(img, corner_x[i], corner_y[i], corner_x[i + 1], corner_y[i + 1], size, r, g, b);
        }
    }
}

int find_letter(char c) {
    if (c >= 'a' && c <= 'z') {
        c = c - 32;
    }

    for (int i = 0; font_letters[i] != '\0'; i++) {
        if (font_letters[i] == c) {
            return i;
        }
    }

    return 55;
}

void text(Picture& img, int x, int y, const char message[], int size, int r, int g, int b) {
    if (size < 1) {
        size = 1;
    }

    int letter_x = x;
    for (int i = 0; message[i] != '\0'; i++) {
        int index = find_letter(message[i]);
        for (int row = 0; row < 7; row++) {
            for (int col = 0; col < 5; col++) {
                if (font[index][row * 5 + col] == '#') {
                    int px = letter_x + col * size;
                    int py = y + row * size;
                    fill_rect(img, px, py, px + size - 1, py + size - 1, r, g, b);
                }
            }
        }

        letter_x = letter_x + 6 * size;
    }
}

int text_width(const char message[], int size) {
    int count = 0;
    while (message[count] != '\0') {
        count++;
    }

    if (count == 0) {
        return 0;
    }

    return count * 6 * size - size;
}
