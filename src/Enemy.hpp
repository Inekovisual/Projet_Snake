#include "Snake.hpp"
#include "Grill.hpp"
#include "Food.hpp"

struct Enemy
{
    int x;
    int y;
    int waitCounter;
    int speed;

    void spawn_enemy(Grill &grill, Snake &snake, Enemy &enemy, Food &food);
    void move(Snake &snake);
};