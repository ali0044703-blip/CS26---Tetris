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
    if (linescleared == 1 || linescleared == 2) {
        score += 100;
    }
    else if (linescleared == 3 || linescleared == 4) {
        score += 250;
    }
    else if (linescleared == 5 || linescleared == 6 || linescleared == 7 || linescleared == 8) {
        score += 450;
    }
    else {
        score += 550;
    }
    totallines += linescleared;
    level = (totallines / 10) + 1;
    if (score > highscore) {
        highscore = score;
    }
}
