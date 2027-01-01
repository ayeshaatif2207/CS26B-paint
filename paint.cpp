//BSCS25110 Ayesha Atif 
#include "picture.h"
#include "helper.h"
#include <cmath>
#include <cstring>
using namespace std;

const int PANEL_H = 100;
const int VIEW_H = 520;
const int MIN_VIEW_H = 400;
const int SCREEN_MIN_W = 800;
const int MAX_W = 1000;
const int MAX_H = 1000;
const int UNDO_COUNT = 10;

const int PEN = 0;
const int ERASER = 1;
const int LINE = 2;
const int RECT = 3;
const int CIRCLE = 4;
const int TRIANGLE = 5;
const int ARC = 6;
const int SHAPE = 7;
const int CROP = 8;
const int PICK = 9;
const int TEXT = 10;
const int TOOL_COUNT = 11;
const char tool_names[TOOL_COUNT][8] = {"PEN", "ERASE", "LINE", "RECT", "CIRC", "TRI", "ARC", "SHAPE", "CROP", "PICK", "TEXT"};

const int SIZE_COUNT = 6;
const int sizes[SIZE_COUNT] = {1, 3, 5, 9, 15, 25};

const int COLOR_COUNT = 14;
const int palette[COLOR_COUNT][3] = {
    {0, 0, 0}, {255, 255, 255}, {128, 128, 128}, {220, 30, 30}, {255, 140, 0}, {255, 220, 0}, {40, 170, 60},
    {0, 100, 40}, {0, 200, 220}, {30, 80, 220}, {20, 30, 110}, {140, 60, 190}, {255, 120, 180}, {130, 80, 40}
};

const int HELP_COUNT = 14;
const char help_lines[HELP_COUNT][50] = {
    "HELP   (PRESS H TO CLOSE)",
    "",
    "LEFT MOUSE    USE THE TOOL",
    "RIGHT MOUSE   PICK A COLOUR",
    "L  OPEN BMP          S  SAVE BMP",
    "N  NEW CANVAS        C  CLEAR",
    "G  GREY              R  RED",
    "T  TINT              B  BORDER",
    "F  FRAME             M  MIRROR",
    "V  FLIP VERTICAL     O  ROTATE 90",
    "K  SCALE             W  STRETCH",
    "Z  UNDO              UP/DOWN  SCROLL",
    "ESC  CANCEL A SHAPE OR TYPING",
    "TOP PANEL: TOOLS, COLOURS, SIZES, FILL"
};

Picture canvas;
Picture work;
Picture screen;
Picture history[UNDO_COUNT];
int history_next = 0;
int history_count = 0;

int tool = PEN;
int previous_tool = PEN;
int color_r = 0;
int color_g = 0;
int color_b = 0;
int brush_size = 5;
bool filled = false;
int sides = 5;
int view_y = 0;
bool dragging = false;
int start_x = 0;
int start_y = 0;
int last_x = 0;
int last_y = 0;
bool show_help = true;
char message[200] = "";
double message_time = -10;
char prompt[200] = "";

void set_message(const char words[]) {
    strcpy(message, words);
    message_time = get_time();
}

void add_number(char words[], int number) {
    char digits[12];
    int count = 0;
    if (number == 0) {
        digits[0] = '0';
        count = 1;
    }

    while (number > 0) {
        digits[count] = '0' + number % 10;
        number = number / 10;
        count++;
    }

    int length = strlen(words);
    for (int i = count - 1; i >= 0; i--) {
        words[length] = digits[i];
        length++;
    }

    words[length] = '\0';
}

void save_undo() {
    copy_picture(canvas, history[history_next]);
    history_next = (history_next + 1) % UNDO_COUNT;
    if (history_count < UNDO_COUNT) {
        history_count++;
    }
}

void undo() {
    if (history_count == 0) {
        set_message("NOTHING TO UNDO");
        return;
    }

    history_next = (history_next + UNDO_COUNT - 1) % UNDO_COUNT;
    history_count--;
    copy_picture(history[history_next], canvas);
    set_message("UNDONE");
}

bool is_shape_tool(int t) {
    return t == LINE || t == RECT || t == CIRCLE || t == TRIANGLE || t == ARC || t == SHAPE;
}

bool inside_box(int x, int y, int left, int top, int width, int height) {
    return x >= left && x < left + width && y >= top && y < top + height;
}

