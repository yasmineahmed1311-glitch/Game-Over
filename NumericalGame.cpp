#include "NumericalGame.h"

using namespace std;
using namespace bgf;

NumericalBoard::NumericalBoard() : Board<int>(3, 3, 0) {
    for (int i = 0; i < 10; ++i) {
        used[i] = false;
    }
}

bool NumericalBoard::is_cell_empty(int x, int y) const {
    if (in_bounds(x, y) && board[x][y] == 0) {
        return true;
    }
    return false;
}

bool NumericalBoard::is_number_valid(int num) const {
    if (num >= 1 && num <= 9 && !used[num]) {
        return true;
    }
    return false;
}

bool NumericalBoard::is_turn_number_valid(int num, int symbol) const {
    if (symbol == 1) { 
        if (num % 2 != 0) {
            return true;
        }
        return false;
    } else if (symbol == 2) {
        if (num % 2 == 0) {
            return true;
        }
        return false;
    }
    return false;
}

bool NumericalBoard::check_sum_15(int a, int b, int c) const {
    if (a != 0 && b != 0 && c != 0 && (a + b + c == 15)) {
        return true;
    }
    return false;
}

bool NumericalBoard::check_rows() const {
    for (int i = 0; i < rows; ++i) {
        if (check_sum_15(board[i][0], board[i][1], board[i][2])) {
            return true;
        }
    }
    return false;
}

bool NumericalBoard::check_cols() const {
    for (int j = 0; j < columns; ++j) {
        if (check_sum_15(board[0][j], board[1][j], board[2][j])) {
            return true;
        }
    }
    return false;
}

bool NumericalBoard::check_diagonals() const {
    if (check_sum_15(board[0][0], board[1][1], board[2][2])) {
        return true;
    }
    if (check_sum_15(board[0][2], board[1][1], board[2][0])) {
        return true;
    }
    return false;
}

bool NumericalBoard::update_board(const Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int num = move.get_symbol();

    bool is_odd_turn = (n_moves % 2 == 0); 
    bool is_even_turn = !is_odd_turn;
    
    bool is_odd_number = (num % 2 != 0);
    bool is_even_number = !is_odd_number;


    if (!is_cell_empty(x, y) || !is_number_valid(num)) {
        return false;
    }

    if ((is_odd_turn && !is_odd_number) || (is_even_turn && !is_even_number)) {
        return false;
    }

    board[x][y] = num;
    used[num] = true;
    n_moves++;
    return true;
}

bool NumericalBoard::is_win(const Player<int>& player) const {
    if (check_rows() || check_cols() || check_diagonals()) {
        return true;
    }
    return false;
}

bool NumericalBoard::is_draw(const Player<int>& player) const {
    if (n_moves == 9 && !is_win(player)) {
        return true;
    }
    return false;
}

vector<Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    vector<Move<int>> valid_moves;
    for (int x = 0; x < rows; ++x) {
        for (int y = 0; y < columns; ++y) {
            if (is_cell_empty(x, y)) {
                for (int num = 1; num <= 9; ++num) {
                    if (is_number_valid(num) && is_turn_number_valid(num, symbol)) {
                        valid_moves.emplace_back(x, y, num);
                    }
                }
            }
        }
    }
    return valid_moves;
}

NumericalConsoleUI::NumericalConsoleUI() : ConsoleUI<int>(3) {};



array<shared_ptr<Player<int>>, 2> NumericalConsoleUI::setup_players() {
    string name1 = prompt_player_name("Player 1 (Odd)");
    PlayerType type1 = prompt_player_type("Player 1 (Odd)");
    string name2 = prompt_player_name("Player 2 (Even)");
    PlayerType type2 = prompt_player_type("Player 2 (Even)");
   auto make_player = [](const string& name, int symbol, PlayerType type) -> shared_ptr<Player<int>> {
    if (type == PlayerType::HUMAN)
        return make_shared<Player<int>>(name, symbol, type);
    return make_shared<RandomPlayer<int>>(name, symbol); 
};
    return {make_player(name1, 1, type1), make_player(name2, 2, type2)};
}

optional<Move<int>>NumericalConsoleUI::get_human_move(const Player<int>& player) {
    int x, y, num;
    const NumericalBoard* numerical_board = dynamic_cast<const NumericalBoard*>(player.get_board_ptr());
    if (!numerical_board) {
        return nullopt;
    }

    bool available_numbers[10] = {};
    bool available_cells[3][3] = {};
    for (const auto& move : numerical_board->get_valid_moves(player.get_symbol())) {
        available_numbers[move.get_symbol()] = true;
        available_cells[move.get_x()][move.get_y()] = true;
    }
    cout << "Available numbers for Player " << (player.get_symbol() == 1 ? "1 (Odd)" : "2 (Even)") << ": ";
    for (int available_num = 1; available_num <= 9; ++available_num) {
        if (available_numbers[available_num]) {
            cout << available_num << " ";
        }
    }
    cout << endl;
    cout << player.get_name() << "'s turn. Enter row (0-2), column (0-2), and number: ";
    while (!(cin >> x >> y >> num) || !numerical_board->in_bounds(x, y)
        || !numerical_board->is_cell_empty(x, y)
        || !numerical_board->is_number_valid(num)
        || !numerical_board->is_turn_number_valid(num, player.get_symbol())) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter row (0-2), column (0-2), and a valid number: ";
    }
    return Move<int>(x, y, num);
}
