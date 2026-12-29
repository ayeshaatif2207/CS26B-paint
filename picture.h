#ifndef PICTURE_H
#define PICTURE_H

struct Picture {
    unsigned char pic[1000][1000][3];
    int W;
    int H;
};

void set_pixel(Picture& img, int x, int y, int r, int g, int b);
void fill_picture(Picture& img, int r, int g, int b);
void copy_picture(Picture& from, Picture& to);
void dot(Picture& img, int x, int y, int size, int r, int g, int b);
void line(Picture& img, int x1, int y1, int x2, int y2, int size, int r, int g, int b);
void fill_rect(Picture& img, int x1, int y1, int x2, int y2, int r, int g, int b);
void rectangle(Picture& img, int x1, int y1, int x2, int y2, int size, bool filled, int r, int g, int b);
void circle(Picture& img, int cx, int cy, int radius, int size, bool filled, int r, int g, int b);
void triangle(Picture& img, int x1, int y1, int x2, int y2, int x3, int y3, int size, bool filled, int r, int g, int b);
void arc(Picture& img, int x1, int y1, int x2, int y2, int size, bool filled, int r, int g, int b);
void shape(Picture& img, int cx, int cy, int x2, int y2, int sides, int size, bool filled, int r, int g, int b);
void text(Picture& img, int x, int y, const char message[], int size, int r, int g, int b);
int text_width(const char message[], int size);
bool load_bmp(Picture& img, const char filename[], int max_w, int max_h, int& file_w, int& file_h);
bool save_bmp(Picture& img, const char filename[]);
bool file_exists(const char filename[]);
void stretch(Picture& img, int new_w, int new_h);
void scale(Picture& img, int percent);
void crop(Picture& img, int x1, int y1, int x2, int y2);
void tint(Picture& img, int r, int g, int b, int percent);
void grey(Picture& img);
void red(Picture& img);
void border(Picture& img, int thickness, int r, int g, int b);
void frame(Picture& img, int thickness, int r, int g, int b);
void mirror(Picture& img);
void flip_vertical(Picture& img);
void rotate_90(Picture& img);

// Required function names (students choose parameters)
/*

Must implement the following functions. Use your own judgement for deciding arguments and or return type

stretch
scale
crop
border
frame
mirror
text
shape
rectangle
circle
triangle
arc
line
read_number
tint
grey
red

*/
#endif // PICTURE_H