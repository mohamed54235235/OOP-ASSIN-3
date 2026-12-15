#include "game9.h"
#include <iostream>
#include <limits>
#include <string>

NumericalBoard::NumericalBoard() : bgf::Board<int>(3, 3, 0)
{
}

bool NumericalBoard::has_sum_fifteen() const
{
    for (int i = 0; i < 3; ++i)
    {
        if (board[i][0] != 0 && board[i][1] != 0 && board[i][2] != 0 &&
            board[i][0] + board[i][1] + board[i][2] == 15)
            return true;

        if (board[0][i] != 0 && board[1][i] != 0 && board[2][i] != 0 &&
            board[0][i] + board[1][i] + board[2][i] == 15)
            return true;
    }

    if (board[0][0] != 0 && board[1][1] != 0 && board[2][2] != 0 &&
        board[0][0] + board[1][1] + board[2][2] == 15)
        return true;

    if (board[0][2] != 0 && board[1][1] != 0 && board[2][0] != 0 &&
        board[0][2] + board[1][1] + board[2][0] == 15)
        return true;

    return false;
}

bool NumericalBoard::update_board(const bgf::Move<int>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    int val = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != 0)
        return false;

    if (val < 1 || val > 9 || used_numbers.count(val))
        return false;

    bool is_odd_turn = (n_moves % 2 == 0);
    if (is_odd_turn && (val % 2 == 0))
        return false;
    if (!is_odd_turn && (val % 2 != 0))
        return false;

    board[x][y] = val;
    used_numbers.insert(val);
    ++n_moves;
    return true;
}

bool NumericalBoard::undo_move(const bgf::Move<int>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    int val = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != val)
        return false;

    board[x][y] = 0;
    used_numbers.erase(val);
    --n_moves;
    return true;
}

bool NumericalBoard::is_win(const bgf::Player<int>& player) const
{
    if (!has_sum_fifteen())
        return false;

    bool is_odd_player = (player.get_symbol() % 2 != 0);
    bool last_move_was_odd = (n_moves % 2 == 1);

    return is_odd_player == last_move_was_odd;
}

bool NumericalBoard::is_lose(const bgf::Player<int>& player) const
{
    return false;
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const
{
    return n_moves == 9 && !has_sum_fifteen();
}

std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const
{
    return std::make_unique<NumericalBoard>(*this);
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const
{
    std::vector<bgf::Move<int>> moves;
    bool need_odd = (symbol % 2 != 0);

    std::vector<int> available;
    for (int num = 1; num <= 9; ++num)
    {
        if (!used_numbers.count(num))
        {
            if ((need_odd && num % 2 != 0) || (!need_odd && num % 2 == 0))
                available.push_back(num);
        }
    }

    for (int r = 0; r < 3; ++r)
    {
        for (int c = 0; c < 3; ++c)
        {
            if (board[r][c] == 0)
            {
                for (int num : available)
                {
                    moves.emplace_back(r, c, num);
                }
            }
        }
    }

    return moves;
}

NumericalUI::NumericalUI() : bgf::ConsoleUI<int>(3) {}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalUI::setup_players()
{
    auto create_player = [this](const std::string& label, int symbol) -> std::shared_ptr<bgf::Player<int>>
    {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        while (type == bgf::PlayerType::AI)
        {
            display_message("Smart AI is not available for this game. Please choose 1 (Human) or 2 (Random Computer).");
            type = prompt_player_type(label);
        }

        if (type == bgf::PlayerType::RANDOM)
            return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);

        return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player 1 (Odd: 1,3,5,7,9)", 1),
        create_player("Player 2 (Even: 2,4,6,8)", 2)
    };
}

std::optional<bgf::Move<int>> NumericalUI::get_human_move(const bgf::Player<int>& player)
{
    int x, y, val;
    bool is_odd = (player.get_symbol() % 2 != 0);
    std::cout << player.get_name() << (is_odd ? " (Odd)" : " (Even)")
              << ", enter row [0-2], col [0-2], and number: ";

    while (!(std::cin >> x >> y >> val))
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter 3 numbers (row col number): ";
    }

    return bgf::Move<int>(x, y, val);
}