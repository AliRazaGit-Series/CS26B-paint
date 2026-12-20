// ----------Name : Ali Raza------------
// ---------Roll# :BSCS26110------------
#include "picture.h"
#include "helper.h"
#include <iostream>
#include <string>
#include <cstring>
using namespace std;

Picture img;        // the real picture (this is what gets saved)
Picture screen;     // what the window shows: toolbar + img
Picture backup;     // state before the last change (for undo)
Picture redo_pic;   // state we undid from (for redo)
Picture base;       // picture at the start of a drag (for live preview)
bool has_undo = false;
bool has_redo = false;

// ---------- toolbar layout ----------
const int TOOLBAR_H = 60;   // height of the toolbar in pixels
const int MIN_W = 560;      // the window is at least this wide so the buttons fit
const int BTN_H = 24;
const int ROW1_Y = 4;
const int ROW2_Y = 32;

// Tool numbers. The same numbers are used as button ids.
const int T_BRUSH = 1;
const int T_ERASER = 2;
const int T_LINE = 3;
const int T_RECT = 4;
const int T_CIRCLE = 5;
const int T_TRIANGLE = 6;
const int ID_FILL = 7;
const int ID_THINNER = 8;
const int ID_THICKER = 9;
const int ID_COLOR = 20;    // colour buttons are ids 20, 21, 22, ...

// ---------- current drawing settings ----------
int tool = T_BRUSH;
bool filled = false;
int thick = 3;
int cur_color = 0;
int colors[8][3] = {
    {0,0,0}, {255,255,255}, {220,0,0}, {0,160,0},
    {0,0,255}, {255,220,0}, {255,128,0}, {150,0,200}
};

// One clickable button
struct Button {
    int x, y, w, h;
    const char* label;
    int id;
};
Button buttons[30];
int btn_count = 0;
int size_label_x = 0, thick_num_x = 0, color_label_x = 0;

void save_undo() {
    backup = img;
    has_undo = true;
    has_redo = false;
}

void add_button(int x, int y, int w, const char* label, int id) {
    buttons[btn_count].x = x;
    buttons[btn_count].y = y;
    buttons[btn_count].w = w;
    buttons[btn_count].h = BTN_H;
    buttons[btn_count].label = label;
    buttons[btn_count].id = id;
    btn_count++;
}

// Work out where every button goes (called once at the start)
void build_toolbar() {
    const char* tool_labels[6] = { "BRUSH", "ERASER", "LINE", "RECT", "CIRCLE", "TRIANGLE" };

    // row 1: the six tools (ids 1..6)
    int x = 6;
    int i = 0;
    while (i < 6) {
        int w = text_width(tool_labels[i], 2) + 16;   // text width + padding
        add_button(x, ROW1_Y, w, tool_labels[i], i + 1);
        x = x + w + 6;
        i++;
    }

    // row 2: fill, size, colours
    x = 6;
    add_button(x, ROW2_Y, 62, "FILL", ID_FILL);
    x = x + 62 + 12;

    size_label_x = x;
    x = x + text_width("SIZE", 2) + 8;
    add_button(x, ROW2_Y, 28, "-", ID_THINNER);
    x = x + 28 + 6;
    thick_num_x = x;
    x = x + 30;
    add_button(x, ROW2_Y, 28, "+", ID_THICKER);
    x = x + 28 + 16;

    color_label_x = x;
    x = x + text_width("COLOR", 2) + 8;
    i = 0;
    while (i < 8) {
        add_button(x, ROW2_Y, 24, "", ID_COLOR + i);
        x = x + 24 + 6;
        i++;
    }
}

// Is this button currently selected?
bool is_active(int id) {
    if (id >= T_BRUSH && id <= T_TRIANGLE) return id == tool;
    if (id == ID_FILL) return filled;
    if (id >= ID_COLOR) return (id - ID_COLOR) == cur_color;
    return false;
}

void draw_toolbar() {
    int i = 0;
    while (i < btn_count) {
        Button b = buttons[i];
        bool active = is_active(b.id);

        // button colour
        int br, bg, bb;
        if (b.id >= ID_COLOR) {
            br = colors[b.id - ID_COLOR][0];     // colour swatch
            bg = colors[b.id - ID_COLOR][1];
            bb = colors[b.id - ID_COLOR][2];
        } else if (active) {
            br = 120; bg = 190; bb = 255;        // selected: light blue
        } else {
            br = 245; bg = 245; bb = 245;        // normal: light grey
        }
        rectangle(screen, b.x, b.y, b.x + b.w - 1, b.y + b.h - 1, br, bg, bb, true, 1);

        // border: thick magenta when selected, thin grey otherwise
        if (active) {
            rectangle(screen, b.x, b.y, b.x + b.w - 1, b.y + b.h - 1, 230, 0, 120, false, 3);
        } else {
            rectangle(screen, b.x, b.y, b.x + b.w - 1, b.y + b.h - 1, 90, 90, 90, false, 1);
        }

        // label, centred in the button
        if (b.label[0] != '\0') {
            int tw = text_width(b.label, 2);
            text(screen, b.x + (b.w - tw) / 2, b.y + (BTN_H - 14) / 2, b.label, 0, 0, 0, 2);
        }
        i++;
    }

    // plain text on row 2
    text(screen, size_label_x, ROW2_Y + 5, "SIZE", 0, 0, 0, 2);
    text(screen, thick_num_x, ROW2_Y + 5, to_string(thick).c_str(), 0, 0, 0, 2);
    text(screen, color_label_x, ROW2_Y + 5, "COLOR", 0, 0, 0, 2);
}

