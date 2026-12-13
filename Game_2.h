#ifndef ASS_3_GAME_2_H
#define ASS_3_GAME_2_H
#pragma once
#include "BoardGame_Framework.h"

class FIR_Board : public bgf::Board<char> {
public:
    static constexpr int rows = 6;
    static constexpr int columns = 7;
    FIR_Board();

    bool update_board(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;

    std::vector<bgf::Move<char>>get_valid_moves(char symbol) const override;

    bool has_won(char symbol) const;
    int evaluate (char me) const;

};

class FIR_Player1 : public bgf::Player<char> {
public:
    FIR_Player1(std::string name, char symbol, int depth = 5);
    std::optional<bgf::Move<char>> choose_move() override;

private:
    int depth_limit;
    int min_max(const FIR_Board& b, int depth, int min, int max, bool muTurn, char me, char opp) const;
};


class FIR_ConsoleUI : public bgf::ConsoleUI<char> {
public:
    FIR_ConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>> , 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
};

void run_FIR();

#endif //ASS_3_GAME_2_H