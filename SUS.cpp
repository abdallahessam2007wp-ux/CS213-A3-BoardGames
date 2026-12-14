

#include "SUS.h"

SUS_Board::SUS_Board():Board<char>(3,3) {

    for (int i=0;i<3;i++) {
        for (int j=0;j<3;j++) {
            board[i][j]=blank_symbol;
        }
    }
}

bool SUS_Board::is_win(Player<char> *player) {
    if (player->get_symbol()=='S')
    return game_is_over(player)&&score1>total_score/2;
    else
        return game_is_over(player)&&score2>total_score/2;
}
int SUS_Board::get_seqnum() {
    int cnt=0;
    //get num of sequences of SUS in rows
    for (int i=0;i<3;i++) {
        if (board[i][0]=='S'&&board[i][1]=='U'&&board[i][2]=='S') {
            cnt++;

        }
        //get num of sequences of SUS in columns
        if (board[0][i]=='S'&&board[1][i]=='U'&&board[2][i]=='S') {
            cnt++;
        }

    }
    //main diagonal
    if (board[0][0]=='S'&&board[1][1]=='U'&&board[2][2]=='S') {
        cnt++;
    }
    //anti diagonal
    if (board[0][2]=='S'&&board[1][1]=='U'&&board[2][0]=='S') {
        cnt++;
    }
        return cnt;
}

bool SUS_Board::game_is_over(Player<char> *player) {
    return n_moves==9;
}
bool SUS_Board::is_draw(Player<char> *player) {
    return game_is_over(player)&&score1==score2;
}
bool SUS_Board::is_lose(Player<char> *player) {
    if (player->get_symbol()=='S') {
        return game_is_over(player)&&score1<score2;
    }
    else {
        return game_is_over(player)&&score1>score2;
    }

}
bool SUS_Board::update_board(Move<char> *move) {
    int x=move->get_x();
    int y=move->get_y();
    char symb=move->get_symbol();



    // Validate move and apply if valid
    if (!(x < 0 || x >= rows || y < 0 || y >= columns) &&
        (board[x][y] == blank_symbol)) {

            n_moves++;
            board[x][y] = symb;
        int cur_score=get_seqnum();
        if (cur_score>total_score) {
if (symb=='S') {
    score1+=cur_score-total_score;
}
            else {
                score2+=cur_score-total_score;
            }

        }
        total_score=cur_score;
        if (n_moves==9) {
            cout<<"Final score  S:"<<score1<<"  U:"<<score2<<'\n';
        }
        return true;
        }


    return false;
}
SUS_UI::SUS_UI() : UI<char>("Weclome to SUS GAME", 3) {}

Player<char>* SUS_UI::create_player(string& name, char symbol, PlayerType type) {
    // Create player based on type
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer")
        << " player: " << name << " (" << symbol << ")\n";

    return new Player<char>(name, symbol, type);
}

Move<char>* SUS_UI::get_move(Player<char>* player) {
    int x = -1, y = -1;

    if (player->get_type() == PlayerType::HUMAN) {
        cout << "\nPlease enter your move x and y (0 to 2): ";
        if (!(cin >> x >> y)) {          // non-numeric input -> treat as invalid move
            if (cin.eof()) exit(0);
            cin.clear();
            cin.ignore(10000, '\n');
            x = y = -1;
        }
    }
    else if (player->get_type() == PlayerType::COMPUTER) {
        x = rand() % player->get_board_ptr()->get_rows();
        y = rand() % player->get_board_ptr()->get_columns();
    }
    return new Move<char>(x, y, player->get_symbol());
}

Player<char> **SUS_UI::setup_players() {

    Player<char>** players = new Player<char>*[2];
    vector<string> type_options = { "Human", "Computer" };

    string nameS = get_player_name("Player S");
    PlayerType typeS = get_player_type_choice("Player S", type_options);
    players[0] = create_player(nameS, static_cast<char>('S'), typeS);

    string nameU = get_player_name("Player U");
    PlayerType typeO = get_player_type_choice("Player U", type_options);
    players[1] = create_player(nameU, static_cast<char>('U'), typeO);

    return players;


}




