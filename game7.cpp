#include "game7.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>

initialBoard::initialBoard() : bgf::Board<char>(4, 4, ' ')
{
    board[0][0] = 'O'; board[0][1] = 'X'; board[0][2] = 'O'; board[0][3] = 'X';
    board[3][0] = 'X'; board[3][1] = 'O'; board[3][2] = 'X'; board[3][3] = 'O';
}

bool initialBoard::has_three_in_row(char s) const
{
    for (int r = 0; r < 4; ++r)
    {
        for (int c = 0; c <= 1; ++c)
        {
            if (board[r][c] == s && board[r][c + 1] == s && board[r][c + 2] == s)
                return true;
        }
    }

    for (int r = 0; r <= 1; ++r)
    {
        for (int c = 0; c < 4; ++c)
        {
            if (board[r][c] == s && board[r + 1][c] == s && board[r + 2][c] == s)
                return true;
        }
    }

    for (int r = 0; r <= 1; ++r)
    {
        for (int c = 0; c <= 1; ++c)
        {
            if (board[r][c] == s && board[r + 1][c + 1] == s && board[r + 2][c + 2] == s)
                return true;
        }
    }

    for (int r = 0; r <= 1; ++r)
    {
        for (int c = 2; c < 4; ++c)
        {
            if (board[r][c] == s && board[r + 1][c - 1] == s && board[r + 2][c - 2] == s)
                return true;
        }
    }

    return false;
}

bool initialBoard::update_board(const bgf::Move<char>& move)
{
    if (!move.has_origin())
        return false;

    int to_x = move.get_x();
    int to_y = move.get_y();
    int from_x = move.get_from_x().value();
    int from_y = move.get_from_y().value();
    char sym = move.get_symbol();

    if (!in_bounds(from_x, from_y) || !in_bounds(to_x, to_y))
        return false;

    if (board[from_x][from_y] != sym || board[to_x][to_y] != ' ')
        return false;

    if (std::abs(to_x - from_x) + std::abs(to_y - from_y) != 1)
        return false;

    board[from_x][from_y] = ' ';
    board[to_x][to_y] = sym;
    ++n_moves;
    return true;
}

bool initialBoard::undo_move(const bgf::Move<char>& move)
{
    if (!move.has_origin())
        return false;

    int to_x = move.get_x();
    int to_y = move.get_y();
    int from_x = move.get_from_x().value();
    int from_y = move.get_from_y().value();
    char sym = move.get_symbol();

    if (!in_bounds(from_x, from_y) || !in_bounds(to_x, to_y))
        return false;

    board[to_x][to_y] = ' ';
    board[from_x][from_y] = sym;
    --n_moves;
    return true;
}

bool initialBoard::is_win(const bgf::Player<char>& player) const
{
    return has_three_in_row(player.get_symbol());
}

bool initialBoard::is_lose(const bgf::Player<char>& player) const
{
    return false;
}

bool initialBoard::is_draw(const bgf::Player<char>& player) const
{
    return n_moves >= 100 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> initialBoard::clone() const
{
    return std::make_unique<initialBoard>(*this);
}

std::vector<bgf::Move<char>> initialBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    const int dx[4] = {-1, 1, 0, 0};
    const int dy[4] = {0, 0, -1, 1};

    for (int r = 0; r < 4; ++r)
    {
        for (int c = 0; c < 4; ++c)
        {
            if (board[r][c] == symbol)
            {
                for (int d = 0; d < 4; ++d)
                {
                    int nr = r + dx[d];
                    int nc = c + dy[d];
                    if (in_bounds(nr, nc) && board[nr][nc] == ' ')
                    {
                        moves.emplace_back(nr, nc, symbol, r, c);
                    }
                }
            }
        }
    }
    return moves;
}

initialUI::initialUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> initialUI::setup_players()
{
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>>
    {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM)
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);

        if (type == bgf::PlayerType::AI)
            return std::make_shared<InitialAIPlayer>(name, symbol);

        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> initialUI::get_human_move(const bgf::Player<char>& player)
{
    int from_x, from_y, to_x, to_y;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter FROM (row col) and TO (row col) [0-3]: ";

    while (!(std::cin >> from_x >> from_y >> to_x >> to_y))
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter 4 numbers (from_row from_col to_row to_col): ";
    }

    return bgf::Move<char>(to_x, to_y, player.get_symbol(), from_x, from_y);
}

InitialAIPlayer::InitialAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI)
{
}

int InitialAIPlayer::minimax(initialBoard& board, int depth, bool is_maximizing,
                             char ai_sym, char opp_sym, int alpha, int beta)
{
    if (board.has_three_in_row(ai_sym))
        return 100 + depth;
    if (board.has_three_in_row(opp_sym))
        return -100 - depth;
    if (depth == 0)
        return 0;

    if (is_maximizing)
    {
        int best = std::numeric_limits<int>::min();
        for (const auto& move : board.get_valid_moves(ai_sym))
        {
            board.update_board(move);
            int score = minimax(board, depth - 1, false, ai_sym, opp_sym, alpha, beta);
            board.undo_move(move);

            best = std::max(best, score);
            alpha = std::max(alpha, best);
            if (beta <= alpha)
                break;
        }
        return best;
    }
    else
    {
        int best = std::numeric_limits<int>::max();
        for (const auto& move : board.get_valid_moves(opp_sym))
        {
            board.update_board(move);
            int score = minimax(board, depth - 1, true, ai_sym, opp_sym, alpha, beta);
            board.undo_move(move);

            best = std::min(best, score);
            beta = std::min(beta, best);
            if (beta <= alpha)
                break;
        }
        return best;
    }
}

std::optional<bgf::Move<char>> InitialAIPlayer::choose_move()
{
    auto* real = dynamic_cast<const initialBoard*>(get_board_ptr());
    if (!real)
        return std::nullopt;

    char ai_sym = get_symbol();
    char opp_sym = (ai_sym == 'X') ? 'O' : 'X';

    initialBoard sim = *real;
    auto moves = sim.get_valid_moves(ai_sym);

    std::optional<bgf::Move<char>> best_move;
    int best_score = std::numeric_limits<int>::min();
    int search_depth = 5;

    for (const auto& move : moves)
    {
        sim.update_board(move);
        int score = minimax(sim, search_depth - 1, false, ai_sym, opp_sym,
                            std::numeric_limits<int>::min(),
                            std::numeric_limits<int>::max());
        sim.undo_move(move);

        if (!best_move || score > best_score)
        {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}