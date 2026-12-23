#include "ObstaclesGame.h"

ObstaclesBoard::ObstaclesBoard() : Board<char>(6, 6, ' ') {
    srand(static_cast<unsigned int>(time(nullptr)));
}

bool ObstaclesBoard::is_cell_empty(int x, int y) const {
    return in_bounds(x, y) && board[x][y] == blank_symbol;
}

bool ObstaclesBoard::has_empty_cell() const {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (is_cell_empty(i, j)) {
                return true;
            }
        }
    }
    return false;
}

void ObstaclesBoard::add_one_obstacle() {
    if (!has_empty_cell()) return;

    int r = rand() % rows;
    int c = rand() % columns;

    while (!is_cell_empty(r, c)) {
        r = rand() % rows;
        c = rand() % columns;
    }
    board[r][c] = obstacle_symbol;
}

void ObstaclesBoard::add_round_obstacles() {
    for (int i = 0; i < 2; ++i) {
        add_one_obstacle();
    }
}

bool ObstaclesBoard::check_rows(char symbol) const {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j <= 2; j++) {
            if (board[i][j] == symbol &&
                board[i][j + 1] == symbol &&
                board[i][j + 2] == symbol &&
                board[i][j + 3] == symbol) {
                return true;
            }
        }
    }
    return false;
}

bool ObstaclesBoard::check_columns(char symbol) const {
    for (int j = 0; j < columns; j++) {
        for (int i = 0; i <= 2; i++) {
            if (board[i][j] == symbol &&
                board[i + 1][j] == symbol &&
                board[i + 2][j] == symbol &&
                board[i + 3][j] == symbol) {
                return true;
            }
        }
    }
    return false;
}

bool ObstaclesBoard::check_diagonals(char symbol) const {
    // Check for diagonals from top-left to bottom-right
    for (int i = 0; i <= 2; i++) {
        for (int j = 0; j <= 2; j++) {
            if (board[i][j] == symbol &&
                board[i + 1][j + 1] == symbol &&
                board[i + 2][j + 2] == symbol &&
                board[i + 3][j + 3] == symbol) {
                return true;
            }
        }
    }
    // Check for diagonals from top-right to bottom-left
    for (int i = 0; i <= 2; i++) {
        for (int j = 3; j < columns; j++) {
            if (board[i][j] == symbol &&
                board[i + 1][j - 1] == symbol &&
                board[i + 2][j - 2] == symbol &&
                board[i + 3][j - 3] == symbol) {
                return true;
            }
        }
    }

    return false;
}

bool ObstaclesBoard::check_win(char symbol) const {
    return check_rows(symbol) || check_columns(symbol) || check_diagonals(symbol);
}

bool ObstaclesBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y) || !is_cell_empty(x, y)) {
        return false;
    }

    board[x][y] = symbol;
    n_moves++;
    obstacle_count++;

   if (!check_win(symbol) && obstacle_count == 2) {
        add_round_obstacles();
        obstacle_count = 0;
       
    }

    return true;
}

bool ObstaclesBoard::is_win(const Player<char>& player) const {
    return check_win(player.get_symbol());
}

bool ObstaclesBoard::is_draw(const Player<char>& player) const {
    return !has_empty_cell() && !check_win(player.get_symbol());
}

vector<Move<char>> ObstaclesBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> valid_moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (is_cell_empty(i, j)) {
                valid_moves.emplace_back(i, j, symbol);
            }
        }
    }
    return valid_moves;
}

ObstaclesConsoleUI::ObstaclesConsoleUI() : ConsoleUI<char>(2) {}

array<shared_ptr<Player<char>>, 2> ObstaclesConsoleUI::setup_players() {
    array<shared_ptr<Player<char>>, 2> players;

    for (int i = 0; i < 2; ++i) {
        string label = (i == 0) ? "Player 1" : "Player 2";
        string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);
        char symbol = (i == 0) ? 'X' : 'O';

        if (type == PlayerType::HUMAN) {
            players[i] = make_shared<Player<char>>(name, symbol, type);
        }
        else {
            players[i] = make_shared<RandomPlayer<char>>(name, symbol);
        }
    }
    return players;
}

optional<Move<char>> ObstaclesConsoleUI::get_human_move(const Player<char>& player) {
    int x, y;
    std::cout << player.get_name() << " (" << player.get_symbol() << "), enter your move (row and column): ";
    if (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return Move<char>(x, y, player.get_symbol());
}