void draw_button(Picture& img, int x, int y, int width, int height, const char label[], bool selected) {
    int text_x = x + (width - text_width(label, 2)) / 2;
    int text_y = y + (height - 14) / 2;
    if (selected) {
        fill_rect(img, x, y, x + width - 1, y + height - 1, 40, 90, 200);
        text(img, text_x, text_y, label, 2, 255, 255, 255);
    } else {
        fill_rect(img, x, y, x + width - 1, y + height - 1, 250, 250, 250);
        text(img, text_x, text_y, label, 2, 30, 30, 30);
    }

    rectangle(img, x, y, x + width - 1, y + height - 1, 1, false, 90, 90, 90);
}

void draw_info() {
    char info[200] = "TOOL: ";
    strcat(info, tool_names[tool]);
    if (tool == SHAPE) {
        strcat(info, "  SIDES: ");
        add_number(info, sides);
    }

    strcat(info, "  ");
    add_number(info, canvas.W);
    strcat(info, " X ");
    add_number(info, canvas.H);
    if (canvas.H > VIEW_H) {
        strcat(info, "  UP/DOWN: ROW ");
        add_number(info, view_y);
    }

    text(screen, 8, 80, info, 2, 30, 30, 30);
    text(screen, screen.W - text_width("H = HELP", 2) - 8, 80, "H = HELP", 2, 40, 90, 200);
}

void draw_panel() {
    fill_rect(screen, 0, 0, screen.W - 1, PANEL_H - 1, 225, 225, 225);
    fill_rect(screen, 0, PANEL_H - 2, screen.W - 1, PANEL_H - 1, 90, 90, 90);
    for (int i = 0; i < TOOL_COUNT; i++) {
        draw_button(screen, 6 + i * 72, 6, 66, 30, tool_names[i], tool == i);
    }

    for (int i = 0; i < COLOR_COUNT; i++) {
        int x = 6 + i * 28;
        bool chosen = palette[i][0] == color_r && palette[i][1] == color_g && palette[i][2] == color_b;
        fill_rect(screen, x, 44, x + 23, 67, palette[i][0], palette[i][1], palette[i][2]);
        if (chosen) {
            rectangle(screen, x - 2, 42, x + 25, 69, 2, false, 40, 90, 200);
        } else {
            rectangle(screen, x, 44, x + 23, 67, 1, false, 90, 90, 90);
        }
    }

    fill_rect(screen, 406, 42, 446, 71, color_r, color_g, color_b);
    rectangle(screen, 406, 42, 446, 71, 2, false, 30, 30, 30);

    for (int i = 0; i < SIZE_COUNT; i++) {
        int x = 470 + i * 34;
        if (brush_size == sizes[i]) {
            fill_rect(screen, x, 42, x + 29, 71, 170, 200, 255);
            rectangle(screen, x, 42, x + 29, 71, 2, false, 40, 90, 200);
        } else {
            fill_rect(screen, x, 42, x + 29, 71, 250, 250, 250);
            rectangle(screen, x, 42, x + 29, 71, 1, false, 90, 90, 90);
        }

        dot(screen, x + 15, 57, sizes[i], 30, 30, 30);
    }

    if (filled) {
        draw_button(screen, 686, 42, 106, 30, "FILLED", true);
    } else {
        draw_button(screen, 686, 42, 106, 30, "OUTLINE", false);
    }

    if (prompt[0] != '\0') {
        int skip = 0;
        while (text_width(&prompt[skip], 2) > screen.W - 16) {
            skip++;
        }

        fill_rect(screen, 0, 76, screen.W - 1, 96, 255, 235, 120);
        text(screen, 8, 80, &prompt[skip], 2, 0, 0, 0);
    } else if (get_time() - message_time < 4) {
        text(screen, 8, 80, message, 2, 160, 0, 0);
    } else {
        draw_info();
    }
}

void draw_help() {
    int width = 0;
    for (int i = 0; i < HELP_COUNT; i++) {
        if (text_width(help_lines[i], 2) > width) {
            width = text_width(help_lines[i], 2);
        }
    }

    int left = 20;
    int top = PANEL_H + 15;
    int right = left + width + 40;
    int bottom = top + HELP_COUNT * 24 + 30;
    fill_rect(screen, left, top, right, bottom, 40, 40, 50);
    rectangle(screen, left, top, right, bottom, 3, false, 255, 220, 0);

    for (int i = 0; i < HELP_COUNT; i++) {
        if (i == 0) {
            text(screen, left + 20, top + 18, help_lines[i], 2, 255, 220, 0);
        } else {
            text(screen, left + 20, top + 18 + i * 24, help_lines[i], 2, 255, 255, 255);
        }
    }
}

