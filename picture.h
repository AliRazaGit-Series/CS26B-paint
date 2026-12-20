// ----------Name: Ali Raza------------
// --------Roll# : BSCS26110-----------
#ifndef PICTURE_H
#define PICTURE_H

struct Picture {
    unsigned char pic[1000][1000][3];
    int W;
    int H;
};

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
bool load_bmp(Picture& img, const char* filename);
bool save_bmp(const Picture& img, const char* filename);
void grey(Picture& img);
void red(Picture& img);
void tint(Picture& img, int tr, int tg, int tb, int percent);
void mirror(Picture& img, bool horizontal);
void put_pixel(Picture& img, int x, int y, int r, int g, int b);
void dot(Picture& img, int x, int y, int r, int g, int b, int thick);
void line(Picture& img, int x1, int y1, int x2, int y2, int r, int g, int b, int thick);
void rectangle(Picture& img, int x1, int y1, int x2, int y2, int r, int g, int b, bool filled, int thick);
void circle(Picture& img, int cx, int cy, int radius, int r, int g, int b, bool filled, int thick);
void triangle(Picture& img, int x1, int y1, int x2, int y2, int x3, int y3, int r, int g, int b, bool filled, int thick);
void shape(Picture& img, int type, int x1, int y1, int x2, int y2, int r, int g, int b, bool filled, int thick);
void text(Picture& img, int x, int y, const char* str, int r, int g, int b, int scale);
int text_width(const char* str, int scale);
void arc(Picture& img, int cx, int cy, int radius, int start_deg, int end_deg, int r, int g, int b, int thick);
bool crop(Picture& img, int x1, int y1, int x2, int y2);
bool border(Picture& img, int size, int r, int g, int b);
void frame(Picture& img, int size, int r, int g, int b);
bool stretch(Picture& img, int newW, int newH);
bool scale(Picture& img, int percent);
int read_number(Picture& view, const char* prompt);
#endif // PICTURE_H