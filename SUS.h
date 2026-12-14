//
// Created by MBR on 11/25/2025.
//

#ifndef SUS_CLASSES_H
#define SUS_CLASSES_H
//#include <bits/ranges_algo.h>

#include"BoardGame_Classes.h"

using namespace std;



class SUS_Board:public Board<char> {
private:
    char blank_symbol = '.';
    int total_score=0;
    int score1=0;
    int score2=0;

public:
    SUS_Board();

    bool is_win(Player<char> *player)override ;
    bool is_draw(Player<char> *player)override ;
    bool is_lose(Player<char> *player) override;
    int get_seqnum() ;
    bool  game_is_over(Player<char> *player)override ;
    bool update_board(Move<char> *move)override ;

};

class SUS_UI:public UI<char> {
public:
    SUS_UI();
    ~SUS_UI(){}
    Move<char>*get_move(Player<char> *player)override;
    Player<char>**setup_players()override;
    Player<char>*create_player(string &name, char symbol, PlayerType type)override ;





};






#endif //SUS_CLASSES_H