void build_screen() {
    screen.W = canvas.W;
    if (screen.W < SCREEN_MIN_W) {
        screen.W = SCREEN_MIN_W;
    }

    int shown = canvas.H;
    if (shown > VIEW_H) {
        shown = VIEW_H;
    }

    if (view_y > canvas.H - shown) {
        view_y = canvas.H - shown;
    }

    if (view_y < 0) {
        view_y = 0;
    }

    screen.H = PANEL_H + shown;
    if (shown < MIN_VIEW_H) {
        screen.H = PANEL_H + MIN_VIEW_H;
    }

    fill_rect(screen, 0, PANEL_H, screen.W - 1, screen.H - 1, 110, 110, 110);
    for (int y = 0; y < shown; y++) {
        for (int x = 0; x < work.W; x++) {
            for (int c = 0; c < 3; c++) {
                screen.pic[y + PANEL_H][x][c] = work.pic[y + view_y][x][c];
            }
        }
    }

    draw_panel();
    if (show_help) {
        draw_help();
    }
}

int read_number(const char question[]) {
    char digits[10] = "";
    int count = 0;
    copy_picture(canvas, work);
    strcpy(prompt, question);
    strcat(prompt, "_");
    build_screen();
    while (display(screen, 60)) {
        for (int key = '0'; key <= '9'; key++) {
            bool typed = is_key_pressed(key) || is_key_pressed(key - '0' + 320);
            if (typed && count < 4) {
                digits[count] = key;
                count++;
                digits[count] = '\0';
            }
        }

        if (is_key_pressed(259) && count > 0) {
            count--;
            digits[count] = '\0';
        }

        if (is_key_pressed(256)) {
            prompt[0] = '\0';
            set_message("CANCELLED");
            return -1;
        }

        if ((is_key_pressed(257) || is_key_pressed(335)) && count > 0) {
            int number = 0;
            for (int i = 0; i < count; i++) {
                number = number * 10 + (digits[i] - '0');
            }

            prompt[0] = '\0';
            return number;
        }

        strcpy(prompt, question);
        strcat(prompt, digits);
        strcat(prompt, "_");
        build_screen();
    }

    prompt[0] = '\0';
    return -1;
}

char key_to_char(int key, bool shift) {
    if (key >= 'A' && key <= 'Z') {
        if (shift) {
            return key;
        }

        return key + 32;
    }

    if (key >= '0' && key <= '9') {
        if (shift && key == '1') {
            return '!';
        }

        if (shift && key == '5') {
            return '%';
        }

        if (shift && key == '9') {
            return '(';
        }

        if (shift && key == '0') {
            return ')';
        }

        return key;
    }

    if (key >= 320 && key <= 329) {
        return '0' + (key - 320);
    }

    if (key == 32) {
        return ' ';
    }

    if (key == 39) {
        return '\'';
    }

    if (key == 44) {
        if (shift) {
            return '<';
        }

        return ',';
    }

    if (key == 45) {
        if (shift) {
            return '_';
        }

        return '-';
    }

    if (key == 46) {
        if (shift) {
            return '>';
        }

        return '.';
    }

    if (key == 47) {
        if (shift) {
            return '?';
        }

        return '/';
    }

    if (key == 59) {
        if (shift) {
            return ':';
        }

        return ';';
    }

    if (key == 61) {
        if (shift) {
            return '+';
        }

        return '=';
    }

    if (key == 92) {
        return '\\';
    }

    return 0;
}

bool read_text(const char question[], char answer[]) {
    char typed[100] = "";

    int count = 0;
    copy_picture(canvas, work);
    strcpy(prompt, question);
    strcat(prompt, "_");
    build_screen();
    while (display(screen, 60)) {
        bool shift = is_key_down(340) || is_key_down(344);
        for (int key = 32; key <= 329; key++) {
            if (is_key_pressed(key) && count < 60) {
                char c = key_to_char(key, shift);

                if (c != 0) {
                    typed[count] = c;
                    count++;
                    typed[count] = '\0';
                }
            }
        }

        if (is_key_pressed(259) && count > 0) {
            count--;
            typed[count] = '\0';
        }

        if (is_key_pressed(256)) {
            prompt[0] = '\0';
            set_message("CANCELLED");
            return false;
        }

        if ((is_key_pressed(257) || is_key_pressed(335)) && count > 0) {
            strcpy(answer, typed);
            prompt[0] = '\0';
            return true;
        }

        strcpy(prompt, question);
        strcat(prompt, typed);
        strcat(prompt, "_");
        build_screen();
    }

    prompt[0] = '\0';

    return false;
}

