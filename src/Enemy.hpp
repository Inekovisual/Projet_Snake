#include "Snake.hpp"
#include "Grill.hpp"

struct Enemy
{
    int x;
    int y;
    int waitCounter;

    void spawn_enemy(Grill &grill, Snake &snake, Enemy &enemy);
    void move(Snake &snake);
};