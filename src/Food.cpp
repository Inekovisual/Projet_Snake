#include "Food.hpp"
#include <cstdlib>

void Food::spawn_food(Food &food, Grill &grill)
{
    // placer la nourriture sur une case vide et aléatoire
    food.x = std::rand() % (grill.width - 2) + 1;
    food.y = std::rand() % (grill.height - 2) + 1;
};

void Food::eat_food(Snake &snake, Food &food, Grill &grill)
{
    snake.length++;
    snake.score++;
    spawn_food(food, grill);
}