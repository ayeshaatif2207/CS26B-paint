//BSCS25110 Ayesha Atif

#include "picture.h"
#include <fstream>
using namespace std;

Picture loaded;

long long read_bytes(ifstream& file, int count) {
    long long value = 0;
    long long place = 1;

    for (int i = 0; i < count; i++) {
        int byte = file.get();
        if (byte < 0) {
            byte = 0;
        }

        value = value + byte * place;
        place = place * 256;
    }

    return value;
}

void write_bytes(ofstream& file, long long value, int count) {
    for (int i = 0; i < count; i++) {
        file.put((char)(value % 256));
        value = value / 256;
    }
}

bool load_bmp(Picture& img, const char filename[], int max_w, int max_h, int& file_w, int& file_h) {
    ifstream file(filename, ios::binary);
    if (!file) {
        return false;
    }

    int letter_b = file.get();
    int letter_m = file.get();
    if (letter_b != 'B' || letter_m != 'M') {
        return false;
    }

    read_bytes(file, 4);
    read_bytes(file, 4);
    long long data_start = read_bytes(file, 4);
    read_bytes(file, 4);
    long long width = read_bytes(file, 4);
    long long height = read_bytes(file, 4);
    read_bytes(file, 2);
    long long bits = read_bytes(file, 2);
    long long compression = read_bytes(file, 4);
    if (bits != 24 || compression != 0) {
        return false;
    }

    bool top_down = false;
    if (height >= 2147483648LL) {
        height = 4294967296LL - height;
        top_down = true;
    }

    if (width <= 0 || height <= 0 || width > 20000 || height > 20000) {
        return false;
    }

    int w = (int)width;
    int h = (int)height;

    int new_w = w;
    int new_h = h;
    if (new_w > max_w) {
        new_w = max_w;
        new_h = h * max_w / w;
    }

    if (new_h > max_h) {
        new_h = max_h;
        new_w = w * max_h / h;
    }

    if (new_w < 1) {
        new_w = 1;
    }

    if (new_h < 1) {
        new_h = 1;
    }

    int padding = (4 - (w * 3) % 4) % 4;
    file.seekg(data_start);
    for (int row = 0; row < h; row++) {
        int y = h - 1 - row;
        if (top_down) {
            y = row;
        }

        int new_y = y * new_h / h;
        for (int x = 0; x < w; x++) {
            int b = file.get();
            int g = file.get();
            int r = file.get();
            int new_x = x * new_w / w;
            loaded.pic[new_y][new_x][0] = r;
            loaded.pic[new_y][new_x][1] = g;
            loaded.pic[new_y][new_x][2] = b;
        }

        if (!file) {
            return false;
        }

        for (int p = 0; p < padding; p++) {
            file.get();
        }
    }

    loaded.W = new_w;
    loaded.H = new_h;
    copy_picture(loaded, img);
    file_w = w;
    file_h = h;
    return true;
}

bool save_bmp(Picture& img, const char filename[]) {
    ofstream file(filename, ios::binary);
    if (!file) {
        return false;
    }

    int padding = (4 - (img.W * 3) % 4) % 4;

    int data_size = (img.W * 3 + padding) * img.H;
    file.put('B');
    file.put('M');
    write_bytes(file, 54 + data_size, 4);
    write_bytes(file, 0, 4);
    write_bytes(file, 54, 4);
    write_bytes(file, 40, 4);
    write_bytes(file, img.W, 4);
    write_bytes(file, img.H, 4);
    write_bytes(file, 1, 2);
    write_bytes(file, 24, 2);
    write_bytes(file, 0, 4);
    write_bytes(file, data_size, 4);
    write_bytes(file, 2835, 4);
    write_bytes(file, 2835, 4);
    write_bytes(file, 0, 4);
    write_bytes(file, 0, 4);
    for (int y = img.H - 1; y >= 0; y--) {
        for (int x = 0; x < img.W; x++) {
            file.put((char)img.pic[y][x][2]);
            file.put((char)img.pic[y][x][1]);
            file.put((char)img.pic[y][x][0]);
        }

        for (int p = 0; p < padding; p++) {
            file.put(0);
        }
    }

    file.close();
    return !file.fail();
}

bool file_exists(const char filename[]) {
    ifstream file(filename);
    return file.is_open();
}
