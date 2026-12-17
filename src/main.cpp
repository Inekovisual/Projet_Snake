#include <iostream>
#include "position.hpp"
#include "Snake.hpp"
#include "Grill.hpp"
#include "Food.hpp"
#include <thread>
#include <chrono>
#include <terminal_ctrl.hpp>
#include "Enemy.hpp"

// afficher le plateau de jeu dans le terminal
void draw(Grill &grill, Snake &snake, Food &food, Enemy &enemy)
{
    for (int i = 0; i < grill.width; i++)
    {
        for (int j = 0; j < grill.height; j++)
        {
            if (grill.wallX[i][j] == 1)
            {
                std::cout << "-";
            }
            else if (grill.wallY[i][j] == 1)
            {
                std::cout << "|";
            }
            else if (i == snake.head.x && j == snake.head.y)
            {
                std::cout << "O"; // tête du serpent
            }
            else if (snake.isBody(i, j))
            {
                std::cout << "o"; // corps du serpent
            }
            else if (i == food.x && j == food.y)
            {
                std::cout << "."; // nourriture
            }
            else if (i == enemy.x && j == enemy.y)
            {
                std::cout << "X"; // ennemi
            }
            else
            {
                std::cout << " "; // case vide
            }
        }

        std::cout << '\n';
    }
    std::cout << std::flush;
};

void game_over(Snake &snake)
{
    std::cout << "Game Over!" << std::endl;
    std::cout << "Score: " << snake.score << std::endl;
};

bool colision(Snake &snake, Grill &grill, Food &food, Enemy &enemy)
{
    if (grill.isWall(snake.head.x, snake.head.y))
    {
        return false;
    }
    else if (snake.isBody(snake.head.x, snake.head.y))
    {
        return false;
    }
    else if (snake.head.x == food.x && snake.head.y == food.y || snake.isBody(food.x, food.y))
    {
        food.eat_food(snake, food, grill);
    }
    else if (enemy.x == snake.head.x && enemy.y == snake.head.y || snake.isBody(enemy.x, enemy.y))
    {
        return false;
    }
    return true;
};

void start_menu(Grill &grill)
{
    // choisir la taille du plateau
    std::cout << "Bienvenue dans le jeu du Snake" << std::endl;
    std::cout << "Choisissez la taille du plateau :" << std::endl;
    std::cout << "1.Petit (15x15)" << std::endl;
    std::cout << "2.Moyen (20x20)" << std::endl;
    std::cout << "3.Grand (30x20)" << std::endl;
    std::cout << "Votre choix :";

    int choice;
    std::cin >> choice;

    if (choice < 1 || choice > 3)
    {
        std::cout << "Choix invalide. Veuillez choisir une option valide." << std::endl;
        start_menu(grill);
    }

    switch (choice)
    {
    case 1:
        grill.width = 15;
        grill.height = 15;
        break;

    case 2:
        grill.width = 20;
        grill.height = 20;
        break;
    case 3:
        grill.width = 30;
        grill.height = 20;
        break;
    }
};

int start_level(Grill &grill, Enemy &enemy)
{
    std::cout << "Choisissez le niveau :" << std::endl;
    std::cout << "1.Niveau 1 - Debutant" << std::endl;
    std::cout << "2.Niveau 2 - Intermediaire" << std::endl;
    std::cout << "3.Niveau 3 - Avance" << std::endl;
    std::cout << "Votre choix :";

    int choice;
    std::cin >> choice;

    if (choice < 1 || choice > 3)
    {
        std::cout << "Choix invalide. Veuillez choisir une option valide." << std::endl;
        start_menu(grill);
    }

    int speed;

    switch (choice)
    {
    case 1:
        speed = 250;
        enemy.speed = 4;
        break;

    case 2:
        speed = 200;
        enemy.speed = 3;
        break;
    case 3:
        speed = 150;
        enemy.speed = 2;
        break;
    }

    grill.wall();
    return speed;
};

void move_snake()
{
    Grill grill;
    grill.wall();
    Snake snake;
    snake.start(grill);
    // Déplacement en temps réel

    while (true)
    {
        // lire touches du clavier pour déplacer le serpent
        // mettre à jour la position du serpent
        snake.move();
        std::this_thread::sleep_for(std::chrono::milliseconds(250));
    }
};

int main()
{
    bool replay{true};

    while (replay)
    {
        Grill grill;
        start_menu(grill);

        Snake snake;
        snake.start(grill);

        Food food;
        food.spawn_food(food, grill, snake);

        Enemy enemy;
        enemy.spawn_enemy(grill, snake, enemy, food);

        int speed = start_level(grill, enemy);

        // Active le mode "raw" du terminal sous Linux et MacOS pour lire les touches sans appuyer sur Entrée. Sous Windows, ne fait rien car _getch() lit déjà les touches directement
        // Ce mode raw est automatiquement désactivé à la fin du programme
        terminal_ctrl::RawModeGuard raw_mode{};
        terminal_ctrl::save_default_attributes();

        // Cache le curseur pour éviter les clignotements pendant le redessin.
        terminal_ctrl::set_cursor_visibility(false);

        bool running{true};
        bool paused{false};

        while (running)
        {
            // Efface l'écran et replace le curseur en haut à gauche
            terminal_ctrl::clear_screen();
            terminal_ctrl::set_cursor_position(1, 1);

            // std::cout << "Snake template\n";
            // std::cout << "Appuyez sur Echap pour quitter\n";

            // Vide toutes les touches en attente sans bloquer la boucle de jeu
            while (std::optional<terminal_ctrl::KeyCode> const key{terminal_ctrl::get_key_non_blocking()})
            {
                if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE)
                {
                    running = false;
                }
                else if (*key == terminal_ctrl::KeyCode::KEY_UP)
                {
                    snake.changeDirection(Snake::direction::UP);
                }
                else if (*key == terminal_ctrl::KeyCode::KEY_DOWN)
                {
                    snake.changeDirection(Snake::direction::DOWN);
                }
                else if (*key == terminal_ctrl::KeyCode::KEY_LEFT)
                {
                    snake.changeDirection(Snake::direction::LEFT);
                }
                else if (*key == terminal_ctrl::KeyCode::KEY_RIGHT)
                {
                    snake.changeDirection(Snake::direction::RIGHT);
                }
                else if (*key == terminal_ctrl::KeyCode::KEY_SPACE)
                {
                    paused = !paused;
                }
            }

            if (!paused)
            {
                snake.move();
                enemy.move(snake);
                running = colision(snake, grill, food, enemy);

                if (running == true)
                {
                    draw(grill, snake, food, enemy);
                }
            }
            else
            {
                std::cout << "PAUSE (appuyez sur Espace pour reprendre)" << std::endl;
            }

            // Simule une frame avec une pause: ajustez la durée pour changer la vitesse du jeu
            std::this_thread::sleep_for(std::chrono::milliseconds(speed));
        }

        terminal_ctrl::restore_default_attributes();
        // Restaure le curseur et efface l'écran avant de quitter
        terminal_ctrl::set_cursor_visibility(true);
        terminal_ctrl::clear_screen();

        if (running == false)
        {
            game_over(snake);
        }

        std::cout << "Appuyez sur 'r' pour rejouer : ";
        int answer;
        std::cin >> answer;

        if (answer != 'r' && answer != 'R')
        {
            replay = false;
        }
    }
};