#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <deque>
#include <memory>
#include <optional>
#include <utility>
#include <vector>


class GameBoard : public bgf::Board<char> {
public:
    GameBoard();


    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    // Optional overrides
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    bool has_won(char symbol) const;

private:
    std::deque<std::pair<int, int>> history;
};


class player1 : public bgf::Player<char> {
public:
    player1(std::string name, char symbol, int depth = 6);
    std::optional<bgf::Move<char>> choose_move() override;

private:
    int depth_limit;
    int minmax(const GameBoard& b, int depth, bool myTurn, char me, char opp) const;
};


class player2 : public bgf::ConsoleUI<char> {
public:
    player2();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
