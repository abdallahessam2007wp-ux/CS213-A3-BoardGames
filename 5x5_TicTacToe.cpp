#include "5x5_TicTacToe.h"
#include <iostream>
#include <limits>
FiveByFiveBoard::FiveByFiveBoard()
    : bgf::Board<char>(5, 5, BLANK) {}
bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    const int x = move.get_x();
    const int y = move.get_y();
    const char symbol = move.get_symbol();
    if (!in_bounds(x, y) || board[x][y] != BLANK)
        return false;
    if (symbol != 'X' && symbol != 'O')
        return false;
    if (n_moves >= 24)
        return false;
    board[x][y] = symbol;
    ++n_moves;
    return true;
}
int FiveByFiveBoard::count_threes(char symbol) const {
    static const int directions[4][2] = {
        {0, 1}, {1, 0}, {1, 1}, {1, -1}
    };
    int total = 0;
    for (int x = 0; x < rows; ++x) {
        for (int y = 0; y < columns; ++y) {
            if (board[x][y] != symbol)
                continue;
            for (const auto& direction : directions) {
                const int end_x = x + 2 * direction[0];
                const int end_y = y + 2 * direction[1];
                if (!in_bounds(end_x, end_y))
                    continue;
                if (board[x + direction[0]][y + direction[1]] == symbol &&
                    board[end_x][end_y] == symbol) {
                    ++total;
                }
            }
        }
    }
    return total;
}
bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves != 24)
        return false;
    const char mine = player.get_symbol();
    const char opponent = (mine == 'X') ? 'O' : 'X';
    return count_threes(mine) > count_threes(opponent);
}
bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves != 24)
        return false;
    const char mine = player.get_symbol();
    const char opponent = (mine == 'X') ? 'O' : 'X';
    return count_threes(mine) < count_threes(opponent);
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves != 24)
        return false;
    const char mine = player.get_symbol();
    const char opponent = (mine == 'X') ? 'O' : 'X';
    return count_threes(mine) == count_threes(opponent);
}
std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (n_moves >= 24)
        return moves;
    moves.reserve(24 - n_moves);
    for (int x = 0; x < rows; ++x) {
        for (int y = 0; y < columns; ++y) {
            if (board[x][y] == BLANK)
                moves.emplace_back(x, y, symbol);
        }
    }
    return moves;
}
FiveByFiveConsoleUI::FiveByFiveConsoleUI()
    : bgf::ConsoleUI<char>(3) {}
std::array<std::shared_ptr<bgf::Player<char>>, 2>
FiveByFiveConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM)
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        if (type == bgf::PlayerType::AI) {
            display_message("No smart AI is implemented for 5x5 yet. Using Random Computer.");
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };
    return { create_player("Player X", 'X'), create_player("Player O", 'O') };
}
std::optional<bgf::Move<char>>
FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int row, column;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0 to 4): ";
    while (!(std::cin >> row >> column) || row < 0 || row >= 5 || column < 0 || column >= 5) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter two numbers from 0 to 4: ";
    }
    return bgf::Move<char>(row, column, player.get_symbol());
}
