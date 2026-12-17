// Roll number: BSCS26110
#include "picture.h"
#include <cmath>
#include <algorithm>
using namespace std;

// Colour one pixel, but only if it is inside the picture
void put_pixel(Picture& img, int x, int y, int r, int g, int b) {
    if (x >= 0 && x < img.W && y >= 0 && y < img.H) {
        img.pic[y][x][0] = r; 
        img.pic[y][x][1] = g;
        img.pic[y][x][2] = b;
    }
}

// A square "dot" of size thick x thick centred on (x, y)
void dot(Picture& img, int x, int y, int r, int g, int b, int thick) {
    int half = thick / 2;
    int dy = -half;
    while (dy <= half) {
        int dx = -half;
        while (dx <= half) {
            put_pixel(img, x + dx, y + dy, r, g, b);
            dx++;
        }
        dy++;
    }
}

// line: walks from (x1,y1) to (x2,y2) one pixel at a time
void line(Picture& img, int x1, int y1, int x2, int y2, int r, int g, int b, int thick) {
    int dx = x2 - x1; 
     if (dx < 0){
       dx = -dx;
     } 
    int dy = y2 - y1;  
    if (dy < 0) {
        dy = -dy;
    }
     int sx;
     if(x1 < x2){
        sx = 1;
     } else{
     sx = -1;
    }
     int sy;
     if(y1 < y2){
       sy = 1;
    } else{
      sy = -1;
    }

    
    int err = dx - dy;

    while (true) {
        dot(img, x1, y1, r, g, b, thick);
        if (x1 == x2 && y1 == y2){
            break;
        } 
        int e2 = 2 * err;
        if (e2 > -dy){
            err -= dy;
            x1 += sx;
        } 
        if (e2 < dx)  { 
            err += dx; 
            y1 += sy; 
        }
    }
}

void rectangle(Picture& img, int x1, int y1, int x2, int y2, int r, int g, int b, bool filled, int thick) {
    // make sure (x1,y1) is the top-left and (x2,y2) the bottom-right
    if (x1 > x2) { int t = x1; x1 = x2; x2 = t; }
    if (y1 > y2) { int t = y1; y1 = y2; y2 = t; }

    if (filled) {
        // keep the loops inside the picture
        int yStart = y1;
        if (yStart < 0) yStart = 0;
        int yEnd = y2;
        if (yEnd >= img.H) yEnd = img.H - 1;
        int xStart = x1;
        if (xStart < 0) xStart = 0;
        int xEnd = x2;
        if (xEnd >= img.W) xEnd = img.W - 1;

        int y = yStart;
        while (y <= yEnd) {
            int x = xStart;
            while (x <= xEnd) {
                put_pixel(img, x, y, r, g, b);
                x++;
            }
            y++;
        }
    } else {
        line(img, x1, y1, x2, y1, r, g, b, thick);   // top
        line(img, x2, y1, x2, y2, r, g, b, thick);   // right
        line(img, x2, y2, x1, y2, r, g, b, thick);   // bottom
        line(img, x1, y2, x1, y1, r, g, b, thick);   // left
    }
}

// Colours every pixel whose distance from the centre matches the circle
void circle(Picture& img, int cx, int cy, int radius, int r, int g, int b, bool filled, int thick) {
    // only look at the square around the circle, clipped to the picture
    int reach = radius + thick;
    int top = cy - reach;
    if (top < 0) top = 0;
    int bottom = cy + reach;
    if (bottom >= img.H) bottom = img.H - 1;
    int left = cx - reach;
    if (left < 0) left = 0;
    int right = cx + reach;
    if (right >= img.W) right = img.W - 1;

    int y = top;
    while (y <= bottom) {
        int x = left;
        while (x <= right) {
            int dx = x - cx;
            int dy = y - cy;
            double d = sqrt((double)(dx * dx + dy * dy));   // Pythagoras
            bool inside;
            if (filled) {
                inside = (d <= radius);
            } else {
                inside = (fabs(d - radius) <= thick / 2.0);
            }
            if (inside) put_pixel(img, x, y, r, g, b);
            x++;
        }
        y++;
    }
}