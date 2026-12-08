#include<iostream>
#include "NumericalGame.h"
#include "Memory_Game.h"
#include<limits>
using namespace std;
void gameMenu() {
    cout << "-------- Welcome to the our Game Menu! -------------" << endl;
    cout << "Choose the game" << endl;
    cout << "1.Numerical Tic Tac Toe" << endl;
    cout << "2.Memory Tic Tac Toe" << endl;
    cout << "3. Exit" << endl;
}
void playNumericalGame() {
    auto board = make_shared<NumericalBoard>();
    auto ui = make_shared<NumericalConsoleUI>();
    auto players = ui->setup_players();
    GameEngine<int> game(board, players, ui);
    game.run();
}

void playMemoryGame() {
    auto board = make_shared<MemoryBoard>();
    auto ui = make_shared<MemoryConsoleUI>();
    auto players = ui->setup_players();
    GameEngine<char> game(board, players, ui);
    game.run();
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
            cout << "Please enter a number from 1 to 3.\n";
            gameNO = 0;
            continue;
        }
        switch (gameNO)
        {
            case 1:
            {
                playNumericalGame();
                break;
            }
            case 2:
            {

                playMemoryGame();
                break;
            }
            case 3:
                cout << "Exiting the game. Goodbye!" << endl;
                break;
            default:
                cout << "Invalid option. Please try again." << endl;
                break;
        }
    } while (gameNO != 3);
return 0;
}

