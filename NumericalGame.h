#pragma once

#include "BoardGame_Framework.h"

using namespace std;
using namespace bgf;

class NumericalBoard : public Board<int> {
    private:
        bool used[10];
       
        bool check_sum_15(int a, int b, int c) const;
        bool check_rows() const;
        bool check_cols() const;
        bool check_diagonals() const;
    public:
        NumericalBoard();
        bool update_board(const Move<int>& move) override;
        bool is_win(const Player<int>& player) const override;
        bool is_draw(const Player<int>& player) const override;
        vector<Move<int>> get_valid_moves(int symbol) const override;
         virtual bool is_cell_empty(int x, int y) const;
        virtual bool is_number_valid(int num) const;
        virtual bool is_turn_number_valid(int num, int symbol) const;
} ;

  
 class NumericalConsoleUI : public ConsoleUI<int> {
   
    public:
        NumericalConsoleUI();
        array<shared_ptr<Player<int>>, 2> setup_players() override;
            array<shared_ptr<Player<int>>, 2> players;
            optional<Move<int>> get_human_move(const Player<int>& player) override;
 };
 
