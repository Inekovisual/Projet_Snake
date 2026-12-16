#pragma once

// structure du plateau de jeu
struct Grill
{
    // connaître ses dimensions (width et height)
    int width = 20;
    int height = 20;
    int wallX[50][50] = {0};
    int wallY[50][50] = {0};

    void wall();
    bool isWall(int x, int y);
};