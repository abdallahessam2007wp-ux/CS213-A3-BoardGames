#pragma once
#include "BoardGame_Framework.h"
#include "SmartAI.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>
using namespace std;

class PyramidBoard : public bgf::Board<char> {
bool has_three(char s) const;
public:
PyramidBoard();
bool is_valid_cell(int x, int y) const;
bool update_board(const bgf::Move<char>& move) override;
bool is_win(const bgf::Player<char>& player) const override;
bool is_draw(const bgf::Player<char>& player) const override;
unique_ptr<bgf::Board<char>> clone() const override;
vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class PyramidConsoleUI : public bgf::ConsoleUI<char> {
public:
PyramidConsoleUI();
array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