// Build the picture the window shows: toolbar on top, img underneath
void build_screen() {
    screen.W = img.W;
    if (screen.W < MIN_W) screen.W = MIN_W;
    screen.H = img.H + TOOLBAR_H;
    if (screen.H > 1000) screen.H = 1000;    // Picture holds at most 1000 rows

    int y = 0;
    while (y < screen.H) {
        if (y < TOOLBAR_H) {
            // toolbar rows: light grey background
            int x = 0;
            while (x < screen.W) {
                screen.pic[y][x][0] = 210;
                screen.pic[y][x][1] = 210;
                screen.pic[y][x][2] = 210;
                x++;
            }
        } else {
            int iy = y - TOOLBAR_H;                          // row inside img
            memcpy(screen.pic[y], img.pic[iy], img.W * 3);   // copy a whole row
            int x = img.W;                                   // dark strip to the right of img
            while (x < screen.W) {
                screen.pic[y][x][0] = 120;
                screen.pic[y][x][1] = 120;
                screen.pic[y][x][2] = 120;
                x++;
            }
        }
        y++;
    }
    draw_toolbar();
}

// A click landed on the toolbar at (mx, my): find the button and apply it
void handle_toolbar_click(int mx, int my) {
    int i = 0;
    while (i < btn_count) {
        Button b = buttons[i];
        if (mx >= b.x && mx < b.x + b.w && my >= b.y && my < b.y + b.h) {
            if (b.id >= T_BRUSH && b.id <= T_TRIANGLE) {
                tool = b.id;
            } else if (b.id == ID_FILL) {
                filled = !filled;
            } else if (b.id == ID_THINNER) {
                if (thick > 1) thick--;
            } else if (b.id == ID_THICKER) {
                if (thick < 30) thick++;
            } else if (b.id >= ID_COLOR) {
                cur_color = b.id - ID_COLOR;
            }
        }
        i++;
    }
}

int main() {
    if (!load_bmp(img, "test.bmp")) {
        img.W = 400;
        img.H = 300;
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

    build_toolbar();
    build_screen();   // must exist before the first display()

    cout << "Click the buttons at the top to choose tool, fill, size and colour.\n";
    cout << "Keys: S save | U undo | Y redo | G grey | R red | T tint | H/V mirror | Q quit\n";

    int start_x = 0, start_y = 0, prev_x = 0, prev_y = 0;
    bool drawing = false;

    while (display(screen, 60)) {
        // ---- KEY CONTROLS ----
        if (is_key_pressed('S')) {
            if (save_bmp(img, "output.bmp")) cout << "Saved output.bmp\n";
        }
        if (is_key_pressed('U') && has_undo) {
            redo_pic = img;
            img = backup;
            has_undo = false;
            has_redo = true;
            cout << "Undo\n";
        }
        if (is_key_pressed('Y') && has_redo) {
            backup = img;
            img = redo_pic;
            has_redo = false;
            has_undo = true;
            cout << "Redo\n";
        }
        if (is_key_pressed('G')) { 
            save_undo(); grey(img); 
            cout << "Grey\n"; }
        if (is_key_pressed('R')) {
             save_undo(); red(img); 
             cout << "Red\n"; }
        if (is_key_pressed('T')) { 
            save_undo(); tint(img, 255, 120, 0, 30);
             cout << "Tint\n"; }
        if (is_key_pressed('H')) { 
            save_undo(); mirror(img, true);
             cout << "Mirror horizontal\n"; }
        if (is_key_pressed('V')) { 
            save_undo(); mirror(img, false); 
            cout << "Mirror vertical\n"; }
        if (is_key_pressed('Q')){
         close_display();
        }
        

        // ---- MOUSE ----
        Position pos = get_mouse_pos();   // position in the SCREEN
        int mx = pos.x;                   // x on the canvas
        int my = pos.y - TOOLBAR_H;       // y on the canvas (toolbar is above it)

        if (is_mouse_left_pressed()) {
            if (pos.y < TOOLBAR_H) {
                handle_toolbar_click(pos.x, pos.y);       // clicked a button
            } else if (mx < img.W && my < img.H) {
                save_undo();                              // one undo step per stroke/shape
                base = img;                               // picture before this drag
                start_x = mx;  start_y = my;
                prev_x = mx;   prev_y = my;
                drawing = true;
            }
        }
        if (!is_mouse_left_down()) drawing = false;

        // pen colour and size (the eraser is a fat white pen)
        int cr = colors[cur_color][0];
        int cg = colors[cur_color][1];
        int cb = colors[cur_color][2];
        int pen = thick;
        if (tool == T_ERASER) {
            cr = 255;  cg = 255;  cb = 255;
            pen = thick * 3;
        }

        if (drawing) {
            if (tool == T_BRUSH || tool == T_ERASER) {
                // join the previous mouse position to the current one
                line(img, prev_x, prev_y, mx, my, cr, cg, cb, pen);
                prev_x = mx;
                prev_y = my;
            } else {
                // restore the picture, then draw the preview shape on top
                img = base;
                shape(img, tool - 2, start_x, start_y, mx, my, cr, cg, cb, filled, pen);
            }
        }

        build_screen();   // refresh what the window will show next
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