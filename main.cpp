#include <iostream>
#include "NumericalGame.h"
#include "Memory_Game.h"
#include "5 by 5.h"
#include "Word_Game.h"
#include "Diamond_Game.h"
#include "Four_Game.h"
#include "Misere_Game.h"
#include <algorithm>
#include "SUS_Game.h"
#include "FourByFourGame.h"
#include "PyramidGame.h"
#include "ObstaclesGame.h"
#include <limits>
using namespace std;
void gameMenu()
{
    cout << "-------- Welcome to our Game Menu! -------------" << endl;
    cout << "Choose the game" << endl;            // Done
    cout << "1.SUS" << endl;                      // Done
    cout << "2.Four In Row " << endl;             // Done
    cout << "3.five by five Tic Tac Toe" << endl; // Done
    cout << "4. Word Game" << endl;               // Done
    cout << "5. Misere Tic Tac Toe" << endl;      // Done
    cout << "6. Diamond Game" << endl;            // Done
    cout << "7. Four by Four Game" << endl;       // Done
    cout << "8. Pyramid Game" << endl;            // Done
    cout << "9. Numerical Tic Tac Toe" << endl;   // Done
    cout << "10. Obstacles Game" << endl;         // Done
    cout << "11. Memory tic Tac Toe" << endl;    // Done
}
void playNumericalGame()
{
    auto board = make_shared<NumericalBoard>();
    auto ui = make_shared<NumericalConsoleUI>();
    auto players = ui->setup_players();
    GameEngine<int> game(board, players, ui);
    game.run();
}

void playMemoryGame()
{
    auto board = make_shared<MemoryBoard>();
    auto ui = make_shared<MemoryConsoleUI>();
    auto players = ui->setup_players();
    GameEngine<char> game(board, players, ui);
    game.run();
}
void playFiveByFiveGame()
{
    auto board = make_shared<Five_Five_board>();
    auto ui = make_shared<Five_Five_UI>();
    auto players = ui->setup_players();
    GameEngine<char> game(board, players, ui);
    game.run();
}
void playWordGame()
{
    auto board = make_shared<Word_Game_board>();
    auto ui = make_shared<WordUI>();
    auto players = ui->setup_players();
    GameEngine<char> game(board, players, ui);
    game.run();
}
void playMisereGame()
{
    auto board = make_shared<MisereBoard>();
    auto ui = make_shared<MisereConsoleUI>();
    auto players = ui->setup_players();
    GameEngine<char> game(board, players, ui);
    game.run();
}
void playDiamGame()
{
    auto board = make_shared<DiamondBoard>();
    auto ui = make_shared<DiamondConsoleUI>();
    auto players = ui->setup_players();
    GameEngine<char> game(board, players, ui);
    game.run();
}
void playPyramidGame()
{
    auto board = make_shared<PyramidBoard>();
    auto ui = make_shared<PyramidConsoleUI>();
    auto players = ui->setup_players();
    GameEngine<char> game(board, players, ui);
    game.run();
}
void PlayObsGame()
{
    auto board = make_shared<ObstaclesBoard>();
    auto ui = make_shared<ObstaclesConsoleUI>();
    auto players = ui->setup_players();
    GameEngine<char> game(board, players, ui);
    game.run();
}
void PlaySUS()
{
    auto board = make_shared<SUSBoard>();
    auto ui = make_shared<SUSConsoleUI>();
    auto players = ui->setup_players();
    GameEngine<char> game(board, players, ui);
    game.run();
}

void PlayFourinRow()
{
    auto board = make_shared<FourBoard>();
    auto ui = make_shared<FourConsoleUI>();
    auto players = ui->setup_players();
    GameEngine<char> game(board, players, ui);
    game.run();
}
void PlayFour_BY_Four()
{
    auto board = make_shared<FourByFourBoard>();
    auto ui = make_shared<FourByFourConsoleUI>();
    auto players = ui->setup_players();
    GameEngine<char> game(board, players, ui);
    game.run();
}

void clearInputBuffer()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
int main()
{
    int gameNO;
    do
    {
        gameMenu();
        if (!(cin >> gameNO))
        {

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a number from 1 to 7.\n";
            gameNO = 0;
            continue;
        }
        switch (gameNO)
        {
        case 1:
        {
            PlaySUS();
            break;
        }
        case 2:
        {

            PlayFourinRow();
            break;
        }
        case 3:
        {
            playFiveByFiveGame();
            break;
        }
        case 4:
        {
            playWordGame();
            break;
        }
        case 5:

        {
            playMisereGame();
            break;
        }
        case 6:
        {
            playDiamGame();
            break;
        }
        case 7:
        {
            PlayFour_BY_Four();
            break;
        }
        case 8:
        {
            playPyramidGame();
            break;
        }
        case 9:
        {
            playNumericalGame();
            break;
        }
        case 10:
        {
            PlayObsGame();
            break;
        }
        case 11:
        {
            playMemoryGame();
            break;
        }
        }
    } while (gameNO != 3);
    return 0;
}
