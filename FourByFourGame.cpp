#include "FourByFourGame.h"

FourByFourBoard::FourByFourBoard() : Board<char>(4, 4, ' ') {
    setup_initial_peices();
}

void FourByFourBoard::setup_initial_peices() {
    board[0][0] = 'X';
    board[0][3] = 'X';
    board[3][0] = 'X';
    board[3][2] = 'X';

    board[0][1] = 'O';
    board[0][2] = 'O';
    board[3][1] = 'O';
    board[3][3] = 'O';
}

bool FourByFourBoard::is_cell_empty(int x, int y) const {
    return in_bounds(x, y) && board[x][y] == blank_symbol;
}

bool FourByFourBoard::is_player_piece(int x, int y, char symbol) const {
    return in_bounds(x, y) && board[x][y] == symbol;
}

bool FourByFourBoard::is_horizontal_adjacent(int x1, int y1, int x2, int y2) const {
    return (x1 == x2) && (abs(y1 - y2) == 1);
}

bool FourByFourBoard::is_vertical_adjacent(int x1, int y1, int x2, int y2) const {
    return (y1 == y2) && (abs(x1 - x2) == 1);
}

bool FourByFourBoard::is_valid_step_move(int x1, int y1, int x2, int y2, char symbol) const {
    if (!in_bounds(x1, y1) || !in_bounds(x2, y2)) {
        return false;
    }
    if (board[x1][y1] != symbol) {
        return false;
    }
    if (board[x2][y2] != blank_symbol) {
        return false;
    }
    return is_horizontal_adjacent(x1, y1, x2, y2) || is_vertical_adjacent(x1, y1, x2, y2);
}

bool FourByFourBoard::check_rows(char symbol) const {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns - 2; ++j) {
            if (board[i][j] == symbol &&
                board[i][j + 1] == symbol &&
                board[i][j + 2] == symbol) {
                return true;
            }
        }
    }
    return false;
}

bool FourByFourBoard::check_cols(char symbol) const {
    for (int j = 0; j < columns; ++j) {
        for (int i = 0; i < rows - 2; ++i) {
            if (board[i][j] == symbol &&
                board[i + 1][j] == symbol &&
                board[i + 2][j] == symbol) {
                return true;
            }
        }
    }
    return false;
}

bool FourByFourBoard::check_diagonals(char symbol) const {
    // Check for diagonals of length 3 in a 4x4 board
    //from top-left to bottom-right
    for (int i = 0; i <= 1; ++i) {
        for (int j = 0; j <= 1; ++j) {
            if (board[i][j] == symbol &&
                board[i + 1][j + 1] == symbol &&
                board[i + 2][j + 2] == symbol) {
                return true;
            }
        }
    }
    //from top-right to bottom-left
    for (int i = 0; i <= 1; ++i) {
        for (int j = 2; j < columns; ++j) {
            if (board[i][j] == symbol &&
                board[i + 1][j - 1] == symbol &&
                board[i + 2][j - 2] == symbol) {
                return true;
            }
        }
    }
    return false;
}

bool FourByFourBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y) || !is_cell_empty(x, y)) {
        return false;
    }
    if (!move.has_origin()) {
        return false; // For this game, moves must have an origin (step moves)
    }

    auto [from_x, from_y] = move.get_origin().value();
    if (!in_bounds(from_x, from_y) || !is_player_piece(from_x, from_y, symbol)) {
        return false;
    }
    if (!is_valid_step_move(from_x, from_y, x, y, symbol)) {
            return false;
        }
    board[from_x][from_y] = blank_symbol; // Clear the original position
    board[x][y] = symbol;
    n_moves++;
    return true;
}

bool FourByFourBoard::is_win(const Player<char>& player) const {
    char symbol = player.get_symbol();
    return check_rows(symbol) || check_cols(symbol) || check_diagonals(symbol);
}

bool FourByFourBoard::is_draw(const Player<char>& player) const {
    if (is_win(player) || !get_valid_moves(player.get_symbol()).empty()) {
        return false;
    }
    return true; // No valid moves left
}

vector<Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> valid_moves;
    int dx[4] = { -1, 1, 0, 0 }; // Up, Down, Left, Right
    int dy[4] = { 0, 0, -1, 1 };

    for (int x = 0; x < rows; ++x) {
        for (int y = 0; y < columns; ++y) {
            if (is_player_piece(x, y, symbol)) {
                for (int dir = 0; dir < 4; ++dir) {
                    int new_x = x + dx[dir];
                    int new_y = y + dy[dir];
                    if (is_valid_step_move(x, y, new_x, new_y, symbol)) {
                        valid_moves.emplace_back(new_x, new_y, symbol, x, y);
                    }
                }
            }
        }
    }
    return valid_moves;
}

optional<Move<char>> FourByFourSmartAI::choose_move() {
    const Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::vector<Move<char>> moves = board->get_valid_moves(this->get_symbol());
    if (moves.empty()) return std::nullopt;

    // Simple AI: just pick the first valid move
    return moves[0];
}

FourByFourConsoleUI::FourByFourConsoleUI() : ConsoleUI<char>(2) {}

array<shared_ptr<Player<char>>, 2> FourByFourConsoleUI::setup_players() {
    array<shared_ptr<Player<char>>, 2> players;

    for (int i = 0; i < 2; ++i) {
        std::string label = (i == 0) ? "Player 1" : "Player 2";
        std::string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);
        char symbol = (i == 0) ? 'X' : 'O';

        if (type == PlayerType::HUMAN) {
            players[i] = std::make_shared<Player<char>>(name, symbol, type);
        }
        else if (type == PlayerType::RANDOM) {
            players[i] = std::make_shared<RandomPlayer<char>>(name, symbol);
        }
        else if (type == PlayerType::AI) {
            players[i] = std::make_shared<FourByFourSmartAI>(name, symbol);
        }
    }

    return players;
}

optional<Move<char>> FourByFourConsoleUI::get_human_move(const Player<char>& player) {
    int x1, y1, x2, y2;
    std::cout << player.get_name() << " (" << player.get_symbol() << "), enter your move (from row and column, then to row and column): ";
    while (!(std::cin >> x1 >> y1 >> x2 >> y2) || !player.get_board_ptr()->in_bounds(x1, y1) || !player.get_board_ptr()->in_bounds(x2, y2)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two integers for row and column: ";
    }
    return Move<char>(x2, y2, player.get_symbol(), x1, y1);
}