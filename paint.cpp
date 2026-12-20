#include "picture.h"
#include "helper.h"
#include <cmath>
#include <iostream>
using namespace std;

const int MAX_W = 1000;
const int MAX_H = 1000;

const int PEN = 0;
const int ERASER = 1;
const int LINE = 2;
const int RECT = 3;
const int CIRCLE = 4;
const int TRIANGLE = 5;
const int ARC = 6;
const int SHAPE = 7;
const int TOOL_COUNT = 8;

Picture canvas;
Picture work;

int tool = PEN;
int color_r = 0;
int color_g = 0;
int color_b = 0;
int brush_size = 5;
bool filled = false;
int sides = 5;
bool dragging = false;
int start_x = 0;
int start_y = 0;
int last_x = 0;
int last_y = 0;

void set_message(const char words[]) {
    cout << words << endl;
}

bool is_shape_tool(int t) {
    return t == LINE || t == RECT || t == CIRCLE || t == TRIANGLE || t == ARC || t == SHAPE;
}

void open_file() {
    int file_w = 0;
    int file_h = 0;
    if (!load_bmp(canvas, "picture.bmp", MAX_W, MAX_H, file_w, file_h)) {
        set_message("COULD NOT OPEN PICTURE.BMP (DAMAGED OR NOT 24-BIT)");
    } else if (file_w != canvas.W || file_h != canvas.H) {
        set_message("SHRUNK TO FIT: SAVING NOW REPLACES THE BIG ONE");
    } else {
        set_message("OPENED PICTURE.BMP");
    }
}

void save_file() {
    if (save_bmp(canvas, "picture.bmp")) {
        set_message("SAVED PICTURE.BMP");
    } else {
        set_message("COULD NOT SAVE THE FILE");
    }
}

void draw_tool_shape(Picture& img, int x1, int y1, int x2, int y2) {
    if (tool == LINE) {
        line(img, x1, y1, x2, y2, brush_size, color_r, color_g, color_b);
    } else if (tool == RECT) {
        rectangle(img, x1, y1, x2, y2, brush_size, filled, color_r, color_g, color_b);
    } else if (tool == CIRCLE) {
        int radius = (int)(sqrt((double)(x2 - x1) * (x2 - x1) + (double)(y2 - y1) * (y2 - y1)) + 0.5);
        circle(img, x1, y1, radius, brush_size, filled, color_r, color_g, color_b);
    } else if (tool == TRIANGLE) {
        triangle(img, (x1 + x2) / 2, y1, x1, y2, x2, y2, brush_size, filled, color_r, color_g, color_b);
    } else if (tool == ARC) {
        arc(img, x1, y1, x2, y2, brush_size, filled, color_r, color_g, color_b);
    } else if (tool == SHAPE) {
        shape(img, x1, y1, x2, y2, sides, brush_size, filled, color_r, color_g, color_b);
    }
}

void start_tool(int x, int y) {
    dragging = true;
    start_x = x;
    start_y = y;
    last_x = x;
    last_y = y;
    if (tool == PEN) {
        dot(canvas, x, y, brush_size, color_r, color_g, color_b);
    }

    if (tool == ERASER) {
        dot(canvas, x, y, brush_size, 255, 255, 255);
    }
}

void finish_tool(int x, int y) {
    dragging = false;
    if (is_shape_tool(tool)) {
        draw_tool_shape(canvas, start_x, start_y, x, y);
    }
}

void handle_keys() {
    if (is_key_pressed(256)) {
        dragging = false;
    } else if (dragging) {
        return;
    } else if (is_key_pressed('L')) {
        open_file();
    } else if (is_key_pressed('S')) {
        save_file();
    } else if (is_key_pressed('C')) {
        fill_picture(canvas, 255, 255, 255);
        set_message("CLEARED");
    } else if (is_key_pressed('F')) {
        filled = !filled;
    }

    for (int i = 0; i < TOOL_COUNT; i++) {
        if (is_key_pressed('1' + i) && !dragging) {
            tool = i;
        }
    }
}

void handle_mouse() {
    Position mouse = get_mouse_pos();
    int x = mouse.x;
    int y = mouse.y;
    bool inside = x >= 0 && x < canvas.W && y >= 0 && y < canvas.H;

    if (is_mouse_left_pressed()) {
        if (inside) {
            start_tool(x, y);
        }

        return;
    }

    if (dragging && is_mouse_left_down()) {
        if (tool == PEN) {
            line(canvas, last_x, last_y, x, y, brush_size, color_r, color_g, color_b);
        }

        if (tool == ERASER) {
            line(canvas, last_x, last_y, x, y, brush_size, 255, 255, 255);
        }

        last_x = x;
        last_y = y;
    }

    if (dragging && !is_mouse_left_down()) {
        finish_tool(x, y);
    }
}

void draw_preview() {
    Position mouse = get_mouse_pos();
    int x = mouse.x;
    int y = mouse.y;
    bool inside = x >= 0 && x < canvas.W && y >= 0 && y < canvas.H;
    if (dragging && is_shape_tool(tool)) {
        draw_tool_shape(work, start_x, start_y, x, y);
    }

    if ((tool == PEN || tool == ERASER) && inside && brush_size > 2) {
        circle(work, x, y, brush_size / 2, 1, false, 128, 128, 128);
    }
}

int main() {
    canvas.W = 800;
    canvas.H = 500;
    fill_picture(canvas, 255, 255, 255);
    copy_picture(canvas, work);

    while (display(work, 60)) {
        handle_keys();
        handle_mouse();
        copy_picture(canvas, work);
        draw_preview();
    }

    return 0;
}
