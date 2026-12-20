// Roll number: BSCS26110
#include "picture.h"
#include "helper.h"
#include <string>
using namespace std;

// Each letter is 5 columns x 7 rows. Every number is one row of the letter,
// written in binary: 1 = coloured pixel, 0 = empty.
// Order: space, 0-9, A-Z, then - + . :
const unsigned char FONT[41][7] = {
    {0b00000,0b00000,0b00000,0b00000,0b00000,0b00000,0b00000}, // space
    {0b01110,0b10001,0b10011,0b10101,0b11001,0b10001,0b01110}, // 0
    {0b00100,0b01100,0b00100,0b00100,0b00100,0b00100,0b01110}, // 1
    {0b01110,0b10001,0b00001,0b00010,0b00100,0b01000,0b11111}, // 2
    {0b11110,0b00001,0b00001,0b01110,0b00001,0b00001,0b11110}, // 3
    {0b00010,0b00110,0b01010,0b10010,0b11111,0b00010,0b00010}, // 4
    {0b11111,0b10000,0b11110,0b00001,0b00001,0b10001,0b01110}, // 5
    {0b00110,0b01000,0b10000,0b11110,0b10001,0b10001,0b01110}, // 6
    {0b11111,0b00001,0b00010,0b00100,0b01000,0b01000,0b01000}, // 7
    {0b01110,0b10001,0b10001,0b01110,0b10001,0b10001,0b01110}, // 8
    {0b01110,0b10001,0b10001,0b01111,0b00001,0b00010,0b01100}, // 9
    {0b01110,0b10001,0b10001,0b11111,0b10001,0b10001,0b10001}, // A
    {0b11110,0b10001,0b10001,0b11110,0b10001,0b10001,0b11110}, // B
    {0b01110,0b10001,0b10000,0b10000,0b10000,0b10001,0b01110}, // C
    {0b11110,0b10001,0b10001,0b10001,0b10001,0b10001,0b11110}, // D
    {0b11111,0b10000,0b10000,0b11110,0b10000,0b10000,0b11111}, // E
    {0b11111,0b10000,0b10000,0b11110,0b10000,0b10000,0b10000}, // F
    {0b01110,0b10001,0b10000,0b10111,0b10001,0b10001,0b01111}, // G
    {0b10001,0b10001,0b10001,0b11111,0b10001,0b10001,0b10001}, // H
    {0b01110,0b00100,0b00100,0b00100,0b00100,0b00100,0b01110}, // I
    {0b00111,0b00010,0b00010,0b00010,0b00010,0b10010,0b01100}, // J
    {0b10001,0b10010,0b10100,0b11000,0b10100,0b10010,0b10001}, // K
    {0b10000,0b10000,0b10000,0b10000,0b10000,0b10000,0b11111}, // L
    {0b10001,0b11011,0b10101,0b10101,0b10001,0b10001,0b10001}, // M
    {0b10001,0b11001,0b10101,0b10011,0b10001,0b10001,0b10001}, // N
    {0b01110,0b10001,0b10001,0b10001,0b10001,0b10001,0b01110}, // O
    {0b11110,0b10001,0b10001,0b11110,0b10000,0b10000,0b10000}, // P
    {0b01110,0b10001,0b10001,0b10001,0b10101,0b10010,0b01101}, // Q
    {0b11110,0b10001,0b10001,0b11110,0b10100,0b10010,0b10001}, // R
    {0b01111,0b10000,0b10000,0b01110,0b00001,0b00001,0b11110}, // S
    {0b11111,0b00100,0b00100,0b00100,0b00100,0b00100,0b00100}, // T
    {0b10001,0b10001,0b10001,0b10001,0b10001,0b10001,0b01110}, // U
    {0b10001,0b10001,0b10001,0b10001,0b10001,0b01010,0b00100}, // V
    {0b10001,0b10001,0b10001,0b10101,0b10101,0b10101,0b01010}, // W
    {0b10001,0b10001,0b01010,0b00100,0b01010,0b10001,0b10001}, // X
    {0b10001,0b10001,0b01010,0b00100,0b00100,0b00100,0b00100}, // Y
    {0b11111,0b00001,0b00010,0b00100,0b01000,0b10000,0b11111}, // Z
    {0b00000,0b00000,0b00000,0b11111,0b00000,0b00000,0b00000}, // -
    {0b00000,0b00100,0b00100,0b11111,0b00100,0b00100,0b00000}, // +
    {0b00000,0b00000,0b00000,0b00000,0b00000,0b00110,0b00110}, // .
    {0b00000,0b00110,0b00110,0b00000,0b00110,0b00110,0b00000}  // :
};

