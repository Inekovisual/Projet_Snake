#include <iostream>
#include "position.hpp"
#include "Snake.hpp"
#include "Grill.hpp"
#include "Food.hpp"
#include <thread>

int main()
{
    Grill grill;
    grill.wall();
    Snake snake;
    snake.start();
    // Déplacement en temps réel

    while (true)
    {
        // lire touches du clavier pour déplacer le serpent
        // mettre à jour la position du serpent
        snake.move();
        std::this_thread::sleep_for(std::chrono::milliseconds(150));
    }
};

// afficher le plateau de jeu dans le terminal
void draw(const Grill &grill, const Snake &snake, const Food &food)
{
    for (int i = 0; i < grill.width; i++)
    {
        for (int j = 0; j < grill.height; j++)
        {
            if (grill.wallX[i][j] == 1)
            {
                std::cout << "-";
            }
            else if (grill.wallY[i][j] == 1)
            {
                std::cout << "|";
            }
            else if (i == snake.head.x && j == snake.head.y)
            {
                std::cout << "O"; // tête du serpent
            }
            else if (i == snake.body[0][0] && j == snake.body[0][1])
            {
                std::cout << "o"; // corps du serpent
            }
            else if (i == food.x && j == food.y)
            {
                std::cout << "."; // nourriture
            }
            else
            {
                std::cout << " "; // case vide
            }
        }
    }
};

void eat_food(Snake &snake, Food &food, Grill &grill)
{
    if (snake.head.x == food.x && snake.head.y == food.y)
    {
        snake.length++;
        snake.score++;
    }
}

void colision(Snake &snake, Grille &grill, Food &food)
{
    if (grill.wallX == 1 || grill.)
}
