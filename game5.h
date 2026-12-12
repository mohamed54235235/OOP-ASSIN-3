#pragma once
 
#include "BoardGame_Framework.h"


class misereBoard : public bgf::Board<char>
{
bool has_three_in_row(char s) const;
public:
    misereBoard();
    friend class misereplayer1;
    bool update_board(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;

    bool is_lose(const bgf::Player<char>& player) const override;

    bool is_draw(const bgf::Player<char>& player) const override;

    bool undo_move(const bgf::Move<char>& move) override;

    std::unique_ptr<bgf::Board<char>> clone() const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};


class misereUI : public bgf::ConsoleUI<char>
{
public:

    misereUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;

    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

class misereplayer1 : public bgf::Player<char>
{
int minimax(misereBoard& board, int depth, bool is_maximizing, char ai_sym, char opp_sym);

public:
    misereplayer1(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;



};

