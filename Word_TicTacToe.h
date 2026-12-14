#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <string>
#include <unordered_set>
#include <vector>
class WordTicTacToeBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    std::unordered_set<std::string> dictionary;
    int last_x = -1;
    int last_y = -1;
    bool last_move_forms_word() const;
    void load_dictionary(const std::string& filename);
public:
    explicit WordTicTacToeBoard(const std::string& dictionary_file = "dic.txt");
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};
class WordRandomPlayer : public bgf::RandomPlayer<char> {
public:
    WordRandomPlayer(std::string name, char player_symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};
class WordTicTacToeConsoleUI : public bgf::ConsoleUI<char> {
public:
    WordTicTacToeConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
