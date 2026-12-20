//-----Name : Ali Raza-----------
//-----Roll# : BSCS26110---------
#include "picture.h"

// Keep only the rectangle (x1,y1)-(x2,y2). The picture becomes that size.
bool crop(Picture& img, int x1, int y1, int x2, int y2) {
    if (x1 > x2) { int t = x1; x1 = x2; x2 = t; }
    if (y1 > y2) { int t = y1; y1 = y2; y2 = t; }
    if (x1 < 0) x1 = 0;
    if (y1 < 0) y1 = 0;
    if (x2 >= img.W) x2 = img.W - 1;
    if (y2 >= img.H) y2 = img.H - 1;

    int newW = x2 - x1 + 1;
    int newH = y2 - y1 + 1;
    if (newW < 2 || newH < 2) return false;   // nothing sensible to keep

    // copy the chosen area to the top-left corner of the same array
    int y = 0;
    while (y < newH) {
        int x = 0;
        while (x < newW) {
            img.pic[y][x][0] = img.pic[y1 + y][x1 + x][0];
            img.pic[y][x][1] = img.pic[y1 + y][x1 + x][1];
            img.pic[y][x][2] = img.pic[y1 + y][x1 + x][2];
            x++;
        }
        y++;
    }
    img.W = newW;
    img.H = newH;
    return true;
}

// Adds a solid border OUTSIDE the picture. The picture grows by 2*size in each direction.
bool border(Picture& img, int size, int r, int g, int b) {
    int newW = img.W + 2 * size;
    int newH = img.H + 2 * size;
    if (size < 1 || newW > 1000 || newH > 1000) return false;

    static Picture temp;    // static = global memory; a normal local would be 3 MB on the stack
    temp = img;             // keep a copy of the old picture

    img.W = newW;
    img.H = newH;

    // 1. fill everything with the border colour
    int y = 0;
    while (y < newH) {
        int x = 0;
        while (x < newW) {
            img.pic[y][x][0] = r;
            img.pic[y][x][1] = g;
            img.pic[y][x][2] = b;
            x++;
        }
        y++;
    }
    // 2. paste the old picture in the middle
    y = 0;
    while (y < temp.H) {
        int x = 0;
        while (x < temp.W) {
            img.pic[y + size][x + size][0] = temp.pic[y][x][0];
            img.pic[y + size][x + size][1] = temp.pic[y][x][1];
            img.pic[y + size][x + size][2] = temp.pic[y][x][2];
            x++;
        }
        y++;
    }
    return true;
}

// Draws a frame INSIDE the picture edges: a solid band, a small gap,
// then a thin line in the opposite colour. The picture keeps its size.
void frame(Picture& img, int size, int r, int g, int b) {
    int gap = 4;
    int line_w = 2;

    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            // e = distance from this pixel to the nearest edge
            int e = x;
            if (y < e) e = y;
            if (img.W - 1 - x < e) e = img.W - 1 - x;
            if (img.H - 1 - y < e) e = img.H - 1 - y;

            if (e < size) {
                img.pic[y][x][0] = r;
                img.pic[y][x][1] = g;
                img.pic[y][x][2] = b;
            } else if (e >= size + gap && e < size + gap + line_w) {
                img.pic[y][x][0] = 255 - r;
                img.pic[y][x][1] = 255 - g;
                img.pic[y][x][2] = 255 - b;
            }
            x++;
        }
        y++;
    }
}
// Resize the picture to exactly newW x newH. The shape can get distorted.
// Uses "nearest pixel": each new pixel copies the closest old pixel.
bool stretch(Picture& img, int newW, int newH) {
    if (newW < 1 || newH < 1 || newW > 1000 || newH > 1000) return false;

    static Picture temp;
    temp = img;                // copy of the old picture
    int oldW = temp.W;
    int oldH = temp.H;
    img.W = newW;
    img.H = newH;

    int y = 0;
    while (y < newH) {
        int sy = y * oldH / newH;          // which old row this new row copies
        int x = 0;
        while (x < newW) {
            int sx = x * oldW / newW;      // which old column this new column copies
            img.pic[y][x][0] = temp.pic[sy][sx][0];
            img.pic[y][x][1] = temp.pic[sy][sx][1];
            img.pic[y][x][2] = temp.pic[sy][sx][2];
            x++;
        }
        y++;
    }
    return true;
}

// Resize by a percentage, keeping the shape. 50 = half size, 200 = double.
bool scale(Picture& img, int percent) {
    if (percent < 1) return false;
    int newW = img.W * percent / 100;
    int newH = img.H * percent / 100;
    if (newW < 1) newW = 1;
    if (newH < 1) newH = 1;
    return stretch(img, newW, newH);
}