#ifndef ASS_3_GAME_1_H
#define ASS_3_GAME_1_H
#pragma once
#include "BoardGame_Framework.h"

class SUS_Board:public bgf::Board<char> {
public:
    SUS_Board();

    bool update_board(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;
    bool is_lose(const bgf::Player<char> &player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol)const override;

    int get_score(char symbol)const;


private:
    int score_s=0;
    int score_u=0;
    int count_lines(int x, int y)const;
};



class SUS_Player1:public bgf::Player<char> {
public:
    SUS_Player1(std::string name, char symbol, int depth=9);
    std::optional<bgf::Move<char>> choose_move() override;

private:
    int depth_limit;
    int min_max(const SUS_Board& b, int depth, int min, int max, bool myTurn, char me, char opp)const;
};


class SUS_Player2:public bgf::ConsoleUI<char> {
public:
    SUS_Player2();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
};

void run_SUS();


#endif //ASS_3_GAME_1_H