#include "FourByFour_Game.h"
#include <cmath>
#include <iostream>
using namespace std;

FourByFourBoard::FourByFourBoard() : bgf::Board<char>(4, 4, '.') {
board[0][0] = 'O'; board[0][1] = 'X'; board[0][2] = 'O'; board[0][3] = 'X';
board[3][0] = 'X'; board[3][1] = 'O'; board[3][2] = 'X'; board[3][3] = 'O';
}

bool FourByFourBoard::has_three(char s) const {
for (int r=0;r<4;r++) {
  for (int c=0;c<=1;c++) {
    if (board[r][c]==s && board[r][c+1]==s && board[r][c+2]==s) return true;
  }
}
for (int c=0;c<4;c++) {
  for (int r=0;r<=1;r++) {
    if (board[r][c]==s && board[r+1][c]==s && board[r+2][c]==s) return true;
  }
}
for (int r=0;r<=1;r++) {
  for (int c=0;c<=1;c++) {
    if (board[r][c] == s&&board[r+1][c+1] == s&&board[r+2][c+2] == s) return true;
  }
}
for (int r=0;r<=1;r++) {
  for (int c=2;c<4;c++) {
    if (board[r][c] == s&&board[r+1][c-1] == s&&board[r+2][c-2] == s) return true;
  }
}
return false;
}

bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
if (!move.has_origin()) return false;
int fx=move.get_origin()->first;
int fy = move.get_origin()->second;
int tx=move.get_x();
int ty=move.get_y();
char s = move.get_symbol();
if (!in_bounds(fx, fy)||!in_bounds(tx, ty)) return false;
if (board[fx][fy] != s || board[tx][ty] != '.') return false;
if (abs(tx - fx) + abs(ty - fy) != 1) return false;
board[fx][fy] = '.';
board[tx][ty] = s;
n_moves++;
return true;
}

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
return has_three(player.get_symbol());
}

bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
return n_moves >= 100&&!is_win(player);
}

unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const {
return make_unique<FourByFourBoard>(*this);
}

vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
vector<bgf::Move<char>> moves;
int dx[4]={-1, 1, 0, 0};
int dy[4]={0, 0, -1, 1};
for (int r=0;r<4;r++) {
  for (int c=0;c<4;c++) {
    if (board[r][c]!=symbol) continue;
    for (int d=0;d<4;d++) {
      int nr=r + dx[d];
      int nc=c+dy[d];
      if (in_bounds(nr, nc) && board[nr][nc] == '.')
        moves.push_back(bgf::Move<char>(nr, nc, symbol, r, c));
    }
  }
}
return moves;
}

FourByFourConsoleUI::FourByFourConsoleUI() : bgf::ConsoleUI<char>(3) {}

array<shared_ptr<bgf::Player<char>>, 2> FourByFourConsoleUI::setup_players() {
cout << "\n4x4 Tic-Tac-Toe\n";
cout << "Move one of your tokens to an adjacent empty cell (up/down/left/right). 3 in a row wins.\n\n";
array<shared_ptr<bgf::Player<char>>, 2> players;
char sym[2] = {'X', 'O'};
for (int i=0;i<2;i++) {
  string label = string("Player ") + sym[i];
  string name = prompt_player_name(label);
  bgf::PlayerType type = prompt_player_type(label);
  char opp = (sym[i] == 'X') ? 'O' : 'X';
  if (type==bgf::PlayerType::RANDOM)
    players[i]=make_shared<bgf::RandomPlayer<char>>(name, sym[i]);
  else if (type == bgf::PlayerType::AI)
    players[i]=make_shared<SmartAIPlayer<char>>(name, sym[i], opp, 4);
  else
    players[i] = make_shared<bgf::Player<char>>(name, sym[i], bgf::PlayerType::HUMAN);
}
return players;
}

optional<bgf::Move<char>> FourByFourConsoleUI::get_human_move(const bgf::Player<char>& player) {
int fx, fy, tx, ty;
cout << player.get_name() << " (" << player.get_symbol() << ") enter from_r from_c to_r to_c (0-3): ";
while (!(cin >> fx >> fy >> tx >> ty)) {
  cin.clear();
  cin.ignore(10000, '\n');
  cout << "Invalid, enter from_r from_c to_r to_c: ";
}
return bgf::Move<char>(tx, ty, player.get_symbol(), fx, fy);
}

