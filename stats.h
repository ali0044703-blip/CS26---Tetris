#ifndef STATS_H
#define STATS_H

extern int score;
extern int highscore;
extern int level;
extern int totallines;

void drawstats();
void updatescore(int linescleared);
void drawmenu();
void drawinstructions();
#endif
