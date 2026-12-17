#include "Enemy.hpp"
#include <cstdlib>

void Enemy::spawn_enemy(Grill &grill, Snake &snake, Enemy &enemy, Food &food)
{
    enemy.x = std::rand() % (grill.width - 2) + 1;
    enemy.y = std::rand() % (grill.height - 2) + 1;

    if (grill.isWall(enemy.x, enemy.y))
    {
        spawn_enemy(grill, snake, enemy, food);
    }
    else if (snake.isBody(enemy.x, enemy.y))
    {
        spawn_enemy(grill, snake, enemy, food);
    }
    else if (enemy.x == food.x && enemy.y == food.y)
    {
        spawn_enemy(grill, snake, enemy, food);
    }
};

void Enemy::move(Snake &snake)
{
    waitCounter++;
    if (waitCounter < speed)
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
