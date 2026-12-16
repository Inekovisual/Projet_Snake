#include "Enemy.hpp"
#include <cstdlib>

void Enemy::spawn_enemy(Grill &grill, Snake &snake, Enemy &enemy)
{
    enemy.x = std::rand() % (grill.width - 2) + 1;
    enemy.y = std::rand() % (grill.height - 2) + 1;

    if (grill.isWall(enemy.x, enemy.y))
    {
        spawn_enemy(grill, snake, enemy);
    }
    else if (snake.isBody(enemy.x, enemy.y))
    {
        spawn_enemy(grill, snake, enemy);
    }
};

void Enemy::move(Snake &snake)
{
    waitCounter++;
    if (waitCounter < 3)
    {
        return;
    }

    waitCounter = 0;

    int direction = std::rand() % 2;

    if (direction == 0)
    {
        if (x < snake.head.x)
        {
            x++;
        }
        else if (x > snake.head.x)
        {
            x--;
        }
    }
    else
    {
        if (y < snake.head.y)
        {
            y++;
        }
        else if (y > snake.head.y)
        {
            y--;
        }
    }
}
