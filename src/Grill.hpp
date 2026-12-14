#pragma once

// structure du plateau de jeu
struct Grill
{
    // connaître ses dimensions (width et height)
    int width = 20;
    int height = 20;
    int wallX[20][20] = {0};
    int wallY[20][20] = {0};

    void wall();
    bool isWall(int x, int y);
};