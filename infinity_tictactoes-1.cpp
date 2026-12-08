#include "infinity_tictactoes.h"
#include <iostream>
using namespace std;

infinity_tictactoes_Board::infinity_tictactoes_Board() : bgf::Board<char>(3, 3, '.') {}

bool infinity_tictactoes_Board::check_win(char s) const {
for (int i = 0; i < 3; i++) {
  if (board[i][0] == s && board[i][1] == s && board[i][2] == s) return true;
  if (board[0][i] == s && board[1][i] == s && board[2][i] == s) return true;
}
if (board[0][0] == s && board[1][1] == s && board[2][2] == s) return true;
if (board[0][2] == s && board[1][1] == s && board[2][0] == s) return true;
return false;
}

bool infinity_tictactoes_Board::update_board(const bgf::Move<char>& move) {
int x = move.get_x();
int y = move.get_y();
char s = move.get_symbol();
if (!in_bounds(x, y) || board[x][y] != '.')
  return false;
board[x][y] = s;
n_moves++;
moves_list.push_back({x, y});
if (check_win(s)) {
  winner = s;
  return true;
}
if (n_moves > 6) {
  int ox = moves_list[0].first;
  int oy = moves_list[0].second;
  moves_list.erase(moves_list.begin());
  board[ox][oy] = '.';
}
return true;
}

bool infinity_tictactoes_Board::is_win(const bgf::Player<char>& player) const {
return winner == player.get_symbol() || check_win(player.get_symbol());
}

bool infinity_tictactoes_Board::is_draw(const bgf::Player<char>& player) const {
return false;
}

vector<bgf::Move<char>> infinity_tictactoes_Board::get_valid_moves(char symbol) const {
vector<bgf::Move<char>> moves;
for (int i = 0; i < 3; i++) {
  for (int j = 0; j < 3; j++) {
    if (board[i][j] == '.')
      moves.push_back(bgf::Move<char>(i, j, symbol));
  }
}
return moves;
}

infinity_tictactoes_UI::infinity_tictactoes_UI() : bgf::ConsoleUI<char>(3) {}

array<shared_ptr<bgf::Player<char>>, 2> infinity_tictactoes_UI::setup_players() {
cout << "\nInfinity Tic-Tac-Toe\n";
cout << "After 6 moves, oldest piece disappears.\n\n";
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

optional<bgf::Move<char>> infinity_tictactoes_UI::get_human_move(const bgf::Player<char>& player) {
int x, y;
cout << player.get_name() << " (" << player.get_symbol() << ") enter row and col (0-2): ";
while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
  cin.clear();
  cin.ignore(10000, '\n');
  cout << "Invalid, enter row and col (0-2): ";
}
return bgf::Move<char>(x, y, player.get_symbol());
}
