#ifndef ASS_3_GAME_8_H
#define ASS_3_GAME_8_H
#pragma once
#include "BoardGame_Framework.h"

class PYR_Board : public bgf::Board<char> {
public:
    PYR_Board();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    bool has_won(char symbol) const;

private:
    bool is_cell(int x, int y) const;
};

class PYR_Player1 : public bgf::Player<char> {
public:
    PYR_Player1(std::string name, char symbol, int depth = 9);
    std::optional<bgf::Move<char>> choose_move() override;

private:
    int depth_limit;
    int min_max(const PYR_Board& b, int depth, int min, int max,bool myTurn, char me, char opp) const;
};

class PYR_Player2 : public bgf::ConsoleUI<char> {
public:
    PYR_Player2();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

void run_PYR();

#endif //ASS_3_GAME_8_H