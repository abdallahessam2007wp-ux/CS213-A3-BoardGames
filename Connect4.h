//
// Created by MBR on 12/5/2025.
//

#ifndef CONNECT4_H
#define CONNECT4_H
#include "BoardGame_Classes.h"
using namespace std;
class connect4_Board :public Board<char> {

private:
    char blank_symbol = '.';
    vector<int>empty_row_in_col;
public:
    connect4_Board();
    bool is_win(Player<char> *player)override ;
    bool is_draw(Player<char> *player)override ;
bool is_lose(Player<char> *player) override;
bool game_is_over(Player<char> *player)override;
    bool check_dia(Player<char>* player);
    bool check_ver_hor(Player<char>* player);
bool update_board(Move<char> *move) override;
};

class connect4_UI :public UI<char> {
private:


public:
connect4_UI();
    ~connect4_UI();
    Player<char>* create_player(string& name, char symbol, PlayerType type)override;
    virtual Move<char>* get_move(Player<char>* player)override;




};

#endif //CONNECT4_H
