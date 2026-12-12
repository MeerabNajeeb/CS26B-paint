
// Roll number: BSCS26108

#include "picture.h"
#include "helper.h"
#include <iostream>
#include <fstream>
using namespace std;

Picture img;
Picture tempImg;

unsigned char R = 255;
unsigned char G = 0;
unsigned char B = 0;

int tool = 1;
int shapeType = 1;

int startX = 0;
int startY = 0;
bool drawing = false;

// Draw one pixel with boundary checking
void pixel(Picture& p, int x, int y) {
    if (x >= 0 && x < p.W && y >= 0 && y < p.H) {
        p.pic[y][x][0] = R;
        p.pic[y][x][1] = G;
        p.pic[y][x][2] = B;
    }
}

// 1. line
void line(Picture& p, int x1, int y1, int x2, int y2) {
    int dx = x2 - x1;
    int dy = y2 - y1;

    int steps = dx;
    if (steps < 0) steps = -steps;
    if (dy < 0) {
        if (-dy > steps) steps = -dy;
    }
    else if (dy > steps) steps = dy;

    if (steps == 0) {
        pixel(p, x1, y1);
        return;
    }

    int i = 0;
    while (i <= steps) {
        int x = x1 + dx * i / steps;
        int y = y1 + dy * i / steps;
        pixel(p, x, y);
        i++;
    }
}

// 2. rectangle
void rectangle(Picture& p, int x1, int y1, int x2, int y2) {
    line(p, x1, y1, x2, y1);
    line(p, x2, y1, x2, y2);
    line(p, x2, y2, x1, y2);
    line(p, x1, y2, x1, y1);
}

// 3. circle
void circle(Picture& p, int cx, int cy, int radius) {
    int x = radius;
    int y = 0;
    int error = 1 - radius;

    while (x >= y) {
        pixel(p, cx + x, cy + y);
        pixel(p, cx + y, cy + x);
        pixel(p, cx - y, cy + x);
        pixel(p, cx - x, cy + y);
        pixel(p, cx - x, cy - y);
        pixel(p, cx - y, cy - x);
        pixel(p, cx + y, cy - x);
        pixel(p, cx + x, cy - y);

        y++;

        if (error < 0) {
            error = error + 2 * y + 1;
        }
        else {
            x--;
            error = error + 2 * (y - x) + 1;
        }
    }
}

// 4. triangle
void triangle(Picture& p, int x1, int y1, int x2, int y2,
              int x3, int y3) {
    line(p, x1, y1, x2, y2);
    line(p, x2, y2, x3, y3);
    line(p, x3, y3, x1, y1);
}

// 5. arc (upper half circle)
void arc(Picture& p, int cx, int cy, int radius) {
    int x = -radius;
    while (x <= radius) {
        int y = 0;
        while (y <= radius) {
            if (x * x + y * y >= radius * radius - radius &&
                x * x + y * y <= radius * radius + radius) {
                pixel(p, cx + x, cy - y);
            }
            y++;
        }
        x++;
    }
}

// 6. shape
// shapeType: 1 rectangle, 2 circle, 3 triangle
void shape(Picture& p, int x1, int y1, int x2, int y2) {
    if (shapeType == 1) {
        rectangle(p, x1, y1, x2, y2);
    }
    else if (shapeType == 2) {
        int dx = x2 - x1;
        int dy = y2 - y1;
        int radius = dx;
        if (radius < 0) radius = -radius;
        if (dy < 0) dy = -dy;
        if (dy > radius) radius = dy;

        circle(p, x1, y1, radius);
    }
    else {
        triangle(p, x1, y1, x2, y2, x1, y2);
    }
}

// 7. border
void border(Picture& p, int thickness) {
    int t = 0;
    while (t < thickness) {
        int x = t;
        while (x < p.W - t) {
            pixel(p, x, t);
            pixel(p, x, p.H - 1 - t);
            x++;
        }

        int y = t;
        while (y < p.H - t) {
            pixel(p, t, y);
            pixel(p, p.W - 1 - t, y);
            y++;
        }
        t++;
    }
}

// 8. frame
void frame(Picture& p) {
    border(p, 5);
}

