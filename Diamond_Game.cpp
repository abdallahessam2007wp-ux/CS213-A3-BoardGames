#include "Diamond_Game.h"
#include <cmath>
#include <iostream>
using namespace std;

DiamondBoard::DiamondBoard() : bgf::Board<char>(7, 7, ' ') {
for (int i=0;i<7;i++) {
  for (int j=0;j<7;j++) {
    if (is_valid_cell(i, j)) board[i][j] = '.';
    else board[i][j] = ' ';
  }
}
}

bool DiamondBoard::is_valid_cell(int x, int y) const {
return in_bounds(x, y) && (abs(x-3)+abs(y-3) <= 3);
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
int x=move.get_x();
int y = move.get_y();
if (!is_valid_cell(x, y) || board[x][y] != '.')
  return false;
board[x][y]=move.get_symbol();
n_moves++;
return true;
}

bool DiamondBoard::has_line_in_dir(char s, int len, int dx, int dy) const {
for (int i=0;i<7;i++) {
  for (int j=0;j<7;j++) {
    if (!is_valid_cell(i, j)) continue;
    int count = 0;
    for (int k=0;k<len;k++) {
      int nx = i+k * dx;
      int ny=j + k * dy;
      if (is_valid_cell(nx, ny)&&board[nx][ny] == s) count++;
      else break;
    }
    if (count == len) return true;
  }
}
return false;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
char s=player.get_symbol();
int dirs[4][2]={{0, 1}, {1, 0}, {1, 1}, {1, -1}};
for (int d3=0;d3<4;d3++) {
  if (!has_line_in_dir(s, 3, dirs[d3][0], dirs[d3][1])) continue;
  for (int d4=0;d4<4;d4++) {
    if (d3==d4) continue;
    if (has_line_in_dir(s, 4, dirs[d4][0], dirs[d4][1])) return true;
  }
}
return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
return n_moves == 25 && !is_win(player);
}

unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
return make_unique<DiamondBoard>(*this);
}

vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
vector<bgf::Move<char>> moves;
for (int i=0;i<7;i++) {
  for (int j=0;j<7;j++) {
    if (is_valid_cell(i, j) && board[i][j] == '.')
      moves.push_back(bgf::Move<char>(i, j, symbol));
  }
}
return moves;
}

DiamondConsoleUI::DiamondConsoleUI() : bgf::ConsoleUI<char>(3) {}

array<shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
cout << "\nDiamond Tic-Tac-Toe\n";
cout << "Play on '.' cells. Win by making a line of 3 AND a line of 4 in different directions.\n\n";
array<shared_ptr<bgf::Player<char>>, 2> players;
char sym[2] = {'X', 'O'};
for (int i=0;i<2;i++) {
  string label = string("Player ") + sym[i];
  string name=prompt_player_name(label);
  bgf::PlayerType type=prompt_player_type(label);
  char opp = (sym[i] == 'X') ? 'O' : 'X';
  if (type == bgf::PlayerType::RANDOM)
    players[i] = make_shared<bgf::RandomPlayer<char>>(name, sym[i]);
  else if (type == bgf::PlayerType::AI)
    players[i] = make_shared<SmartAIPlayer<char>>(name, sym[i], opp, 3);
  else
    players[i] = make_shared<bgf::Player<char>>(name, sym[i], bgf::PlayerType::HUMAN);
}
return players;
}

optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
int x, y;
cout << player.get_name() << " (" << player.get_symbol() << ") enter row and col (0-6): ";
while (!(cin >> x >> y)||x < 0||x > 6||y < 0||y > 6) {
  cin.clear();
  cin.ignore(10000, '\n');
  cout << "Invalid, enter row and col (0-6): ";
}
return bgf::Move<char>(x, y, player.get_symbol());
}

