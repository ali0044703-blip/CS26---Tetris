// hassan ali
// bscs26036
#include "stats.h"
#include "raylib.h"
void drawstats() {
    DrawText("SCORE", 350, 75, 20, WHITE);
    DrawText(TextFormat("%d", score), 350, 105, 25, YELLOW);
    DrawText("HIGH SCORE", 350, 170, 20, WHITE);
    DrawText(TextFormat("%d", highscore), 350, 200, 25, YELLOW);
    DrawText("LEVEL", 350, 265, 20, WHITE);
    DrawText(TextFormat("%d", level), 350, 295, 25, YELLOW);
    DrawText("LINES CLEARED", 350, 360, 17, WHITE);
    DrawText(TextFormat("%d", totallines), 350, 390, 25, YELLOW);
}
void updatescore(int linescleared) {

    if (linescleared == 1) {
        score += 100;
    }
    else if (linescleared == 2) {
        score += 300;
    }
    else if (linescleared == 3) {
        score += 500;
    }
    else if (linescleared == 4) {
        score += 800;
    }

    totallines += linescleared;

    level = (totallines / 6) + 1;

    if (score > highscore) {
        highscore = score;
    }
}
void drawmenu() {

    DrawText("TETRIS GAME", 115, 100, 45, GOLD);

    DrawText("HIGH SCORE", 175, 190, 25, WHITE);
    DrawText(TextFormat("%d", highscore), 225, 225, 30, YELLOW);

    DrawRectangle(150, 300, 200, 50, DARKGREEN);
    DrawText("START GAME", 180, 315, 20, WHITE);

    DrawRectangle(150, 370, 200, 50, DARKBLUE);
    DrawText("INSTRUCTIONS", 165, 385, 20, WHITE);

    DrawRectangle(150, 440, 200, 50, MAROON);
    DrawText("EXIT", 225, 455, 20, WHITE);
}

void drawinstructions() {

    DrawText("INSTRUCTIONS", 120, 100, 35, GOLD);

    DrawText("LEFT ARROW  - Move Left", 100, 200, 20, WHITE);
    DrawText("RIGHT ARROW - Move Right", 100, 240, 20, WHITE);
    DrawText("DOWN ARROW  - Move Down", 100, 280, 20, WHITE);
    DrawText("UP ARROW    - Rotate", 100, 320, 20, WHITE);
    DrawText("Q           - Quit", 100, 360, 20, WHITE);

    DrawRectangle(150, 440, 200, 50, DARKBLUE);
    DrawText("BACK", 220, 455, 20, WHITE);
}
