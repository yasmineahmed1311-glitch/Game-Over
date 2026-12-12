#pragma once

#include "BoardGame_Framework.h"

using namespace bgf;
using namespace std;

class FourByFourBoard : public Board<char> {
    private:
        char blank_symbol = ' ';

        void setup_initial_peices();

        bool is_cell_empty(int x, int y) const;
        bool is_player_piece(int x, int y, char symbol) const;
        bool is_horizontal_adjacent(int x1, int y1, int x2, int y2) const;
        bool is_vertical_adjacent(int x1, int y1, int x2, int y2) const;
        bool is_valid_step_move(int x1, int y1, int x2, int y2, char symbol) const;

        bool check_rows(char symbol) const;
        bool check_cols(char symbol) const;
        bool check_diagonals(char symbol) const;
    public:
        FourByFourBoard() ;

        bool update_board(const Move<char>& move) override;
        bool is_win(const Player<char>& player) const override;
        bool is_draw(const Player<char>& player) const override;
        vector<Move<char>> get_valid_moves(char symbol) const override;
};

class FourByFourConsoleUI : public ConsoleUI<char> {
    public:
        FourByFourConsoleUI() : ConsoleUI<char>(4) {};

        array<shared_ptr<Player<char>>, 2> setup_players() override;
        virtual optional<Move<char>> get_human_move(const Player<char>& player) override;
};

class FourByFourSmartAI : public Player<char> {
    public:
        FourByFourSmartAI(std::string name, char symbol)
            : Player<char>(name, symbol, PlayerType::AI) {}

        optional<Move<char>> choose_move() override;
};