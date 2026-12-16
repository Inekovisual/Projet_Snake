#pragma once
#include "position.hpp"
#include "Grill.hpp"

struct Snake
{
    int body[100][2]; // liste des positions occupées par le corps du serpent
    int length;     // la longueur du serpent
    int score;      // le score du joueur

    enum class direction // la direction actuelle du serpent
    {
        UP,
        DOWN,
        LEFT,
        RIGHT
    };

    direction startDirection; // la direction de départ du serpent
    Position head; // la position de la tete du serpent

    void start(Grill &grill);
    void move();
    void changeDirection(direction newDirection);
    bool isBody(int x, int y);
};