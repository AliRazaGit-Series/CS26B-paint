// Roll number: BSCS26110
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
const int TOOLBAR_H = 90;
const int MIN_W = 590;      // the window is at least this wide so the buttons fit
const int BTN_H = 24;
const int ROW1_Y = 4;
const int ROW2_Y = 32;
const int ROW3_Y = 60;

// Tool numbers. The same numbers are used as button ids.
const int T_BRUSH = 1;
const int T_ERASER = 2;
const int T_LINE = 3;
const int T_RECT = 4;
const int T_CIRCLE = 5;
const int T_TRIANGLE = 6;
const int T_ARC = 7;
const int T_CROP = 8;
const int T_TEXT = 9;
// Buttons that are not tools
const int ID_FILL = 10;
const int ID_THINNER = 11;
const int ID_THICKER = 12;
const int ID_BORDER = 13;
const int ID_FRAME = 14;
const int ID_SCALE = 15;
const int ID_STRETCH = 16;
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

// ---------- text tool state ----------
bool typing = false;
char typed[64];
int typed_len = 0;
int text_x = 0, text_y = 0;

struct Button {
    int x, y, w, h;
    const char* label;
    int id;
};
Button buttons[40];
int btn_count = 0;
int size_label_x = 0, thick_num_x = 0, color_label_x = 0;

void save_undo() {
    backup = img;
    has_undo = true;
    has_redo = false;
}

// Can a picture of this size be shown (toolbar takes TOOLBAR_H of the 1000 rows)?
bool fits(int w, int h) {
    if (w < 1 || h < 1) return false;
    if (w > 1000) return false;
    if (h > 1000 - TOOLBAR_H) return false;
    return true;
}

