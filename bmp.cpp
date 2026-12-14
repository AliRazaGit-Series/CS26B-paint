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
    
    fin.seekg(offset, ios::beg);                // seekg is seek get
    int rowSize = ((width * 3 + 3) / 4) * 4;        // the total 
    unsigned char row[3004];

    int r = 0;                                       // r is the row index
    while (r < height) {
        fin.read((char*)row, rowSize);
        int y;
        if(topDown){
            y = r;
        }
        else{
            y = height - 1 - r;                   // invert the counting of image rows 
        }
        int x = 0;
        while (x < width) {
            img.pic[y][x][0] = row[x * 3 + 2];
            img.pic[y][x][1] = row[x * 3 + 1];
            img.pic[y][x][2] = row[x * 3];
            x++;
        }
        r++;

    img.W = width;
    img.H = height;
}
return true;
}
    bool save_bmp(const Picture& img, const char* filename) {
    ofstream fout(filename, ios::binary);
        if (!fout){
           return false;
         }

    int rowSize = ((img.W * 3 + 3) / 4) * 4; 
    int dataSize = rowSize * img.H;

    unsigned char header[54] = {0};
    header[0] = 'B';
    header[1] = 'M';
    *(int*)&header[2]  = 54 + dataSize;  // total size of the bmp image/file sits here....
    *(int*)&header[10] = 54;             // The  pixel data  of the bmp image starts here....
    *(int*)&header[14] = 40;             // size of the info header....(DIB)
    *(int*)&header[18] = img.W;
    *(int*)&header[22] = img.H;
    *(short*)&header[26] = 1;            // colour planes
    *(short*)&header[28] = 24;           // bits per pixel of the bmp image....
    *(int*)&header[34] = dataSize;            // Total size of the raw actual bytes(bmp image - 54 byte header(bmp info + DIB headers) )
    fout.write((char*)header, 54);

    unsigned char row[3004] = {0};       // A buffer array for storing atmost 1000 pixel + 4 pading bytes....
    int r = 0;
    while (r < img.H) {
        int y = img.H - 1 - r;           // bottom row goes first
        int x = 0;
        while (x < img.W) {
            row[x * 3]  = img.pic[y][x][2];  // Blue
            row[x * 3 + 1] = img.pic[y][x][1];  // Green
            row[x * 3 + 2] = img.pic[y][x][0];  // Red
            x++;
        }
        fout.write((char*)row, rowSize);
        r++;
    }
    return true;
}