void add_bmp_ending(char name[]) {
    int length = strlen(name);
    bool has_ending = false;
    if (length >= 4) {
        bool dot_ok = name[length - 4] == '.';
        bool b_ok = name[length - 3] == 'b' || name[length - 3] == 'B';
        bool m_ok = name[length - 2] == 'm' || name[length - 2] == 'M';
        bool p_ok = name[length - 1] == 'p' || name[length - 1] == 'P';
        has_ending = dot_ok && b_ok && m_ok && p_ok;
    }

    if (!has_ending) {
        strcat(name, ".bmp");
    }
}

bool ask_yes_no(const char question[]) {
    copy_picture(canvas, work);
    strcpy(prompt, question);
    strcat(prompt, " (Y/N)");
    build_screen();
    while (display(screen, 60)) {
        if (is_key_pressed('Y')) {
            prompt[0] = '\0';
            return true;
        }

        if (is_key_pressed('N') || is_key_pressed(256)) {
            prompt[0] = '\0';
            set_message("CANCELLED");
            return false;
        }

        build_screen();
    }

    prompt[0] = '\0';
    return false;
}

void open_file() {
    char name[120] = "";
    if (!read_text("OPEN FILE: ", name)) {
        return;
    }

    add_bmp_ending(name);
    int file_w = 0;
    int file_h = 0;
    if (!load_bmp(work, name, MAX_W, MAX_H, file_w, file_h)) {
        set_message("COULD NOT OPEN (MISSING, DAMAGED OR NOT 24-BIT)");
        return;
    }

    save_undo();
    copy_picture(work, canvas);
    char words[200] = "";
    if (file_w != canvas.W || file_h != canvas.H) {
        strcat(words, "SHRUNK FROM ");
        add_number(words, file_w);
        strcat(words, " X ");
        add_number(words, file_h);
        strcat(words, ". SAVE WITH A NEW NAME");
    } else {
        strcat(words, "OPENED ");
        strcat(words, name);
    }

    set_message(words);
}

void save_file() {
    char name[120] = "";
    if (!read_text("SAVE AS: ", name)) {
        return;
    }

    add_bmp_ending(name);
    if (file_exists(name)) {
        char question[200] = "REPLACE ";
        strcat(question, name);
        strcat(question, "?");
        if (!ask_yes_no(question)) {
            return;
        }
    }

    if (save_bmp(canvas, name)) {
        char words[200] = "SAVED ";
        strcat(words, name);
        set_message(words);
    } else {
        set_message("COULD NOT SAVE THE FILE");
    }
}

void clear_canvas() {
    if (!ask_yes_no("CLEAR THE WHOLE CANVAS?")) {
        return;
    }

    save_undo();
    fill_picture(canvas, 255, 255, 255);
    set_message("CLEARED");
}

void new_canvas() {
    int width = read_number("NEW WIDTH (10-1000): ");
    if (width < 0) {
        return;
    }

    int height = read_number("NEW HEIGHT (10-1000): ");
    if (height < 0) {
        return;
    }

    if (width < 10 || width > MAX_W || height < 10 || height > MAX_H) {
        set_message("SIZE NOT ALLOWED");
        return;
    }

    save_undo();
    canvas.W = width;
    canvas.H = height;
    fill_picture(canvas, 255, 255, 255);
    set_message("NEW CANVAS");
}

void do_scale() {
    int percent = read_number("SCALE PERCENT (10-400): ");
    if (percent < 0) {
        return;
    }

    int new_w = canvas.W * percent / 100;
    int new_h = canvas.H * percent / 100;
    if (percent < 10 || percent > 400 || new_w < 1 || new_h < 1 || new_w > MAX_W || new_h > MAX_H) {
        set_message("THAT SIZE DOES NOT FIT");
        return;
    }

    save_undo();
    scale(canvas, percent);
    set_message("SCALED");
}

