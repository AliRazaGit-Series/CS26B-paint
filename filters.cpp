//-----name : Ali Raza-----------
//-----Roll# : BSCS26110---------
#include "picture.h"

void grey(Picture& img) {
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            int avg = (img.pic[y][x][0] + img.pic[y][x][1] + img.pic[y][x][2]) / 3;
            img.pic[y][x][0] = avg;
            img.pic[y][x][1] = avg;
            img.pic[y][x][2] = avg;
            x++;
        }
        y++;
    }
}

void red(Picture& img) {
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            img.pic[y][x][1] = 0;   // remove green
            img.pic[y][x][2] = 0;   // remove blue
            x++;
        }
        y++;
    }
}

// Blend every pixel toward the colour (tr,tg,tb) by 'percent' (0-100)
void tint(Picture& img, int tr, int tg, int tb, int percent) {
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            img.pic[y][x][0] = (img.pic[y][x][0] * (100 - percent) + tr * percent) / 100;
            img.pic[y][x][1] = (img.pic[y][x][1] * (100 - percent) + tg * percent) / 100;
            img.pic[y][x][2] = (img.pic[y][x][2] * (100 - percent) + tb * percent) / 100;
            x++;
        }
        y++;
    }
}

// horizontal = true: flip left-right, false: flip top-bottom
void mirror(Picture& img, bool horizontal) {
    if (horizontal) {
        int y = 0;
        while (y < img.H) {
            int x = 0;
            while (x < img.W / 2) {
                int c = 0;
                while (c < 3) {
                    unsigned char temp = img.pic[y][x][c];
                    img.pic[y][x][c] = img.pic[y][img.W - 1 - x][c];
                    img.pic[y][img.W - 1 - x][c] = temp;
                    c++;
                }
                x++;
            }
            y++;
        }
    } else {
        int y = 0;
        while (y < img.H / 2) {
            int x = 0;
            while (x < img.W) {
                int c = 0;
                while (c < 3) {
                    unsigned char temp = img.pic[y][x][c];
                    img.pic[y][x][c] = img.pic[img.H - 1 - y][x][c];
                    img.pic[img.H - 1 - y][x][c] = temp;
                    c++;
                }
                x++;
            }
            y++;
        }
    }
}