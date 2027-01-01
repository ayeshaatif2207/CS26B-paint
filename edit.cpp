//BSCS25110 Ayesha Atif 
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

void border(Picture& img, int thickness, int r, int g, int b) {
    if (thickness < 1) return;
    if (thickness * 2 > img.W) thickness = (img.W + 1) / 2;
    if (thickness * 2 > img.H) thickness = (img.H + 1) / 2;
    for (int y = 0; y < img.H; y++) {
        for (int x = 0; x < img.W; x++) {
            if (x < thickness || x >= img.W - thickness || y < thickness || y >= img.H - thickness) {
                set_pixel(img, x, y, r, g, b);
            }
        }
    }
}

void frame(Picture& img, int thickness, int r, int g, int b) {
    copy_picture(img, temp);
    img.W = temp.W + thickness * 2;
    img.H = temp.H + thickness * 2;
    for (int y = 0; y < img.H; y++) {
        for (int x = 0; x < img.W; x++) {
            bool inside_x = x >= thickness && x < thickness + temp.W;

            bool inside_y = y >= thickness && y < thickness + temp.H;
            if (inside_x && inside_y) {
                img.pic[y][x][0] = temp.pic[y - thickness][x - thickness][0];
                img.pic[y][x][1] = temp.pic[y - thickness][x - thickness][1];
                img.pic[y][x][2] = temp.pic[y - thickness][x - thickness][2];
            } else {
                int top = y;
                int bottom = img.H - 1 - y;
                int left = x;
                int right = img.W - 1 - x;
                int nearest = top;
                if (bottom < nearest) {
                    nearest = bottom;
                }

                if (left < nearest) {
                    nearest = left;
                }

                if (right < nearest) {
                    nearest = right;
                }

                if (nearest < 2 || nearest >= thickness - 2) {
                    set_pixel(img, x, y, r / 3, g / 3, b / 3);
                } else if (nearest == top || nearest == left) {
                    set_pixel(img, x, y, (r + 255) / 2, (g + 255) / 2, (b + 255) / 2);
                } else {
                    set_pixel(img, x, y, r * 2 / 3, g * 2 / 3, b * 2 / 3);
                }
            }
        }
    }
}

void mirror(Picture& img) {
    for (int y = 0; y < img.H; y++) {
        for (int x = 0; x < img.W / 2; x++) {
            int other = img.W - 1 - x;
            for (int c = 0; c < 3; c++) {
                unsigned char t = img.pic[y][x][c];
                img.pic[y][x][c] = img.pic[y][other][c];
                img.pic[y][other][c] = t;
            }
        }
    }
}

void flip_vertical(Picture& img) {
    for (int y = 0; y < img.H / 2; y++) {
        int other = img.H - 1 - y;
        for (int x = 0; x < img.W; x++) {
            for (int c = 0; c < 3; c++) {
                unsigned char t = img.pic[y][x][c];
                img.pic[y][x][c] = img.pic[other][x][c];
                img.pic[other][x][c] = t;
            }
        }
    }
}

void rotate_90(Picture& img) {
    copy_picture(img, temp);
    img.W = temp.H;
    img.H = temp.W;
    for (int y = 0; y < img.H; y++) {
        for (int x = 0; x < img.W; x++) {
            int old_x = y;

            int old_y = temp.H - 1 - x;
            img.pic[y][x][0] = temp.pic[old_y][old_x][0];
            img.pic[y][x][1] = temp.pic[old_y][old_x][1];
            img.pic[y][x][2] = temp.pic[old_y][old_x][2];
        }
    }
}
