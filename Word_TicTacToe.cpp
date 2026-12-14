#include "Word_TicTacToe.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
WordTicTacToeBoard::WordTicTacToeBoard(const std::string& dictionary_file)
    : bgf::Board<char>(3, 3, BLANK) {
    load_dictionary(dictionary_file);
}
void WordTicTacToeBoard::load_dictionary(const std::string& filename) {
    std::ifstream file(filename);
    if (!file)
        throw std::runtime_error("Could not open dictionary file: " + filename +
                                 ". Keep dic.txt in the program's working directory.");
    std::string word;
    while (std::getline(file, word)) {
        word.erase(std::remove_if(word.begin(), word.end(),
            [](unsigned char ch) { return std::isspace(ch) != 0; }), word.end());
        std::transform(word.begin(), word.end(), word.begin(),
            [](unsigned char ch) { return static_cast<char>(std::toupper(ch)); });
        if (word.size() == 3 &&
            std::all_of(word.begin(), word.end(),
                [](unsigned char ch) { return ch >= 'A' && ch <= 'Z'; })) {
            dictionary.insert(word);
        }
    }
    if (dictionary.empty())
        throw std::runtime_error("The dictionary file contains no valid three-letter words.");
}
bool WordTicTacToeBoard::update_board(const bgf::Move<char>& move) {
    const int x = move.get_x();
    const int y = move.get_y();
    const char letter = static_cast<char>(std::toupper(
        static_cast<unsigned char>(move.get_symbol())));
    if (!in_bounds(x, y) || board[x][y] != BLANK || n_moves >= 9)
        return false;
    if (letter < 'A' || letter > 'Z')
        return false;
    board[x][y] = letter;
    last_x = x;
    last_y = y;
    ++n_moves;
    return true;
}
bool WordTicTacToeBoard::last_move_forms_word() const {
    if (last_x < 0 || last_y < 0)
        return false;
    static const int directions[4][2] = {
        {0, 1}, {1, 0}, {1, 1}, {1, -1}
    };
    for (const auto& direction : directions) {
        // The last placed letter may occupy position 0, 1, or 2 in a word.
        for (int position = 0; position < 3; ++position) {
            const int start_x = last_x - position * direction[0];
            const int start_y = last_y - position * direction[1];
            const int end_x = start_x + 2 * direction[0];
            const int end_y = start_y + 2 * direction[1];
            if (!in_bounds(start_x, start_y) || !in_bounds(end_x, end_y))
                continue;
            std::string candidate;
            candidate.reserve(3);
            for (int offset = 0; offset < 3; ++offset) {
                candidate.push_back(board[start_x + offset * direction[0]]
                                         [start_y + offset * direction[1]]);
            }
            if (dictionary.find(candidate) != dictionary.end())
                return true;
        }
    }
    return false;
}
bool WordTicTacToeBoard::is_win(const bgf::Player<char>& /*player*/) const {
    return last_move_forms_word();
}
bool WordTicTacToeBoard::is_draw(const bgf::Player<char>& /*player*/) const {
    return n_moves == 9 && !last_move_forms_word();
}
std::unique_ptr<bgf::Board<char>> WordTicTacToeBoard::clone() const {
    return std::make_unique<WordTicTacToeBoard>(*this);
}
std::vector<bgf::Move<char>> WordTicTacToeBoard::get_valid_moves(char /*symbol*/) const {
    std::vector<bgf::Move<char>> moves;
    if (n_moves >= 9)
        return moves;
    moves.reserve((9 - n_moves) * 26);
    for (int x = 0; x < rows; ++x) {
        for (int y = 0; y < columns; ++y) {
            if (board[x][y] == BLANK) {
                for (char letter = 'A'; letter <= 'Z'; ++letter)
                    moves.emplace_back(x, y, letter);
            }
        }
    }
    return moves;
}
WordRandomPlayer::WordRandomPlayer(std::string name, char player_symbol)
    : bgf::RandomPlayer<char>(std::move(name), player_symbol) {}

std::optional<bgf::Move<char>> WordRandomPlayer::choose_move() {
    const bgf::Board<char>* current_board = this->get_board_ptr();
    if (!current_board)
        return std::nullopt;

    const auto moves = current_board->get_valid_moves(this->get_symbol());
    if (moves.empty())
        return std::nullopt;
    static thread_local std::mt19937 generator{ std::random_device{}() };
    std::uniform_int_distribution<std::size_t> distribution(0, moves.size() - 1);
    return moves[distribution(generator)];
}

WordTicTacToeConsoleUI::WordTicTacToeConsoleUI()
    : bgf::ConsoleUI<char>(3) {}
std::array<std::shared_ptr<bgf::Player<char>>, 2>
WordTicTacToeConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char player_symbol)
        -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        if (type == bgf::PlayerType::RANDOM)
            return std::make_shared<WordRandomPlayer>(name, player_symbol);
        if (type == bgf::PlayerType::AI) {
            display_message("No smart AI is implemented for Word Tic-Tac-Toe yet. Using Random Computer.");
            return std::make_shared<WordRandomPlayer>(name, player_symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, player_symbol, bgf::PlayerType::HUMAN);
    };
    return { create_player("Player 1", 'X'), create_player("Player 2", 'O') };
}
std::optional<bgf::Move<char>>
WordTicTacToeConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int row, column;
    char letter;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row, column (0 to 2), and a letter (A-Z): ";
    while (!(std::cin >> row >> column >> letter) ||
           row < 0 || row >= 3 || column < 0 || column >= 3 ||
           !std::isalpha(static_cast<unsigned char>(letter))) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row, column (0 to 2), and a letter (A-Z): ";
    }
    letter = static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));
    return bgf::Move<char>(row, column, letter);
}
