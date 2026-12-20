//-----Name : Ali Raza-----------
//-----Roll# : BSCS26110---------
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

// Tells which side of the line a->b the point p is on
int edge(int ax, int ay, int bx, int by, int px, int py) {
    return (bx - ax) * (py - ay) - (by - ay) * (px - ax);
}

void triangle(Picture& img, int x1, int y1, int x2, int y2, int x3, int y3,
              int r, int g, int b, bool filled, int thick) {
    if (filled) {
        int minX = max(min(min(x1, x2), x3), 0);
        int maxX = min(max(max(x1, x2), x3), img.W - 1);
        int minY = max(min(min(y1, y2), y3), 0);
        int maxY = min(max(max(y1, y2), y3), img.H - 1);

        int y = minY;
        while (y <= maxY) {
            int x = minX;
            while (x <= maxX) {
                int e1 = edge(x1, y1, x2, y2, x, y);
                int e2 = edge(x2, y2, x3, y3, x, y);
                int e3 = edge(x3, y3, x1, y1, x, y);
                bool hasNeg = (e1 < 0) || (e2 < 0) || (e3 < 0);
                bool hasPos = (e1 > 0) || (e2 > 0) || (e3 > 0);
                if (!(hasNeg && hasPos)) put_pixel(img, x, y, r, g, b);
                x++;
            }
            y++;
        }
    } else {
        line(img, x1, y1, x2, y2, r, g, b, thick);
        line(img, x2, y2, x3, y3, r, g, b, thick);
        line(img, x3, y3, x1, y1, r, g, b, thick);
    }
}

// One function for all shapes, driven by a drag from (x1,y1) to (x2,y2)
// type: 1 = line, 2 = rectangle, 3 = circle, 4 = triangle
void shape(Picture& img, int type, int x1, int y1, int x2, int y2,
           int r, int g, int b, bool filled, int thick) {
    if (type == 1) {
        line(img, x1, y1, x2, y2, r, g, b, thick);
    } else if (type == 2) {
        rectangle(img, x1, y1, x2, y2, r, g, b, filled, thick);
    } else if (type == 3) {
        int dx = x2 - x1;
        int dy = y2 - y1;
        int radius = (int)sqrt((double)(dx * dx + dy * dy));
        circle(img, x1, y1, radius, r, g, b, filled, thick);   // start = centre
        } else if (type == 4) {
        int midx = (x1 + x2) / 2;
        triangle(img, midx, y1, x1, y2, x2, y2, r, g, b, filled, thick);
    } else if (type == 5) {
        // start point = centre, distance to the mouse = radius,
        // the arc sweeps from 0 degrees to the mouse's angle
        int dx = x2 - x1;
        int dy = y2 - y1;
        int radius = (int)sqrt((double)(dx * dx + dy * dy));
        int end_deg = (int)(atan2((double)(-dy), (double)dx) * 180.0 / 3.14159265);
        if (end_deg < 0) end_deg = end_deg + 360;
        arc(img, x1, y1, radius, 0, end_deg, r, g, b, thick);
    }
}

// Draws part of a circle outline. Angles are in degrees, measured
// counter-clockwise from the right: 0 = right, 90 = up, 180 = left.
void arc(Picture& img, int cx, int cy, int radius, int start_deg, int end_deg,
         int r, int g, int b, int thick) {
    // bring both angles into 0..359
    start_deg = start_deg % 360;
    if (start_deg < 0) start_deg = start_deg + 360;
    end_deg = end_deg % 360;
    if (end_deg < 0) end_deg = end_deg + 360;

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
            double d = sqrt((double)(dx * dx + dy * dy));
            if (fabs(d - radius) <= thick / 2.0) {          // pixel is on the circle line
                // angle of this pixel; -dy because screen y grows downward
                double ang = atan2((double)(-dy), (double)dx) * 180.0 / 3.14159265;
                if (ang < 0) ang = ang + 360.0;
                bool inside;
                if (start_deg <= end_deg) {
                    inside = (ang >= start_deg && ang <= end_deg);
                } else {
                    inside = (ang >= start_deg || ang <= end_deg);   // arc passes through 0
                }
                if (inside) put_pixel(img, x, y, r, g, b);
            }
            x++;
        }
        y++;
    }
}