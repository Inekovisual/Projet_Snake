#include "Grill.hpp"
    
    void Grill::wall() // initialiser les murs de bordure du plateau
    {
        for (int i = 0; i < width; i++)
        {
            for (int j = 0; j < height; j++)
            {
                if (i == 0 || i == width - 1) // permettre de savoir si une position donnée est un mur
                {
                    wallX[i][j] = 1; // mur
                }
                else if (j == 0 || j == height - 1)
                {
                    wallY[i][j] = 1; // mur
                }
                else
                {
                    wallX[i][j] = 0;
                    wallY[i][j] = 0;
                }
            }
        }
    }

    bool Grill::isWall(int x, int y)
    {
        if (x == 0 || x == width - 1 || y == 0 || y == height - 1)
        {
            return true;
        }
        else
        {
            return false;
        }
    }