void do_stretch() {
    int width = read_number("STRETCH TO WIDTH (10-1000): ");
    if (width < 0) {
        return;
    }

    int height = read_number("STRETCH TO HEIGHT (10-1000): ");
    if (height < 0) {
        return;
    }

    if (width < 10 || width > MAX_W || height < 10 || height > MAX_H) {
        set_message("SIZE NOT ALLOWED");
        return;
    }

    save_undo();
    stretch(canvas, width, height);
    set_message("STRETCHED");
}

void do_grey() {
    save_undo();
    grey(canvas);
    set_message("GREY");
}

void do_red() {
    save_undo();
    red(canvas);
    set_message("RED");
}

void do_tint() {
    int percent = read_number("TINT STRENGTH WITH CURRENT COLOUR (0-100): ");
    if (percent < 0) {
        return;
    }

    if (percent > 100) {
        set_message("TINT MUST BE 0 TO 100");
        return;
    }

    save_undo();
    tint(canvas, color_r, color_g, color_b, percent);
    set_message("TINTED");
}

void do_border() {
    int thickness = read_number("BORDER THICKNESS: ");
    if (thickness < 0) {
        return;
    }

    int smallest = canvas.W;
    if (canvas.H < smallest) {
        smallest = canvas.H;
    }

    int limit = (smallest - 1) / 2;
    if (thickness < 1 || thickness > limit) {
        char words[200] = "BORDER MUST BE 1 TO ";
        add_number(words, limit);
        set_message(words);
        return;
    }

    save_undo();
    border(canvas, thickness, color_r, color_g, color_b);
    set_message("BORDER ADDED");
}

void do_frame() {
    int thickness = read_number("FRAME THICKNESS: ");
    if (thickness < 0) {
        return;
    }

    if (thickness == 0) {
        set_message("FRAME MUST BE AT LEAST 1");
        return;
    }

    if (canvas.W + thickness * 2 > MAX_W || canvas.H + thickness * 2 > MAX_H) {
        set_message("FRAME TOO BIG FOR THIS PICTURE");
        return;
    }

    save_undo();
    frame(canvas, thickness, color_r, color_g, color_b);
    set_message("FRAME ADDED");
}

void do_mirror() {
    save_undo();
    mirror(canvas);
    set_message("MIRRORED");
}

void do_flip() {
    save_undo();
    flip_vertical(canvas);
    set_message("FLIPPED VERTICALLY");
}

void do_rotate() {
    save_undo();
    rotate_90(canvas);
    set_message("ROTATED 90 DEGREES");
}

void pick_color(int x, int y) {
    color_r = canvas.pic[y][x][0];
    color_g = canvas.pic[y][x][1];
    color_b = canvas.pic[y][x][2];
    set_message("COLOUR PICKED");
}

void choose_tool(int new_tool) {
    if (new_tool == PICK && tool != PICK) {
        previous_tool = tool;
    }

    tool = new_tool;
    if (tool == SHAPE) {
        int number = read_number("NUMBER OF SIDES (3-12): ");
        if (number >= 3 && number <= 12) {
            sides = number;
            set_message("SIDES CHANGED");
        } else if (number >= 0) {
            char words[200] = "SIDES MUST BE 3 TO 12. STILL USING ";
            add_number(words, sides);
            set_message(words);
        }
    }
}

