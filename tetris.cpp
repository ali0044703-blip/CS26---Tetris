// hassan ali
// bscs26036
#include "picture.h"
#include "helper.h"
#include "raylib.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include "stats.h"
using namespace std;
Picture img;
int rows = 20;
int cols = 10;
int cellsize = 25;

int startx = 70;
int starty = 50;
int score = 0;
int highscore = 0;
int level = 1;
int totallines = 0;
// Draw one pixel
void setpixel(int x, int y, int r, int g, int b) {

    if (x >= 0 && x < img.W && y >= 0 && y < img.H) {

        img.pic[y][x][0] = r;
        img.pic[y][x][1] = g;
        img.pic[y][x][2] = b;
    }
}
// Clear screen
void clearscreen() {

    int y = 0;

    while (y < img.H) {

        int x = 0;

        while (x < img.W) {

            setpixel(x, y, 20, 20, 20);

            x++;
        }

        y++;
    }
}
// Draw board
void drawboard() {

    int row = 0;

    while (row < rows) {

        int col = 0;

        while (col < cols) {

            int x = startx + col * cellsize;
            int y = starty + row * cellsize;

            int a = 0;

            while (a < cellsize) {

                int b = 0;

                while (b < cellsize) {

                    if (a == 0 || b == 0) {
                        setpixel(x + b, y + a, 100, 100, 100);
                    }
                    else {
                        setpixel(x + b, y + a, 128, 128, 128);
                    }

                    b++;
                }

                a++;
            }

            col++;
        }

        row++;
    }
}
// Main function
int main() {

    img.W = 500;
    img.H = 600;


    cout << "Q     = Quit" << endl;

    clearscreen();

    while (display(img, 60)) {
        if (is_key_pressed('Q')) {
            close_display();
        }
        drawboard();
    }

    return 0;
}


/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ tetris.cpp helper.cpp -o tetris_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./tetris_app.exe

Build and run on macOS:
g++ -std=c++17 tetris.cpp helper.cpp -o tetris_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./tetris_app

Build and run on Linux:
g++ -std=c++17 -O2 tetris.cpp helper.cpp -o tetris_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./tetris_app
*/