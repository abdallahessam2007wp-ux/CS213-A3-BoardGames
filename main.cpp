#include <iostream>
#include "BoardGame_Framework.h"
#include "Memory_Game.h"
#include "infinity_tictactoes.h"
using namespace std;

int main() {
int choice;
while (true) {
  cout << "\n1. Memory Tic-Tac-Toe\n";
  cout << "2. Infinity Tic-Tac-Toe\n";
  cout << "0. Exit\n";
  cout << "Choose: ";
  if (!(cin >> choice)) {
    cin.clear();
    cin.ignore(10000, '\n');
    continue;
  }
  if (choice == 0) break;
  if (choice == 1) {
    auto ui = make_shared<MemoryConsoleUI>();
    auto board = make_shared<MemoryBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
  }
  else if (choice == 2) {
    auto ui = make_shared<infinity_tictactoes_UI>();
    auto board = make_shared<infinity_tictactoes_Board>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
  }
  else {
    cout << "Wrong choice\n";
  }
}
return 0;
}
