#pragma once
#include "Grill.hpp"
#include "Snake.hpp"

struct Food
{
    int x;
    int y;

    void spawn_food(Food &food, Grill &grill, Snake &snake);
    void eat_food(Snake &snake, Food &food, Grill &grill);
};