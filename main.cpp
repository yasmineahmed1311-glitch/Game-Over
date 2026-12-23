#include "BoardGame_Framework.h"
#include "Memory_Game.h"
#include "FourByFourGame.h"
#include "PyramidGame.h"
#include "ObstaclesGame.h"
#include <iostream>

void play_memory() {
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_by_four() {
    auto ui = make_shared<FourByFourConsoleUI>();
    auto board = make_shared<FourByFourBoard>();

    auto players = ui->setup_players();

    GameEngine<char> game(board, players, ui);
    game.run();
}

void play_pyramid() {
    auto ui = make_shared<PyramidConsoleUI>();
    auto board = make_shared<PyramidBoard>();

    auto players = ui->setup_players();

    GameEngine<char> game(board, players, ui);
    game.run();
}

void play_obstacles() {
    auto ui = make_shared<ObstaclesConsoleUI>();
    auto board = make_shared<ObstaclesBoard>();

    auto players = ui->setup_players();

    GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "7. 4 × 4 Tic-Tac-Toe (4x4)\n"
            << "8. Pyramid Tic-Tac-Toe (3x5)\n"
            << "10. Obstacles Tic-Tac-Toe (6x6)\n"
            << "13. Memory X-O (3x3)\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 7:
            play_four_by_four();
            break;
        case 8:
            play_pyramid();
            break;
        case 10:
            play_obstacles();
            break;
        case 13:
            play_memory();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}
