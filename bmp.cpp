//-----name : Ali Raza-----------
//-----Roll# : BSCS26110---------
#include "picture.h"
#include <iostream>
#include <fstream>

using namespace std;

bool load_bmp(Picture& img, const char* filename) {
    ifstream fin(filename, ios::binary);
    if (!fin) { 
        cout << "Error: Cannot open the file! " << filename << endl;
         return false;
         }

    unsigned char header[54];
    fin.read((char*)header, 54);
    if (header[0] != 'B' || header[1] != 'M'){
        return false;
    }

    int offset = *(int*)&header[10];
    int width = *(int*)&header[18];
    int height = *(int*)&header[22];
    int bits = *(short*)&header[28];

    bool topDown = (height < 0);
    if (topDown){
    height = -height;
    } 
    if (bits != 24 || width  <= 0 || height <= 0 || width > 1000 || height > 1000){
 return false;
    }
    
    fin.seekg(offset, ios::beg);
    int rowSize = ((width * 3 + 3) / 4) * 4;
    unsigned char row[3004];

    int r = 0;                                       // r is the row index
    while (r < height) {
        fin.read((char*)row, rowSize);
        int y;
        if(topDown){
            y = r;
        }
        else{
            y = height - 1 - r;
        }
        int x = 0;
        while (x < width) {
            img.pic[y][x][0] = row[x * 3 + 2];
            img.pic[y][x][1] = row[x * 3 + 1];
            img.pic[y][x][2] = row[x * 3];
            x++;
        }
        r++;
    }
    img.W = width;
    img.H = height;
    return true;
}