// Which row of FONT belongs to this character?
int glyph_index(char c) {
    if (c >= 'a' && c <= 'z') c = c - 'a' + 'A';   // lowercase -> uppercase
    if (c >= '0' && c <= '9') return 1 + (c - '0');
    if (c >= 'A' && c <= 'Z') return 11 + (c - 'A');
    if (c == '-') return 37;
    if (c == '+') return 38;
    if (c == '.') return 39;
    if (c == ':') return 40;
    return 0;   // space and any unknown character
}

// How many pixels wide the text will be
int text_width(const char* str, int scale) {
    int n = 0;
    while (str[n] != '\0') n++;
    if (n == 0) return 0;
    return n * 6 * scale - scale;   // 5 pixels per letter + 1 gap
}

// Draw text with its top-left corner at (x, y). scale 2 = every dot becomes 2x2 pixels.
void text(Picture& img, int x, int y, const char* str, int r, int g, int b, int scale) {
    int i = 0;
    while (str[i] != '\0') {
        int idx = glyph_index(str[i]);
        int row = 0;
        while (row < 7) {
            int col = 0;
            while (col < 5) {
                // bit 4 of the number is the leftmost column
                if (FONT[idx][row] & (1 << (4 - col))) {
                    int sy = 0;
                    while (sy < scale) {
                        int sx = 0;
                        while (sx < scale) {
                            put_pixel(img, x + (i * 6 + col) * scale + sx,
                                           y + row * scale + sy, r, g, b);
                            sx++;
                        }
                        sy++;
                    }
                }
                col++;
            }
            row++;
        }
        i++;
    }
}
// Shows a box with 'prompt' on 'view' and waits for the user to type a number.
// Enter = OK, Backspace = delete a digit, Esc = cancel.
// Returns the number, or -1 if cancelled (or nothing was typed).
int read_number(Picture& view, const char* prompt) {
    static Picture saved;
    saved = view;               // clean copy to redraw from every frame
    int value = 0;
    int digits = 0;

    while (display(view, 60)) {
        int d = 0;
        while (d <= 9) {
            // normal digit keys and keypad digit keys (keypad 0 = code 320)
            if (is_key_pressed('0' + d) || is_key_pressed(320 + d)) {
                if (digits < 6) {
                    value = value * 10 + d;     // add the digit on the right
                    digits++;
                }
            }
            d++;
        }
        if (is_key_pressed(259) && digits > 0) {    // Backspace
            value = value / 10;
            digits--;
        }
        if (is_key_pressed(257)) {                  // Enter
            if (digits > 0) return value;
            return -1;
        }
        if (is_key_pressed(256)) return -1;         // Esc

        // redraw the picture and the box on top of it
        view = saved;
        int bw = 320;
        int bh = 80;
        int bx = (view.W - bw) / 2;
        int by = (view.H - bh) / 2;
        rectangle(view, bx, by, bx + bw - 1, by + bh - 1, 255, 255, 255, true, 1);
        rectangle(view, bx, by, bx + bw - 1, by + bh - 1, 0, 0, 0, false, 3);
        text(view, bx + 14, by + 12, prompt, 0, 0, 0, 2);
        if (digits > 0) {
            text(view, bx + 14, by + 36, to_string(value).c_str(), 200, 0, 0, 3);
        }
        text(view, bx + 14, by + 62, "ENTER = OK   ESC = CANCEL", 90, 90, 90, 1);
    }
    return -1;      // window was closed
}