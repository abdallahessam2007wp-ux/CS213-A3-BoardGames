#include "Pyramid_Game.h"
#include <iostream>
using namespace std;

PyramidBoard::PyramidBoard() : bgf::Board<char>(3, 5, ' ') {
for (int r=0;r<3;r++) {
  for (int c=0;c<5;c++) {
    if (is_valid_cell(r, c)) board[r][c] = '.';
  }
}
}

bool PyramidBoard::is_valid_cell(int x, int y) const {
if (x==0) return y==2;
if (x == 1) return y >= 1 && y <= 3;
if (x == 2) return y >= 0&&y <= 4;
return false;
}

bool PyramidBoard::has_three(char s) const {
if (board[1][1] == s && board[1][2] == s && board[1][3] == s) return true;
for (int c=0;c<=2;c++) {
  if (board[2][c]==s && board[2][c+1]==s && board[2][c+2]==s) return true;
}
if (board[0][2] == s && board[1][2] == s && board[2][2] == s) return true;
if (board[0][2]==s&&board[1][1]==s&&board[2][0]==s) return true;
if (board[0][2]==s && board[1][3]==s && board[2][4]==s) return true;
return false;
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
int x=move.get_x();
int y = move.get_y();
if (!is_valid_cell(x, y) || board[x][y] != '.')
  return false;
board[x][y] = move.get_symbol();
n_moves++;
return true;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
return has_three(player.get_symbol());
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
return n_moves == 9&&!is_win(player);
}

unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {
return make_unique<PyramidBoard>(*this);
}

vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
vector<bgf::Move<char>> moves;
for (int r=0;r<3;r++) {
  for (int c=0;c<5;c++) {
    if (is_valid_cell(r, c) && board[r][c] == '.')
      moves.push_back(bgf::Move<char>(r, c, symbol));
  }
}
return moves;
}

PyramidConsoleUI::PyramidConsoleUI() : bgf::ConsoleUI<char>(3) {}

array<shared_ptr<bgf::Player<char>>, 2> PyramidConsoleUI::setup_players() {
cout << "\nPyramid Tic-Tac-Toe\n";
cout << "Play on '.' cells (row 0: col 2 | row 1: cols 1-3 | row 2: cols 0-4). 3 in a row wins.\n\n";
array<shared_ptr<bgf::Player<char>>, 2> players;
char sym[2] = {'X', 'O'};
for (int i=0;i<2;i++) {
  string label = string("Player ") + sym[i];
  string name = prompt_player_name(label);
  bgf::PlayerType type=prompt_player_type(label);
  char opp = (sym[i] == 'X') ? 'O' : 'X';
  if (type == bgf::PlayerType::RANDOM)
    players[i]=make_shared<bgf::RandomPlayer<char>>(name, sym[i]);
  else if (type==bgf::PlayerType::AI)
    players[i]=make_shared<SmartAIPlayer<char>>(name, sym[i], opp, 9);
  else
    players[i] = make_shared<bgf::Player<char>>(name, sym[i], bgf::PlayerType::HUMAN);
}
return players;
}

optional<bgf::Move<char>> PyramidConsoleUI::get_human_move(const bgf::Player<char>& player) {
int x, y;
cout << player.get_name() << " (" << player.get_symbol() << ") enter row (0-2) and col (0-4): ";
while (!(cin >> x >> y)||x < 0||x > 2||y < 0||y > 4) {
  cin.clear();
  cin.ignore(10000, '\n');
  cout << "Invalid, enter row (0-2) and col (0-4): ";
}
return bgf::Move<char>(x, y, player.get_symbol());
}

