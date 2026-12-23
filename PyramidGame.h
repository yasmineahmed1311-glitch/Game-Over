#pragma once

#include "BoardGame_Framework.h"

using namespace bgf;
using namespace std;

class PyramidBoard : public Board<char> {
    private:
        char blank_symbol = ' ';
        char block_symbol = '#';

        void setup_pyramid_board();
        bool is_pyramid_cell(int x, int y) const;
        bool is_cell_empty(int x, int y) const;

        bool check_rows(char symbol) const;
        bool check_columns(char symbol) const;
        bool check_diagonal(char symbol) const;
    public:
        PyramidBoard() ;

        bool update_board(const Move<char>& move) override;
        bool is_win(const Player<char>& player) const override;
        bool is_draw(const Player<char>& player) const override;
        vector<Move<char>> get_valid_moves(char symbol) const override;
};

class PyramidConsoleUI : public ConsoleUI<char> {
    public:
        PyramidConsoleUI();

        array<shared_ptr<Player<char>>, 2> setup_players() override;
        optional<Move<char>> get_human_move(const Player<char>& player) override;
};

class PyramidSmartAI : public Player<char> {
    public:
        PyramidSmartAI(std::string name, char symbol)
            : Player<char>(name, symbol, PlayerType::AI) {}

        optional<Move<char>> choose_move() override;
};
