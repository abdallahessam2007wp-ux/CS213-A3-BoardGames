#include "Misere_Game.h"
#include <iostream>
using namespace std;

MisereBoard::MisereBoard() : bgf::Board<char>(3, 3, ' ') {}

bool MisereBoard::has_three(char s) const {
for (int i=0;i<3;i++) {
  if (board[i][0]==s&&board[i][1]==s&&board[i][2]==s) return true;
  if (board[0][i] == s && board[1][i] == s && board[2][i] == s) return true;
}
if (board[0][0] == s && board[1][1] == s && board[2][2] == s) return true;
if (board[0][2]==s && board[1][1]==s && board[2][0]==s) return true;
return false;
}

bool MisereBoard::update_board(const bgf::Move<char>& move) {
int x=move.get_x();
int y=move.get_y();
if (!in_bounds(x, y) || board[x][y] != ' ')
  return false;
board[x][y] = move.get_symbol();
n_moves++;
return true;
}

bool MisereBoard::is_win(const bgf::Player<char>& player) const {
return false;
}

bool MisereBoard::is_lose(const bgf::Player<char>& player) const {
return has_three(player.get_symbol());
}

bool MisereBoard::is_draw(const bgf::Player<char>& player) const {
return n_moves==9 && !is_lose(player);
}

unique_ptr<bgf::Board<char>> MisereBoard::clone() const {
return make_unique<MisereBoard>(*this);
}

vector<bgf::Move<char>> MisereBoard::get_valid_moves(char symbol) const {
vector<bgf::Move<char>> moves;
for (int i=0;i<3;i++) {
  for (int j=0;j<3;j++) {
    if (board[i][j] == ' ')
      moves.push_back(bgf::Move<char>(i, j, symbol));
  }
}
return moves;
}

MisereConsoleUI::MisereConsoleUI() : bgf::ConsoleUI<char>(3) {}

array<shared_ptr<bgf::Player<char>>, 2> MisereConsoleUI::setup_players() {
cout << "\nMisere Tic-Tac-Toe (Inverse XO)\n";
cout << "Avoid getting 3 in a row! Making 3 in a row makes you LOSE.\n\n";
array<shared_ptr<bgf::Player<char>>, 2> players;
char sym[2] = {'X', 'O'};
for (int i=0;i<2;i++) {
  string label = string("Player ") + sym[i];
  string name=prompt_player_name(label);
  bgf::PlayerType type=prompt_player_type(label);
  char opp = (sym[i] == 'X') ? 'O' : 'X';
  if (type==bgf::PlayerType::RANDOM)
    players[i]=make_shared<bgf::RandomPlayer<char>>(name, sym[i]);
  else if (type == bgf::PlayerType::AI)
    players[i]=make_shared<SmartAIPlayer<char>>(name, sym[i], opp, 9);
  else
    players[i]=make_shared<bgf::Player<char>>(name, sym[i], bgf::PlayerType::HUMAN);
}
return players;
}

optional<bgf::Move<char>> MisereConsoleUI::get_human_move(const bgf::Player<char>& player) {
int x, y;
cout << player.get_name() << " (" << player.get_symbol() << ") enter row and col (0-2): ";
while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
  cin.clear();
  cin.ignore(10000, '\n');
  cout << "Invalid, enter row and col (0-2): ";
}
return bgf::Move<char>(x, y, player.get_symbol());
}

