#pragma once
#include "position.hpp"

struct Snake
{
    int body[5][2]; // liste des positions occupées par le corps du serpent
    int length;     // la longueur du serpent
    int score;      // le score du joueur

    enum class direction // la direction actuelle du serpent
    {
        UP,
        DOWN,
        LEFT,
        RIGHT
    };

    direction dir = direction::RIGHT;
    Position head = {body[0][0], body[0][1]}; // la position de la tête du serpent

    void start();
    void move();
    void changeDirection(direction newDirection);
    bool isBody(int x, int y);
};