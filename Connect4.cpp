//
// Created by MBR on 12/5/2025.
//

#include "Connect4.h"
connect4_Board::connect4_Board():Board<char>(6,7) {
    for (int i=0;i<rows;i++) {
        for (int j=0;j<columns;j++) {
            board[i][j]=blank_symbol;
        }
    }
    empty_row_in_col.resize(columns);
    for (int i=0;i<columns;i++) {
        empty_row_in_col[i]=rows-1;
    }

}
bool connect4_Board::check_ver_hor(Player<char> *player) {
    char sym=player->get_symbol();
    //check if a player connects 4 in a row
  for (int i=0;i<6;i++) {
      for (int j=0;j<=3;j++) {
if (board[i][j]==board[i][j+1]&&board[i][j+1]==board[i][j+2]&&board[i][j+2]==board[i][j+3]&&board[i][j]==sym) {
    return true;
}
      }
  }
    //check if a player connects 4 in a col
for (int j=0;j<7;j++) {
    for (int i=0;i<=2;i++) {

        if (board[i][j]==board[i+1][j]&&board[i+1][j]==board[i+2][j]&&board[i+2][j]==board[i+3][j]&&board[i][j]==sym)
            return true;
    }
}


return false;
}
bool connect4_Board::is_lose(Player<char> *player) {
    return false;
}



bool connect4_Board::check_dia(Player<char> *player) {
    // Down-right (\)
    for (int r = 0; r <= 2; r++) {
        for (int c = 0; c <= 3; c++) {
            char p = board[r][c];
            if (p != '.' &&
                p == board[r+1][c+1] &&
                p == board[r+2][c+2] &&
                p == board[r+3][c+3]&&
                p==player->get_symbol()) {
                return true;
                }
        }
    }

    // Down-left (/)
    for (int r = 0; r <= 2; r++) {
        for (int c = 3; c < 7; c++) {
            char p = board[r][c];
            if (p != '.' &&
                p == board[r+1][c-1] &&
                p == board[r+2][c-2] &&
                p == board[r+3][c-3]&&
                p==player->get_symbol()) {
                return true;
                }
        }
    }

    return false;


}
bool connect4_Board::is_win(Player<char> *player) {
    return check_dia(player)||check_ver_hor(player);
}

bool connect4_Board::update_board(Move<char> *move) {
int y=move->get_y();
    if (y<0||y>=columns) return false;          // out-of-range column
    int x=empty_row_in_col[y];
    if (x>=0&&board[x][y]==blank_symbol) {
        n_moves++;
        empty_row_in_col[y]--;
        board[x][y]=move->get_symbol();
        return true;
    }

return false;

}





bool connect4_Board::is_draw(Player<char>* player) {
    return (n_moves == 42 && !is_win(player));
}

bool connect4_Board::game_is_over(Player<char>* player) {
    return is_win(player) || is_draw(player);
}

//--------------------------------------- Connect4_UI Implementation

connect4_UI::connect4_UI() : UI<char>("Weclome to connect 4 Game by Ahmed", 3) {}

Player<char>* connect4_UI::create_player(string& name, char symbol, PlayerType type) {
    // Create player based on type
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer")
        << " player: " << name << " (" << symbol << ")\n";

    return new Player<char>(name, symbol, type);
}

Move<char>* connect4_UI::get_move(Player<char>* player) {
    int y = -1;

    if (player->get_type() == PlayerType::HUMAN) {
        cout << "\nPlease enter your column (0 to 6): ";
        if (!(cin >> y)) {
            if (cin.eof()) exit(0);
            cin.clear();
            cin.ignore(10000, '\n');
            y = -1;
        }
    }
    else if (player->get_type() == PlayerType::COMPUTER) {

        y = rand() % player->get_board_ptr()->get_columns();
    }
    return new Move<char>(-1, y, player->get_symbol());
}
connect4_UI::~connect4_UI() {

}