// 9. mirror
void mirror(Picture& p) {
    int y = 0;
    while (y < p.H) {
        int x = 0;
        while (x < p.W / 2) {
            int other = p.W - 1 - x;
            int c = 0;

            while (c < 3) {
                unsigned char temp = p.pic[y][x][c];
                p.pic[y][x][c] = p.pic[y][other][c];
                p.pic[y][other][c] = temp;
                c++;
            }
            x++;
        }
        y++;
    }
}

// 10. text (draws one digit using a 5x7 pattern)
void text(Picture& p, int x, int y, int number) {
    const char digits[10][7][6] = {
        {"01110","10001","10011","10101","11001","10001","01110"},
        {"00100","01100","00100","00100","00100","00100","01110"},
        {"01110","10001","00001","00010","00100","01000","11111"},
        {"11110","00001","00001","01110","00001","00001","11110"},
        {"00010","00110","01010","10010","11111","00010","00010"},
        {"11111","10000","10000","11110","00001","10001","01110"},
        {"00110","01000","10000","11110","10001","10001","01110"},
        {"11111","00001","00010","00100","01000","01000","01000"},
        {"01110","10001","10001","01110","10001","10001","01110"},
        {"01110","10001","10001","01111","00001","00010","01100"}
    };

    if (number >= 0 && number <= 9) {
        int row = 0;
        while (row < 7) {
            int col = 0;
            while (col < 5) {
                if (digits[number][row][col] == '1') {
                    int a = 0;
                    while (a < 3) {
                        int b = 0;
                        while (b < 3) {
                            pixel(p, x + col * 3 + b, y + row * 3 + a);
                            b++;
                        }
                        a++;
                    }
                }
                col++;
            }
            row++;
        }
    }
}

// 11. crop
void crop(Picture& p, int x1, int y1, int x2, int y2) {
    if (x1 > x2) {
        int temp = x1;
        x1 = x2;
        x2 = temp;
    }
    if (y1 > y2) {
        int temp = y1;
        y1 = y2;
        y2 = temp;
    }

    if (x1 < 0) x1 = 0;
    if (y1 < 0) y1 = 0;
    if (x2 >= p.W) x2 = p.W - 1;
    if (y2 >= p.H) y2 = p.H - 1;

    int newW = x2 - x1 + 1;
    int newH = y2 - y1 + 1;

    if (newW <= 0 || newH <= 0) return;

    tempImg.W = newW;
    tempImg.H = newH;

    int y = 0;
    while (y < newH) {
        int x = 0;
        while (x < newW) {
            int c = 0;
            while (c < 3) {
                tempImg.pic[y][x][c] = p.pic[y + y1][x + x1][c];
                c++;
            }
            x++;
        }
        y++;
    }

    p.W = newW;
    p.H = newH;

    y = 0;
    while (y < newH) {
        int x = 0;
        while (x < newW) {
            int c = 0;
            while (c < 3) {
                p.pic[y][x][c] = tempImg.pic[y][x][c];
                c++;
            }
            x++;
        }
        y++;
    }
}

// 12. scale
void scale(Picture& p, int newW, int newH) {
    if (newW < 1 || newH < 1 || newW > 1000 || newH > 1000) return;

    tempImg.W = newW;
    tempImg.H = newH;

    int y = 0;
    while (y < newH) {
        int x = 0;
        while (x < newW) {
            int oldX = x * p.W / newW;
            int oldY = y * p.H / newH;

            int c = 0;
            while (c < 3) {
                tempImg.pic[y][x][c] = p.pic[oldY][oldX][c];
                c++;
            }
            x++;
        }
        y++;
    }

    p.W = newW;
    p.H = newH;

    y = 0;
    while (y < newH) {
        int x = 0;
        while (x < newW) {
            int c = 0;
            while (c < 3) {
                p.pic[y][x][c] = tempImg.pic[y][x][c];
                c++;
            }
            x++;
        }
        y++;
    }
}

