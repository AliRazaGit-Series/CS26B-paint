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

