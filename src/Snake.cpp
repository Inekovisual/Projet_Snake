#include <iostream>
#include "position.hpp"
#include "Snake.hpp"

void Snake::start(Grill &grill)
{
    // taille initiale du serpent
    length = 3;
    head = {grill.width / 2, grill.height / 2}; // position de départ
    startDirection = direction::RIGHT;
    score = 0;

    for (int i = 0; i < length; i++)
    {
        body[i][0] = head.x - i;
        body[i][1] = head.y;
    };
};

// Déplacer le serpent d'une case
void Snake::move()
{

    for (int i = length - 1; i > 0; i--)
    {
        body[i][0] = body[i - 1][0];
        body[i][1] = body[i - 1][1];
    }

    body[0][0] = head.x;
    body[0][1] = head.y;

    switch (startDirection)
    {
    case direction::UP:
        head.x--;
        break;
    case direction::DOWN:
        head.x++;
        break;
    case direction::LEFT:
        head.y--;
        break;
    case direction::RIGHT:
        head.y++;
        break;
    }
};

// Changer la direction du serpent
void Snake::changeDirection(direction newDirection)
{

    startDirection = newDirection;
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