// 13. stretch (horizontal stretch)
void stretch(Picture& p, int newW) {
    if (newW < 1 || newW > 1000) return;

    tempImg.W = newW;
    tempImg.H = p.H;

    int y = 0;
    while (y < p.H) {
        int x = 0;
        while (x < newW) {
            int oldX = x * p.W / newW;
            int c = 0;
            while (c < 3) {
                tempImg.pic[y][x][c] = p.pic[y][oldX][c];
                c++;
            }
            x++;
        }
        y++;
    }

    p.W = newW;

    y = 0;
    while (y < p.H) {
        int x = 0;
        while (x < p.W) {
            int c = 0;
            while (c < 3) {
                p.pic[y][x][c] = tempImg.pic[y][x][c];
                c++;
            }
            x++;
        }
        y++;
    }
}

// 14. read_number
int read_number() {
    int n = 0;
    while (n <= 9) {
        if (is_key_pressed('0' + n)) {
            return n;
        }
        n++;
    }
    return -1;
}

// 15. tint
void tint(Picture& p) {
    int y = 0;
    while (y < p.H) {
        int x = 0;
        while (x < p.W) {
            int c = 0;
            while (c < 3) {
                int value = p.pic[y][x][c] + 40;
                if (value > 255) value = 255;
                p.pic[y][x][c] = value;
                c++;
            }
            x++;
        }
        y++;
    }
}

// 16. grey
void grey(Picture& p) {
    int y = 0;
    while (y < p.H) {
        int x = 0;
        while (x < p.W) {
            int average = (p.pic[y][x][0] +
                           p.pic[y][x][1] +
                           p.pic[y][x][2]) / 3;

            p.pic[y][x][0] = average;
            p.pic[y][x][1] = average;
            p.pic[y][x][2] = average;
            x++;
        }
        y++;
    }
}

// 17. red
void red(Picture& p) {
    int y = 0;
    while (y < p.H) {
        int x = 0;
        while (x < p.W) {
            p.pic[y][x][1] = 0;
            p.pic[y][x][2] = 0;
            x++;
        }
        y++;
    }
}

// Read a 4-byte number from BMP file
int readInt(ifstream& file) {
    unsigned char bytes[4];
    file.read((char*)bytes, 4);

    return (int)bytes[0] +
           (int)bytes[1] * 256 +
           (int)bytes[2] * 65536 +
           (int)bytes[3] * 16777216;
}

// Load a 24-bit BMP file
bool load_bmp(Picture& p, const char* filename) {
    ifstream file(filename, ios::binary);

    if (!file) {
        cout << "Cannot open BMP file.\n";
        return false;
    }

    unsigned char header[54];
    file.read((char*)header, 54);

    if (!file || header[0] != 'B' || header[1] != 'M') {
        cout << "Invalid BMP file.\n";
        return false;
    }

    int width = header[18] + header[19] * 256 +
                header[20] * 65536 + header[21] * 16777216;

    int height = header[22] + header[23] * 256 +
                 header[24] * 65536 + header[25] * 16777216;

    int bits = header[28] + header[29] * 256;
    int compression = header[30] + header[31] * 256 +
                      header[32] * 65536 + header[33] * 16777216;

    if (bits != 24 || compression != 0 || width <= 0 ||
        height == 0 || width > 1000 || height > 1000) {
        cout << "BMP must be an uncompressed 24-bit image, max 1000x1000.\n";
        return false;
    }

    bool bottomUp = true;
    if (height < 0) {
        height = -height;
        bottomUp = false;
    }

    int rowSize = (width * 3 + 3) / 4 * 4;

    p.W = width;
    p.H = height;

    unsigned char row[3000];

    int y = 0;
    while (y < height) {
        file.read((char*)row, rowSize);

        if (!file) {
            cout << "Error reading BMP pixels.\n";
            return false;
        }

        int targetY = y;
        if (bottomUp) targetY = height - 1 - y;

        int x = 0;
        while (x < width) {
            p.pic[targetY][x][0] = row[x * 3 + 2];
            p.pic[targetY][x][1] = row[x * 3 + 1];
            p.pic[targetY][x][2] = row[x * 3];
            x++;
        }
        y++;
    }

    file.close();
    cout << "BMP loaded successfully.\n";
    return true;
}

