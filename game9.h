#pragma once

#include "BoardGame_Framework.h"
#include <set>

class NumericalBoard : public bgf::Board<int>
{
    std::set<int> used_numbers;
    bool has_sum_fifteen() const;

public:
    NumericalBoard();
    bool update_board(const bgf::Move<int>& move) override;
    friend class NumericalAIPlayer;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;
    bool is_lose(const bgf::Player<int>& player) const override;
    bool undo_move(const bgf::Move<int>& move) override;
    std::unique_ptr<bgf::Board<int>> clone() const override;
    std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;
};

class NumericalUI : public bgf::ConsoleUI<int>
{
public:
    NumericalUI();
    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;
};

class NumericalAIPlayer : public bgf::Player<int>
{
    int minimax(NumericalBoard& board, int depth, bool is_maximizing,
                int ai_sym, int opp_sym, int alpha, int beta);

public:
    NumericalAIPlayer(std::string name, int symbol);
    std::optional<bgf::Move<int>> choose_move() override;
};