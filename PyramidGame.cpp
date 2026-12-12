#include "PyramidGame.h"

PyramidBoard::PyramidBoard() : Board<char>(3, 5, ' ') {
    setup_pyramid_board();
}

void PyramidBoard::setup_pyramid_board() {
    for (int x = 0; x < rows; ++x) {
        for (int y = 0; y < columns; ++y) {
            if (!is_pyramid_cell(x, y)) {
                board[x][y] = block_symbol;
            }
        }
    }
    board[0][2] = blank_symbol;

    for (int y = 1; y <= 3; ++y) {
        board[1][y] = blank_symbol;
    }

    for (int y = 0; y <= 4; ++y) {
        board[2][y] = blank_symbol;
    }
}

bool PyramidBoard::is_pyramid_cell(int x, int y) const {
    if (x == 0 && y == 2) return true;
    if (x == 1 && (y >= 1 && y <= 3)) return true;
    if (x == 2 && (y >= 0 && y <= 4)) return true;
    return false;
}

bool PyramidBoard::is_cell_empty(int x, int y) const {
    if (in_bounds(x, y) && board[x][y] == blank_symbol) {
        return true;
    }
    return false;
}

bool PyramidBoard::check_rows(char symbol) const {
    if ((board[1][1] == symbol && board[1][2] == symbol && board[1][3] == symbol)||
        (board[2][0] == symbol && board[2][1] == symbol && board[2][2] == symbol)||
        (board[2][1] == symbol && board[2][2] == symbol && board[2][3] == symbol)||
        (board[2][2] == symbol && board[2][3] == symbol && board[2][4] == symbol)) {
        return true;
    }
    return false;

}

bool PyramidBoard::check_columns(char symbol) const {
    if (board[0][2] == symbol && board[1][2] == symbol && board[2][2] == symbol) return true;
    return false;
}

bool PyramidBoard::check_diagonal(char symbol) const {
    if ((board[0][2] == symbol && board[1][3] == symbol && board[2][4] == symbol)||
        (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol)) {
        return true;
    }
    return false;
}

bool PyramidBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y) || !is_cell_empty(x, y)) {
        return false;
    }
    board[x][y] = symbol;
    n_moves++;
    return true;
}

bool PyramidBoard::is_win(const Player<char>& player) const {
    char symbol = player.get_symbol();
    return check_rows(symbol) || check_columns(symbol) || check_diagonal(symbol);
}

bool PyramidBoard::is_draw(const Player<char>& player) const {
    if (is_win(player) || !get_valid_moves(player.get_symbol()).empty()) {
        return false;
    }
    return true; // No valid moves left
}

vector<Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> valid_moves;
    for (int x = 0; x < rows; ++x) {
        for (int y = 0; y < columns; ++y) {
            if (is_pyramid_cell(x, y) && is_cell_empty(x, y)) {
                valid_moves.emplace_back(x, y, symbol);
            }
        }
    }
    return valid_moves;
}

optional<Move<char>> PyramidSmartAI::choose_move() {
    const Board<char>* boardPtr = get_board_ptr();
    if (!boardPtr) return nullopt;

    vector<Move<char>> valid_moves = boardPtr->get_valid_moves(this->get_symbol());
    if (valid_moves.empty()) return nullopt;

    for (const auto& move : valid_moves) {
        unique_ptr<Board<char>> board_clone = boardPtr->clone();
        if (board_clone && board_clone->update_board(move) && board_clone->is_win(*this)) {
            return move;
        }
    }
    char symbol = (this->get_symbol() == 'X') ? 'O' : 'X';
    Player<char> opponent("Opponent", symbol, PlayerType::HUMAN);
    vector<Move<char>> opponent_moves = boardPtr->get_valid_moves(symbol);

    for (const auto& move : valid_moves) {
        unique_ptr<Board<char>> board_clone = boardPtr->clone();
        if (board_clone && board_clone->update_board(move)) {
            vector<Move<char>> opp_moves = board_clone->get_valid_moves(symbol);
            for (const auto& opp_move : opp_moves) {
                unique_ptr<Board<char>> opp_clone = board_clone->clone();
                if (move.get_x() == opp_move.get_x() && move.get_y() == opp_move.get_y()) {
                    return move; // Block opponent's winning move
                }
            }
        }
    }
    return valid_moves[0];
}

PyramidConsoleUI::PyramidConsoleUI() : ConsoleUI<char>(2) {}

array<shared_ptr<Player<char>>, 2> PyramidConsoleUI::setup_players() {
    array<shared_ptr<Player<char>>, 2> players;

    for (int i = 0; i < 2; ++i) {
        string label = (i == 0) ? "Player 1" : "Player 2";
        string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);
        char symbol = (i == 0) ? 'X' : 'O';

        if (type == PlayerType::HUMAN) {
            players[i] = make_shared<Player<char>>(name, symbol, type);
        }
        else if (type == PlayerType::RANDOM) {
            players[i] = make_shared<RandomPlayer<char>>(name, symbol);
        }
        else if (type == PlayerType::AI) {
            players[i] = make_shared<PyramidSmartAI>(name, symbol);
        }
    }

    return players;
}

optional<Move<char>> PyramidConsoleUI::get_human_move(const Player<char>& player) {
    int x, y;
    cout << player.get_name() << " (" << player.get_symbol() << "), enter your move (row and column): ";
    while (!(std::cin >> x >> y) || !player.get_board_ptr()->in_bounds(x, y)) {
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two integers for row and column: ";
    }
    return Move<char>(x, y, player.get_symbol());
}