void click_panel(int x, int y) {
    for (int i = 0; i < TOOL_COUNT; i++) {
        if (inside_box(x, y, 6 + i * 72, 6, 66, 30)) {
            choose_tool(i);
        }
    }

    for (int i = 0; i < COLOR_COUNT; i++) {
        if (inside_box(x, y, 6 + i * 28, 44, 24, 24)) {
            color_r = palette[i][0];
            color_g = palette[i][1];
            color_b = palette[i][2];
        }
    }

    for (int i = 0; i < SIZE_COUNT; i++) {
        if (inside_box(x, y, 470 + i * 34, 42, 30, 30)) {
            brush_size = sizes[i];
        }
    }

    if (inside_box(x, y, 686, 42, 106, 30)) {
        filled = !filled;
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

void draw_selection(Picture& img, int x1, int y1, int x2, int y2) {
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

    for (int x = x1; x <= x2; x++) {
        if ((x / 4) % 2 == 0) {
            set_pixel(img, x, y1, 0, 0, 0);
            set_pixel(img, x, y2, 0, 0, 0);
        } else {
            set_pixel(img, x, y1, 255, 255, 255);
            set_pixel(img, x, y2, 255, 255, 255);
        }
    }

    for (int y = y1; y <= y2; y++) {
        if ((y / 4) % 2 == 0) {
            set_pixel(img, x1, y, 0, 0, 0);
            set_pixel(img, x2, y, 0, 0, 0);
        } else {
            set_pixel(img, x1, y, 255, 255, 255);
            set_pixel(img, x2, y, 255, 255, 255);
        }
    }
}

void start_tool(int x, int y) {
    if (tool == PICK) {
        pick_color(x, y);
        tool = previous_tool;
        return;
    }

    if (tool == TEXT) {
        char words[120] = "";
        if (read_text("TYPE TEXT: ", words)) {
            save_undo();
            text(canvas, x, y, words, brush_size / 4 + 1, color_r, color_g, color_b);
        }

        return;
    }

    dragging = true;
    start_x = x;
    start_y = y;
    last_x = x;
    last_y = y;
    if (tool == PEN) {
        save_undo();
        dot(canvas, x, y, brush_size, color_r, color_g, color_b);
    }

    if (tool == ERASER) {
        save_undo();
        dot(canvas, x, y, brush_size, 255, 255, 255);
    }
}

void finish_tool(int x, int y) {
    dragging = false;
    if (is_shape_tool(tool)) {
        save_undo();
        draw_tool_shape(canvas, start_x, start_y, x, y);
    }

    if (tool == CROP) {
        bool wide = x - start_x > 2 || start_x - x > 2;
        bool tall = y - start_y > 2 || start_y - y > 2;
        if (wide && tall) {
            save_undo();
            crop(canvas, start_x, start_y, x, y);
            set_message("CROPPED");
        }
    }
}

void handle_keys() {
    if (is_key_pressed(256)) {
            if (is_key_pressed(256)) {
        if (dragging && (tool == PEN || tool == ERASER)) {
            undo();
        }

        dragging = false;
        show_help = false;
        
    } else if (dragging) {
        return;
    } else if (is_key_pressed('H')) {
        show_help = !show_help;
    } else if (is_key_pressed('L')) {
        open_file();
    } else if (is_key_pressed('S')) {
        save_file();
    } else if (is_key_pressed('C')) {
        clear_canvas();
    } else if (is_key_pressed('Z')) {
        undo();
    } else if (is_key_pressed('N')) {
        new_canvas();
    } else if (is_key_pressed('K')) {
        do_scale();
    } else if (is_key_pressed('W')) {
        do_stretch();
    } else if (is_key_pressed('G')) {
        do_grey();
    } else if (is_key_pressed('R')) {
        do_red();
    } else if (is_key_pressed('T')) {
        do_tint();
    } else if (is_key_pressed('B')) {
        do_border();
    } else if (is_key_pressed('F')) {
        do_frame();
    } else if (is_key_pressed('M')) {
        do_mirror();
    } else if (is_key_pressed('V')) {
        do_flip();
    } else if (is_key_pressed('O')) {
        do_rotate();
    }
}

void handle_scroll() {
    if (is_key_down(264)) {
        view_y = view_y + 12;
    }

    if (is_key_down(265)) {
        view_y = view_y - 12;
    }

    if (view_y > canvas.H - VIEW_H) {
        view_y = canvas.H - VIEW_H;
    }

    if (view_y < 0) {
        view_y = 0;
    }
}

void handle_mouse() {
    Position mouse = get_mouse_pos();
    int x = mouse.x;
    int y = mouse.y - PANEL_H + view_y;
    bool inside = x >= 0 && x < canvas.W && y >= 0 && y < canvas.H;

    if (is_mouse_right_pressed() && inside && !dragging) {
        pick_color(x, y);
    }

    if (is_mouse_left_pressed()) {
        if (mouse.y >= 0 && mouse.y < PANEL_H) {
            click_panel(mouse.x, mouse.y);
        } else if (show_help) {
            show_help = false;
        } else if (inside) {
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
    int y = mouse.y - PANEL_H + view_y;
    bool inside = x >= 0 && x < canvas.W && y >= 0 && y < canvas.H;
    if (dragging && is_shape_tool(tool)) {
        draw_tool_shape(work, start_x, start_y, x, y);
    }

    if (dragging && tool == CROP) {
        draw_selection(work, start_x, start_y, x, y);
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
    build_screen();

    while (display(screen, 60)) {
        handle_keys();
        handle_scroll();
        handle_mouse();
        copy_picture(canvas, work);
        draw_preview();
        build_screen();
    }

    return 0;
}