int main() {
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

    cout << "\n===== MY PAINT APP =====\n";
    cout << "P: Brush | I: Line | U: Rectangle | O: Circle\n";
    cout << "V: Triangle | A: Arc | H: Shape | K: Crop\n";
    cout << "Z: Change shape | 0-9: Write digit\n";
    cout << "B: Border | F: Frame | M: Mirror\n";
    cout << "G: Grey | X: Red filter | J: Tint\n";
    cout << "S: Scale | W: Stretch | L: Load input.bmp\n";
    cout << "C: Blue | Y: Yellow | E: Black | Q: Quit\n";

    while (display(img, 60)) {

        if (is_key_pressed('Q')) {
            close_display();
        }

        // Select drawing tools
        if (is_key_pressed('P')) tool = 1;
        if (is_key_pressed('I')) tool = 2;
        if (is_key_pressed('U')) tool = 3;
        if (is_key_pressed('O')) tool = 4;
        if (is_key_pressed('V')) tool = 5;
        if (is_key_pressed('A')) tool = 6;
        if (is_key_pressed('H')) tool = 7;
        if (is_key_pressed('K')) tool = 8;

        // Change shape type
        if (is_key_pressed('Z')) {
            shapeType++;
            if (shapeType > 3) shapeType = 1;
        }

        // Change drawing colour
        if (is_key_pressed('C')) {
            R = 0; G = 0; B = 255;
        }
        if (is_key_pressed('Y')) {
            R = 255; G = 255; B = 0;
        }
        if (is_key_pressed('E')) {
            R = 0; G = 0; B = 0;
        }

        // Image editing controls
        if (is_key_pressed('B')) border(img, 3);
        if (is_key_pressed('F')) frame(img);
        if (is_key_pressed('M')) mirror(img);
        if (is_key_pressed('G')) grey(img);
        if (is_key_pressed('X')) red(img);
        if (is_key_pressed('J')) tint(img);

        if (is_key_pressed('S')) {
            scale(img, img.W / 2, img.H / 2);
        }

        if (is_key_pressed('W')) {
            stretch(img, img.W * 2);
        }

        if (is_key_pressed('L')) {
            load_bmp(img, "input.bmp");
        }

        // Draw a digit at mouse position
        int number = read_number();
        if (number != -1) {
            Position pos = get_mouse_pos();
            text(img, pos.x, pos.y, number);
        }

        // Mouse click: remember starting point
        if (is_mouse_left_pressed()) {
            Position pos = get_mouse_pos();
            startX = pos.x;
            startY = pos.y;
            drawing = true;
        }

        // Brush draws while mouse is held
        if (tool == 1 && is_mouse_left_down()) {
            Position pos = get_mouse_pos();

            int dy = -2;
            while (dy <= 2) {
                int dx = -2;
                while (dx <= 2) {
                    pixel(img, pos.x + dx, pos.y + dy);
                    dx++;
                }
                dy++;
            }
        }

        // Finish other drawing tools when mouse is released
        if (drawing && !is_mouse_left_down()) {
            Position pos = get_mouse_pos();

            if (tool == 2) {
                line(img, startX, startY, pos.x, pos.y);
            }
            else if (tool == 3) {
                rectangle(img, startX, startY, pos.x, pos.y);
            }
            else if (tool == 4) {
                int dx = pos.x - startX;
                int dy = pos.y - startY;
                int radius = dx;
                if (radius < 0) radius = -radius;
                if (dy < 0) dy = -dy;
                if (dy > radius) radius = dy;
                circle(img, startX, startY, radius);
            }
            else if (tool == 5) {
                triangle(img, startX, startY, pos.x, pos.y,
                         startX, pos.y);
            }
            else if (tool == 6) {
                int dx = pos.x - startX;
                int dy = pos.y - startY;
                int radius = dx;
                if (radius < 0) radius = -radius;
                if (dy < 0) dy = -dy;
                if (dy > radius) radius = dy;
                arc(img, startX, startY, radius);
            }
            else if (tool == 7) {
                shape(img, startX, startY, pos.x, pos.y);
            }
            else if (tool == 8) {
                crop(img, startX, startY, pos.x, pos.y);
            }

            drawing = false;
        }
    }

    return 0;
}
