#include "picture.h"

Picture temp;

void stretch(Picture& img, int new_w, int new_h) {
    if (new_w < 1) {
        new_w = 1;
    }

    if (new_h < 1) {
        new_h = 1;
    }

    if (new_w > 1000) {
        new_w = 1000;
    }

    if (new_h > 1000) {
        new_h = 1000;
    }

    copy_picture(img, temp);
    img.W = new_w;
    img.H = new_h;
    for (int y = 0; y < new_h; y++) {
        for (int x = 0; x < new_w; x++) {
            int old_x = x * temp.W / new_w;
            int old_y = y * temp.H / new_h;
            img.pic[y][x][0] = temp.pic[old_y][old_x][0];
            img.pic[y][x][1] = temp.pic[old_y][old_x][1];
            img.pic[y][x][2] = temp.pic[old_y][old_x][2];
        }
    }
}

void scale(Picture& img, int percent) {
    int new_w = img.W * percent / 100;
    int new_h = img.H * percent / 100;
    stretch(img, new_w, new_h);
}

void crop(Picture& img, int x1, int y1, int x2, int y2) {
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

    int new_w = x2 - x1 + 1;

    int new_h = y2 - y1 + 1;

    if (new_w < 1 || new_h < 1) {
        return;
    }

    for (int y = 0; y < new_h; y++) {
        for (int x = 0; x < new_w; x++) {
            img.pic[y][x][0] = img.pic[y + y1][x + x1][0];
            img.pic[y][x][1] = img.pic[y + y1][x + x1][1];
            img.pic[y][x][2] = img.pic[y + y1][x + x1][2];
        }
    }

    img.W = new_w;
    img.H = new_h;
}

void tint(Picture& img, int r, int g, int b, int percent) {
    for (int y = 0; y < img.H; y++) {
        for (int x = 0; x < img.W; x++) {
            int old_r = img.pic[y][x][0];

            int old_g = img.pic[y][x][1];
            int old_b = img.pic[y][x][2];
            img.pic[y][x][0] = (old_r * (100 - percent) + r * percent) / 100;
            img.pic[y][x][1] = (old_g * (100 - percent) + g * percent) / 100;
            img.pic[y][x][2] = (old_b * (100 - percent) + b * percent) / 100;
        }
    }
}

void grey(Picture& img) {
    for (int y = 0; y < img.H; y++) {
        for (int x = 0; x < img.W; x++) {
            int r = img.pic[y][x][0];
            int g = img.pic[y][x][1];
            int b = img.pic[y][x][2];
            int value = (r * 30 + g * 59 + b * 11) / 100;
            img.pic[y][x][0] = value;
            img.pic[y][x][1] = value;
            img.pic[y][x][2] = value;
        }
    }
}

void red(Picture& img) {
    for (int y = 0; y < img.H; y++) {
        for (int x = 0; x < img.W; x++) {
            img.pic[y][x][1] = 0;
            img.pic[y][x][2] = 0;
        }
    }
}
