#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

class DiamondBoard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';
    static constexpr char INVALID = '.';
    static constexpr int SIZE = 7;
    static constexpr int CENTER = 3;

    bool is_diamond_cell(int r, int c) const;
    bool has_required_lines(char symbol) const;

public:
    DiamondBoard();

    bool update_board(const bgf::Move<char> &move) override;
    bool undo_move(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    friend class DiamondAIPlayer;
};

class DiamondAIPlayer : public bgf::Player<char>
{
private:
    int evaluate(const DiamondBoard &b, char me, char opp) const;
    int alphabeta(DiamondBoard &b, int depth, int alpha, int beta,
                  bool maximizing, char me, char opp) const;

public:
    DiamondAIPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class DiamondConsoleUI : public bgf::ConsoleUI<char>
{
public:
    DiamondConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
};