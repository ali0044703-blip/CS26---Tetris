
// hassan ali
// bscs26036

#include "picture.h"
#include "helper.h"
#include "raylib.h"
#include "stats.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <fstream>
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

int currentshape = 0;
int activerow = 0;
int activecol = 3;

bool occupiedcell[20][10] = { 0 };
bool gameover = false;
double falltime = 0;
int automaticrows = 0;
int fixcolor[20][10] = { 0 };
int screen = 0;
//loadhihest score
void loadhighest() {
    ifstream  filein("highestscore.txt");
    if (filein.is_open()) {
        filein >> highscore;
        filein.close();
    }
}
//savehighest
void savescore() {
    ofstream fileout("highestscore.txt");
    if (fileout.is_open()) {
        fileout << highscore;
        fileout.close();
    }
}
// Original shapes
int shapes[7][4][4] = {

    // I block
    {
        { 0,0,0,0 },
        { 1,1,1,1 },
        { 0,0,0,0 },
        { 0,0,0,0 }
    },

    // O block
    {
        { 0,1,1,0 },
        { 0,1,1,0 },
        { 0,0,0,0 },
        { 0,0,0,0 }
    },

    // T block
    {
        { 0,1,0,0 },
        { 1,1,1,0 },
        { 0,0,0,0 },
        { 0,0,0,0 }
    },

    // S block
    {
        { 0,1,1,0 },
        { 1,1,0,0 },
        { 0,0,0,0 },
        { 0,0,0,0 }
    },

    // Z block
    {
        { 1,1,0,0 },
        { 0,1,1,0 },
        { 0,0,0,0 },
        { 0,0,0,0 }
    },

    // J block
    {
        { 1,0,0,0 },
        { 1,1,1,0 },
        { 0,0,0,0 },
        { 0,0,0,0 }
    },

    // L block
    {
        { 0,0,1,0 },
        { 1,1,1,0 },
        { 0,0,0,0 },
        { 0,0,0,0 }
    }
};
// Current shape (can be rotated without changing original shapes)
int currentblock[4][4] = { 0 };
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
// Check whether a shape can move to a position
bool canmove(int testblock[4][4], int newrow, int newcol) {

    int row = 0;

    while (row < 4) {

        int col = 0;

        while (col < 4) {

            if (testblock[row][col] == 1) {

                int boardrow = newrow + row;
                int boardcol = newcol + col;

                if (boardrow < 0 || boardrow >= rows ||
                    boardcol < 0 || boardcol >= cols) {

                    return false;
                }

                if (occupiedcell[boardrow][boardcol] == true) {
                    return false;
                }
            }

            col++;
        }

        row++;
    }

    return true;
}
//eachblock color
int blockcolors[7][3] = {
    { 0, 255, 255 },
    { 255, 255, 0 },
    { 160, 0, 255 },
    { 0, 255, 0 },
    { 255, 0, 0 },
    { 0, 0, 255 },
    { 255, 140, 0 }
};
// Draw active block
void drawblock() {

    int row = 0;

    while (row < 4) {

        int col = 0;

        while (col < 4) {

            if (currentblock[row][col] == 1) {

                int x = startx + (activecol + col) * cellsize;
                int y = starty + (activerow + row) * cellsize;

                int a = 0;

                while (a < cellsize) {

                    int b = 0;

                    while (b < cellsize) {

                        if (a == 0 || b == 0) {
                            setpixel(x + b, y + a, 255, 255, 255);
                        }
                        else {
                            setpixel(x + b, y + a, blockcolors[currentshape][0], blockcolors[currentshape][1], blockcolors[currentshape][2]);
                        }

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
// Rotate block clockwise
void rotateblock() {

    int newblock[4][4] = { 0 };

    int row = 0;

    while (row < 4) {

        int col = 0;

        while (col < 4) {

            newblock[col][3 - row] = currentblock[row][col];

            col++;
        }

        row++;
    }

    // Rotate only if the new position is valid
    if (canmove(newblock, activerow, activecol)) {

        row = 0;

        while (row < 4) {

            int col = 0;

            while (col < 4) {

                currentblock[row][col] = newblock[row][col];

                col++;
            }

            row++;
        }
    }
}
// Save block on the board
void save() {

    int row = 0;

    while (row < 4) {

        int col = 0;

        while (col < 4) {

            if (currentblock[row][col] == 1) {

                int boardrow = activerow + row;
                int boardcol = activecol + col;

                occupiedcell[boardrow][boardcol] = true;
                fixcolor[boardrow][boardcol] = currentshape;
            }

            col++;
        }

        row++;
    }
}
// Clear completed horizontal lines
int clearfullrows() {

    int linescleared = 0;

    int row = rows - 1;

    while (row >= 0) {

        bool fullrow = true;

        int col = 0;

        while (col < cols) {

            if (occupiedcell[row][col] == false) {
                fullrow = false;
                break;
            }

            col++;
        }

        if (fullrow == true) {

            linescleared++;

            // Move every row above down by one
            int r = row;

            while (r > 0) {

                col = 0;

                while (col < cols) {

                    occupiedcell[r][col] = occupiedcell[r - 1][col];

                    col++;
                }

                r--;
            }

            // Empty the top row
            col = 0;

            while (col < cols) {

                occupiedcell[0][col] = false;

                col++;
            }

            // Check the same row again
        }
        else {

            row--;
        }
    }

    return linescleared;
}
// Draw already placed blocks
void drawplacedblocks() {

    int row = 0;

    while (row < rows) {

        int col = 0;

        while (col < cols) {

            if (occupiedcell[row][col] == true) {

                int x = startx + col * cellsize;
                int y = starty + row * cellsize;

                int a = 0;

                while (a < cellsize) {

                    int b = 0;

                    while (b < cellsize) {

                        if (a == 0 || b == 0) {
                            setpixel(x + b, y + a, 255, 255, 255);
                        }
                        else {
                            setpixel(x + b, y + a, blockcolors[fixcolor[row][col]][0], blockcolors[fixcolor[row][col]][1], blockcolors[fixcolor[row][col]][2]);
                        }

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
// Generate a new random block
void newblock() {

    currentshape = rand() % 7;

    // Copy original shape into currentblock
    int row = 0;

    while (row < 4) {

        int col = 0;

        while (col < 4) {

            currentblock[row][col] = shapes[currentshape][row][col];

            col++;
        }

        row++;
    }

    activerow = 0;
    activecol = 3;

    // Check whether the new block can appear
    if (!canmove(currentblock, activerow, activecol)) {

        gameover = true;

        cout << "GAME OVER!" << endl;
    }
}
void restartgame() {

    score = 0;
    level = 1;
    totallines = 0;
    automaticrows = 0;

    gameover = false;
    falltime = get_time();

    int row = 0;

    while (row < rows) {

        int col = 0;

        while (col < cols) {

            occupiedcell[row][col] = false;
            fixcolor[row][col] = 0;

            col++;
        }

        row++;
    }

    newblock();
}
// Lock current block and generate another one
void lockblock() {
    score += automaticrows;
    automaticrows = 0;
    save();
    int linescleared = clearfullrows();
    updatescore(linescleared);
    if (score > highscore) {
        highscore = score;
        savescore();
    }
    newblock();
}
// Move block
void move() {

    if (gameover == true) {
        return;
    }
    if (is_key_pressed(KEY_LEFT)) {

        if (canmove(currentblock, activerow, activecol - 1)) {
            activecol--;
        }
    }
    if (is_key_pressed(KEY_RIGHT)) {

        if (canmove(currentblock, activerow, activecol + 1)) {
            activecol++;
        }
    }
    if (is_key_pressed(KEY_UP)) {
        rotateblock();
    }
    if (is_key_pressed(KEY_DOWN)) {

        if (canmove(currentblock, activerow + 1, activecol)) {

            activerow++;

            score += 5;

            if (score > highscore) {
                highscore = score;
                savescore();
            }
        }
        else {
            lockblock();
        }

        falltime = get_time();
    }
    double speed = 0.5 / level;
    if (get_time() - falltime >= speed && gameover == false) {

        if (canmove(currentblock, activerow + 1, activecol)) {

            activerow++;

            automaticrows++;
        }
        else {
            lockblock();
        }

        falltime = get_time();
    }
}
//tint for background
void grayTint(Picture& img)
{
    int y = 0;

    while (y < img.H)
    {
        int x = 0;

        while (x < img.W)
        {
            img.pic[y][x][0] = img.pic[y][x][0] * 0.4;
            img.pic[y][x][1] = img.pic[y][x][1] * 0.4;
            img.pic[y][x][2] = img.pic[y][x][2] * 0.4;
            x++;
        }

        y++;
    }
}

// Main function

int main() {

    img.W = 500;
    img.H = 600;

    srand(time(0));
    //cout << "LEFT ARROW  = Move left" << endl;
    //cout << "RIGHT ARROW = Move right" << endl;
    //cout << "DOWN ARROW  = Move down" << endl;
    //cout << "UP ARROW    = Rotate" << endl;
    //cout << "Q           = Quit" << endl;
    clearscreen();
    loadhighest();

    screen = 0;

    while (display(img, 60, gameover,screen)) {

        if (is_key_pressed(KEY_Q)) {
            close_display();
            break;
        }

        // MENU SCREEN
        if (screen == 0) {

            clearscreen();

            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {

                int mousex = GetMouseX();
                int mousey = GetMouseY();

                if (mousex >= 150 && mousex <= 350 &&
                    mousey >= 300 && mousey <= 350) {

                    restartgame();
                    screen = 2;
                }
                else if (mousex >= 150 && mousex <= 350 &&
                    mousey >= 370 && mousey <= 420) {

                    screen = 1;
                }
                else if (mousex >= 150 && mousex <= 350 &&
                    mousey >= 440 && mousey <= 490) {

                    close_display();
                    break;
                }
            }
        }

        // INSTRUCTIONS SCREEN
        else if (screen == 1) {

            clearscreen();

            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {

                int mousex = GetMouseX();
                int mousey = GetMouseY();

                if (mousex >= 150 && mousex <= 350 &&
                    mousey >= 440 && mousey <= 490) {

                    screen = 0;
                }
            }
        }

        // GAME SCREEN
        else if (screen == 2) {

            if (gameover == true) {

                if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {

                    int mousex = GetMouseX();
                    int mousey = GetMouseY();

                    if (mousex >= 150 && mousex <= 350 &&
                        mousey >= 390 && mousey <= 440) {

                        restartgame();
                    }
                    else if (mousex >= 150 && mousex <= 350 &&
                        mousey >= 460 && mousey<=510) {
                        close_display();
                        break;
                    }

                }
            }

            clearscreen();
            drawboard();
            drawplacedblocks();

            if (gameover == false) {
                drawblock();
            }
            else {
                grayTint(img);
            }

            move();
        }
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