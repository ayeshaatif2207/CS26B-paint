#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;

const int MAX_W = 1000;
const int MAX_H = 1000;

Picture canvas;

int color_r = 0;
int color_g = 0;
int color_b = 0;
int brush_size = 5;
bool dragging = false;
int last_x = 0;
int last_y = 0;

void set_message(const char words[]) {
    cout << words << endl;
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

void start_tool(int x, int y) {
    dragging = true;
    last_x = x;
    last_y = y;
    dot(canvas, x, y, brush_size, color_r, color_g, color_b);
}

void handle_keys() {
    if (is_key_pressed('C')) {
        fill_picture(canvas, 255, 255, 255);
    }

    if (is_key_pressed('L')) {
        open_file();
    }

    if (is_key_pressed('S')) {
        save_file();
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
        line(canvas, last_x, last_y, x, y, brush_size, color_r, color_g, color_b);
        last_x = x;
        last_y = y;
    }

    if (dragging && !is_mouse_left_down()) {
        dragging = false;
    }
}

int main() {
    canvas.W = 800;
    canvas.H = 500;
    fill_picture(canvas, 255, 255, 255);

    while (display(canvas, 60)) {
        handle_keys();
        handle_mouse();
    }

    return 0;
}
