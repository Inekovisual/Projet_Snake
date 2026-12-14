#include <iostream>
#include "position.hpp"
#include "Snake.hpp"

void Snake::start()
{
    // taille initiale du serpent
    length = 3;

    Position startPos = {10, 10}; // position de départ
    for (int i = 0; i < length; i++)
    {
        body[i][0] = startPos.x - i;
        body[i][1] = startPos.y;
    };
};

// Déplacer le serpent d'une case
void Snake::move()
{
    for (int i = 0; i < length; i++)
    {
        body[i][0] = body[i + 1][0];
        body[i][1] = body[i + 1][1];
    }
};

// Changer la direction du serpent
void Snake::changeDirection(direction newDirection)
{
    switch (newDirection)
    {
    case direction::UP:
        head.y--;
        break;
    case direction::DOWN:
        head.y++;
        break;
    case direction::LEFT:
        head.x--;
        break;
    case direction::RIGHT:
        head.x++;
        break;
    }
};

bool Snake::isBody(int x, int y)
{
    for (int i = 0; i < length; i++)
    {
        if (body[i][0] == x && body[i][1] == y)
        {
            return true;
        }
    }
    return false;
};
