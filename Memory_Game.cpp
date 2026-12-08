#include "Memory_Game.h"
#include <iostream>
#include <limits>
using namespace std;

MemoryBoard::MemoryBoard() : bgf::Board<char>(3, 3, ' ') {}

bool MemoryBoard::update_board(const bgf::Move<char>& move) {
int x = move.get_x();
int y = move.get_y();
if (!in_bounds(x, y) || board[x][y] != ' ')
  return false;
board[x][y] = move.get_symbol();
n_moves++;
return true;
}

bool MemoryBoard::check_win(char s) const {
for (int i = 0; i < 3; i++) {
  if (board[i][0] == s && board[i][1] == s && board[i][2] == s) return true;
  if (board[0][i] == s && board[1][i] == s && board[2][i] == s) return true;
}
if (board[0][0] == s && board[1][1] == s && board[2][2] == s) return true;
if (board[0][2] == s && board[1][1] == s && board[2][0] == s) return true;
return false;
}

bool MemoryBoard::is_win(const bgf::Player<char>& player) const {
return check_win(player.get_symbol());
}

bool MemoryBoard::is_draw(const bgf::Player<char>& player) const {
return n_moves == 9 && !is_win(player);
}

vector<bgf::Move<char>> MemoryBoard::get_valid_moves(char symbol) const {
vector<bgf::Move<char>> moves;
for (int i = 0; i < 3; i++) {
  for (int j = 0; j < 3; j++) {
    if (board[i][j] == ' ')
      moves.push_back(bgf::Move<char>(i, j, symbol));
  }
}
return moves;
}

vector<vector<char>> MemoryBoard::get_display_matrix() const {
if (check_win('X') || check_win('O') || n_moves == 9)
  return board;
vector<vector<char>> shown = board;
for (int i = 0; i < 3; i++) {
  for (int j = 0; j < 3; j++) {
    if (shown[i][j] != ' ')
      shown[i][j] = '#';
  }
}
return shown;
}

MemoryConsoleUI::MemoryConsoleUI() : bgf::ConsoleUI<char>(3) {}

array<shared_ptr<bgf::Player<char>>, 2> MemoryConsoleUI::setup_players() {
cout << "\nMemory Tic-Tac-Toe\n";
cout << "Marks are hidden with '#'.\n\n";
array<shared_ptr<bgf::Player<char>>, 2> players;
char sym[2] = {'X', 'O'};
for (int i = 0; i < 2; i++) {
  string label = string("Player ") + sym[i];
  string name = prompt_player_name(label);
  int c;
  cout << "1. Human\n2. Random Computer\nChoose: ";
  while (!(cin >> c) || (c != 1 && c != 2)) {
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "Enter 1 or 2: ";
  }
  if (c == 1)
    players[i] = make_shared<bgf::Player<char>>(name, sym[i], bgf::PlayerType::HUMAN);
  else
    players[i] = make_shared<bgf::RandomPlayer<char>>(name, sym[i]);
}
return players;
}

optional<bgf::Move<char>> MemoryConsoleUI::get_human_move(const bgf::Player<char>& player) {
int x, y;
cout << player.get_name() << " (" << player.get_symbol() << ") enter row and col (0-2): ";
while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
  cin.clear();
  cin.ignore(10000, '\n');
  cout << "Invalid, enter row and col (0-2): ";
}
return bgf::Move<char>(x, y, player.get_symbol());
}
