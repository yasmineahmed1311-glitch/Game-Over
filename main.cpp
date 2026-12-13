#include "BoardGame_Framework.h"
#include "FourByFourGame.h"
#include "PyramidGame.h"
#include "ObstaclesGame.h"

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
            << "1. Four-by-Four X-O (4x4)\n"
            << "2. Pyramid X-O (3x5)\n"
            << "3. Obstacles X-O (6x6)\n"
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
        case 1:
            play_four_by_four();
            break;
        case 2:
            play_pyramid();
            break;
        case 3:
            play_obstacles();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}