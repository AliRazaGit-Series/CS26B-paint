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