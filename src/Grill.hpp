// structure du plateau de jeu
struct Grill
{
    // connaître ses dimensions (width et height)
    int width = 20;
    int height = 20;
    int wallX[20][20] = {0};
    int wallY[20][20] = {0};

    void wall() // initialiser les murs de bordure du plateau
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
};