void add_char(char c) {
    if (typed_len < 60) {
        typed[typed_len] = c;
        typed_len++;
        typed[typed_len] = '\0';
    }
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
    const char* tool_labels[7] = { "BRUSH", "ERASER", "LINE", "RECT", "CIRCLE", "TRIANGLE", "ARC" };

    // row 1: the seven tools (ids 1..7)
    int x = 6;
    int i = 0;
    while (i < 7) {
        int w = text_width(tool_labels[i], 2) + 16;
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

    // row 3: crop, text, and one-click edits
    const char* row3_labels[6] = { "CROP", "TEXT", "BORDER", "FRAME", "SCALE", "STRETCH" };
    int row3_ids[6] = { T_CROP, T_TEXT, ID_BORDER, ID_FRAME, ID_SCALE, ID_STRETCH };
    x = 6;
    i = 0;
    while (i < 6) {
        int w = text_width(row3_labels[i], 2) + 16;
        add_button(x, ROW3_Y, w, row3_labels[i], row3_ids[i]);
        x = x + w + 6;
        i++;
    }
}

// Is this button currently selected?
bool is_active(int id) {
    if (id >= T_BRUSH && id <= T_TEXT) return id == tool;
    if (id == ID_FILL) return filled;
    if (id >= ID_COLOR) return (id - ID_COLOR) == cur_color;
    return false;
}

void draw_toolbar() {
    int i = 0;
    while (i < btn_count) {
        Button b = buttons[i];
        bool active = is_active(b.id);

        int br, bg, bb;
        if (b.id >= ID_COLOR) {
            br = colors[b.id - ID_COLOR][0];
            bg = colors[b.id - ID_COLOR][1];
            bb = colors[b.id - ID_COLOR][2];
        } else if (active) {
            br = 120; bg = 190; bb = 255;
        } else {
            br = 245; bg = 245; bb = 245;
        }
        rectangle(screen, b.x, b.y, b.x + b.w - 1, b.y + b.h - 1, br, bg, bb, true, 1);

        if (active) {
            rectangle(screen, b.x, b.y, b.x + b.w - 1, b.y + b.h - 1, 230, 0, 120, false, 3);
        } else {
            rectangle(screen, b.x, b.y, b.x + b.w - 1, b.y + b.h - 1, 90, 90, 90, false, 1);
        }

        if (b.label[0] != '\0') {
            int tw = text_width(b.label, 2);
            text(screen, b.x + (b.w - tw) / 2, b.y + (BTN_H - 14) / 2, b.label, 0, 0, 0, 2);
        }
        i++;
    }

    text(screen, size_label_x, ROW2_Y + 5, "SIZE", 0, 0, 0, 2);
    text(screen, thick_num_x, ROW2_Y + 5, to_string(thick).c_str(), 0, 0, 0, 2);
    text(screen, color_label_x, ROW2_Y + 5, "COLOR", 0, 0, 0, 2);
}

// Build the picture the window shows: toolbar on top, img underneath
void build_screen() {
    screen.W = img.W;
    if (screen.W < MIN_W) screen.W = MIN_W;
    screen.H = img.H + TOOLBAR_H;
    if (screen.H > 1000) screen.H = 1000;

    int y = 0;
    while (y < screen.H) {
        if (y < TOOLBAR_H) {
            int x = 0;
            while (x < screen.W) {
                screen.pic[y][x][0] = 210;
                screen.pic[y][x][1] = 210;
                screen.pic[y][x][2] = 210;
                x++;
            }
        } else {
            int iy = y - TOOLBAR_H;
            memcpy(screen.pic[y], img.pic[iy], img.W * 3);
            int x = img.W;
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
            typing = false;     // clicking the toolbar finishes any text being typed

            if (b.id >= T_BRUSH && b.id <= T_TEXT) {
                tool = b.id;
            } else if (b.id == ID_FILL) {
                filled = !filled;
            } else if (b.id == ID_THINNER) {
                if (thick > 1) thick--;
            } else if (b.id == ID_THICKER) {
                if (thick < 30) thick++;
            } else if (b.id == ID_BORDER) {
                int size = thick * 3;
                if (fits(img.W + 2 * size, img.H + 2 * size)) {
                    save_undo();
                    border(img, size, colors[cur_color][0], colors[cur_color][1], colors[cur_color][2]);
                    cout << "Border added\n";
                } else {
                    cout << "Border too big - lower SIZE\n";
                }
            } else if (b.id == ID_FRAME) {
                save_undo();
                frame(img, thick * 3, colors[cur_color][0], colors[cur_color][1], colors[cur_color][2]);
                cout << "Frame added\n";
            } else if (b.id == ID_SCALE) {
                int p = read_number(screen, "SCALE PERCENT:");
                if (p > 0) {
                    int nw = img.W * p / 100;
                    int nh = img.H * p / 100;
                    if (fits(nw, nh)) {
                        save_undo();
                        scale(img, p);
                        cout << "Scaled to " << img.W << " x " << img.H << "\n";
                    } else {
                        cout << "Result too big or too small\n";
                    }
                }
            } else if (b.id == ID_STRETCH) {
                int w = read_number(screen, "NEW WIDTH:");
                if (w > 0) {
                    int h = read_number(screen, "NEW HEIGHT:");
                    if (h > 0) {
                        if (fits(w, h)) {
                            save_undo();
                            stretch(img, w, h);
                            cout << "Stretched to " << img.W << " x " << img.H << "\n";
                        } else {
                            cout << "Size too big (max width 1000, height 910)\n";
                        }
                    }
                }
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
    typed[0] = '\0';

    build_toolbar();
    build_screen();   // must exist before the first display()

    cout << "Click the buttons at the top to choose tool, fill, size and colour.\n";
    cout << "Keys: S save | U undo | Y redo | G grey | R red | T tint | H/V mirror | Q quit\n";

    int start_x = 0, start_y = 0, prev_x = 0, prev_y = 0;
    bool drawing = false;

    while (display(screen, 60)) {
        // ---- mouse position and pen settings ----
        Position pos = get_mouse_pos();   // position in the SCREEN
        int mx = pos.x;                   // x on the canvas
        int my = pos.y - TOOLBAR_H;       // y on the canvas

        int cr = colors[cur_color][0];
        int cg = colors[cur_color][1];
        int cb = colors[cur_color][2];
        int pen = thick;
        if (tool == T_ERASER) {
            cr = 255;  cg = 255;  cb = 255;
            pen = thick * 3;
        }

        if (typing) {
            // ---- TYPING TEXT (command keys are switched off so letters can be typed) ----
            int k = 'A';
            while (k <= 'Z') {
                if (is_key_pressed(k)) add_char((char)k);
                k++;
            }
            k = '0';
            while (k <= '9') {
                if (is_key_pressed(k)) add_char((char)k);
                k++;
            }
            if (is_key_pressed(32)) add_char(' ');
            if (is_key_pressed(45)) add_char('-');
            if (is_key_pressed(46)) add_char('.');
            if (is_key_pressed(259) && typed_len > 0) {      // Backspace
                typed_len--;
                typed[typed_len] = '\0';
            }

            // show the text on the picture
            img = base;
            text(img, text_x, text_y, typed, cr, cg, cb, thick / 2 + 1);

            if (is_key_pressed(257)) {                       // Enter: keep the text
                typing = false;
                cout << "Text placed\n";
            }
            if (is_key_pressed(256)) {                       // Esc: throw it away
                img = base;
                typing = false;
                cout << "Text cancelled\n";
            }
        } else {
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
            if (is_key_pressed('G')) { save_undo(); grey(img); cout << "Grey\n"; }
            if (is_key_pressed('R')) { save_undo(); red(img); cout << "Red\n"; }
            if (is_key_pressed('T')) { save_undo(); tint(img, 255, 120, 0, 30); cout << "Tint\n"; }
            if (is_key_pressed('H')) { save_undo(); mirror(img, true); cout << "Mirror horizontal\n"; }
            if (is_key_pressed('V')) { save_undo(); mirror(img, false); cout << "Mirror vertical\n"; }
            if (is_key_pressed('Q')) close_display();
        }

        // ---- MOUSE ----
        if (is_mouse_left_pressed()) {
            if (pos.y < TOOLBAR_H) {
                handle_toolbar_click(pos.x, pos.y);
            } else if (mx < img.W && my < img.H) {
                if (tool == T_TEXT) {
                    // start a new piece of text at the click
                    save_undo();
                    base = img;
                    text_x = mx;
                    text_y = my;
                    typed_len = 0;
                    typed[0] = '\0';
                    typing = true;
                    cout << "Type your text. Enter = done, Esc = cancel\n";
                } else {
                    save_undo();
                    base = img;
                    start_x = mx;  start_y = my;
                    prev_x = mx;   prev_y = my;
                    drawing = true;
                }
            }
        }

        // did the button just go up?
        bool released = false;
        if (drawing && !is_mouse_left_down()) {
            released = true;
            drawing = false;
        }

        if (drawing) {
            if (tool == T_BRUSH || tool == T_ERASER) {
                line(img, prev_x, prev_y, mx, my, cr, cg, cb, pen);
                prev_x = mx;
                prev_y = my;
            } else if (tool == T_CROP) {
                img = base;
                rectangle(img, start_x, start_y, mx, my, 255, 0, 0, false, 1);
            } else {
                img = base;
                shape(img, tool - 2, start_x, start_y, mx, my, cr, cg, cb, filled, pen);
            }
        }

        // crop happens when the mouse button is released
        if (released && tool == T_CROP) {
            img = base;   // remove the red preview rectangle
            if (crop(img, start_x, start_y, mx, my)) {
                cout << "Cropped to " << img.W << " x " << img.H << "\n";
            } else {
                cout << "Crop area too small\n";
            }
        }

        build_screen();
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