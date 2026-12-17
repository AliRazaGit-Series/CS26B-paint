// ----------Name : Ali Raza------------
// ---------Roll# :BSCS26110----------
#include "picture.h"
#include "helper.h"
#include <iostream>
#include "shapes.cpp" 
using namespace std;

Picture img;        // the picture we are editing
Picture backup;     // state before the last change (for undo)
Picture redo_pic;   // state we undid from (for redo)
bool has_undo = false;
bool has_redo = false;

void save_undo() {
    backup = img;
    has_undo = true;
    has_redo = false;
}

int main() {
    if (!load_bmp(img, "test.bmp")) {
        img.W = 1000;
        img.H = 750;
        int y = 0;
        while (y < img.H) {
            int x = 0;
            while (x < img.W) {
                img.pic[y][x][0] = 255;
                img.pic[y][x][1] = 255;
                img.pic[y][x][2] = 255;
                x++;
            }
            y++;
        }
        cout << "No test.bmp found, using white canvas\n";
    }
    backup = img;

    cout << "Mouse: paint | S: save | U: undo | Y: redo | G: grey | R: red | T: tint | H/V: mirror | Q: quit\n";

    while (display(img, 60)) {
        // ---- KEY CONTROLS ----
        if (is_key_pressed('S')) {
            if (save_bmp(img, "output.bmp")) cout << "Saved output.bmp Successfullly!\n";
        }
        if (is_key_pressed('U') && has_undo) {
            redo_pic = img;
            img = backup;
            has_undo = false;
            has_redo = true;
            cout << "Undo\n";
        }
        if(is_key_pressed('Y') && has_redo){
            backup = img;
            img = redo_pic;
            has_redo = false;
            has_undo = true;
            cout << "Redo\n";
        }
        if (is_key_pressed('G')) {
            save_undo();
            grey(img);
            cout << "Grey\n";
        }
        if (is_key_pressed('R')) {
            save_undo();
            red(img);
            cout << "Red\n";
        }
        if (is_key_pressed('T')) {
            save_undo();
            tint(img, 255, 120, 0, 30);   // orange tint
            cout << "Tint\n";
        }
        if (is_key_pressed('H')) {
            save_undo();
            mirror(img, true);            // left-right
            cout << "Mirror horizontal\n";
        }
        if (is_key_pressed('V')) {
            save_undo();
            mirror(img, false);           // top-bottom
            cout << "Mirror vertical\n";
        }
        if (is_key_pressed('Q')) {
            close_display();
        }

        // ---- MOUSE PAINTING ----
        if (is_mouse_left_pressed()) {
            save_undo();
        }
        if (is_mouse_left_down()) {                    
            Position pos = get_mouse_pos();
            int dy = -2;
            while (dy <= 2) {
                int dx = -2;
                while (dx <= 2) {
                    int px = pos.x + dx;
                    int py = pos.y + dy;
                    if (px >= 0 && px < img.W && py >= 0 && py < img.H) {
                        img.pic[py][px][0] = 255;
                        img.pic[py][px][1] = 0;
                        img.pic[py][px][2] = 255;
                    }
                    dx++;
                }
                dy++;
            }
        }
    }   

    return 0;
}


/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ paint.cpp helper.cpp -o paint_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./paint_app.exe

Build and run on macOS:
g++ -std=c++17 paint.cpp helper.cpp -o paint_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./paint_app

Build and run on Linux:
g++ -std=c++17 -O2 paint.cpp helper.cpp -o paint_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./paint_app
*/