#pragma once
#include "BoardGame_Framework.h"

using namespace bgf;
using namespace std;

class ObstaclesBoard : public Board<char> {
private:
    char blank_symbol = ' ';
    char obstacle_symbol = '#';
    int obstacle_count = 0;
   

    bool is_cell_empty(int x, int y) const;
    bool has_empty_cell() const;

    void add_one_obstacle();
    void add_round_obstacles();

    bool check_rows(char symbol) const;
    bool check_columns(char symbol) const;
    bool check_diagonals(char symbol) const;
    bool check_win(char symbol) const;
public:
    ObstaclesBoard();

    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    vector<Move<char>> get_valid_moves(char symbol) const override;
};

class ObstaclesConsoleUI : public ConsoleUI<char> {
public:
    ObstaclesConsoleUI();

    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};

