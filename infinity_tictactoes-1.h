#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <utility>
#include <vector>

class infinity_tictactoes_Board : public bgf::Board<char> {
std::vector<std::pair<int, int>> moves_list;
char winner = '.';
bool check_win(char s) const;
public:
infinity_tictactoes_Board();
bool update_board(const bgf::Move<char>& move) override;
bool is_win(const bgf::Player<char>& player) const override;
bool is_draw(const bgf::Player<char>& player) const override;
std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class infinity_tictactoes_UI : public bgf::ConsoleUI<char> {
public:
infinity_tictactoes_UI();
std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
