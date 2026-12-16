#include "picture.h"
#include "helper.h"
using namespace std;

Picture canvas;

int color_r = 0;
int color_g = 0;
int color_b = 0;
int brush_size = 5;
bool dragging = false;
int last_x = 0;
int last_y = 0;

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
