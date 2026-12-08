#include "position.hpp"

struct Food
{
    int x;
    int y;

    void spawn_food(Position &food, const Grill &grill, const Snake &snake)
    {
        // placer la nourriture sur une case vide et aléatoire
        food.x = rand() % (grill.width - 2) + 1;
        food.y = rand() % (grill.height - 2) + 1;
    };
};