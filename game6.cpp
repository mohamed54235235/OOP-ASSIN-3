#include "Game6.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <set>

DiamondBoard::DiamondBoard()
    : bgf::Board<char>(SIZE, SIZE, INVALID)
{
    for (int r = 0; r < SIZE; ++r)
    {
        for (int c = 0; c < SIZE; ++c)
        {
            if (is_diamond_cell(r, c))
            {
                board[r][c] = BLANK;
            }
        }
    }
}

bool DiamondBoard::is_diamond_cell(int r, int c) const
{
    return in_bounds(r, c) && (std::abs(r - CENTER) + std::abs(c - CENTER) <= CENTER);
}

bool DiamondBoard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!is_diamond_cell(x, y) || board[x][y] != BLANK)
    {
        return false;
    }

    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!is_diamond_cell(x, y) || board[x][y] != move.get_symbol() || n_moves <= 0)
    {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool DiamondBoard::has_required_lines(char symbol) const
{
    const int dr[4] = {0, 1, 1, 1};
    const int dc[4] = {1, 0, 1, -1};

    struct LineSegment
    {
        int dir;
        std::set<std::pair<int, int>> cells;
    };

    std::vector<LineSegment> threes;
    std::vector<LineSegment> fours;

    for (int r = 0; r < SIZE; ++r)
    {
        for (int c = 0; c < SIZE; ++c)
        {
            if (board[r][c] != symbol)
                continue;

            for (int d = 0; d < 4; ++d)
            {
                bool ok3 = true;
                std::set<std::pair<int, int>> cells3;
                for (int k = 0; k < 3; ++k)
                {
                    int nr = r + k * dr[d];
                    int nc = c + k * dc[d];
                    if (!is_diamond_cell(nr, nc) || board[nr][nc] != symbol)
                    {
                        ok3 = false;
                        break;
                    }
                    cells3.insert({nr, nc});
                }
                if (ok3)
                    threes.push_back({d, cells3});
                bool ok4 = true;
                std::set<std::pair<int, int>> cells4;
                for (int k = 0; k < 4; ++k)
                {
                    int nr = r + k * dr[d];
                    int nc = c + k * dc[d];
                    if (!is_diamond_cell(nr, nc) || board[nr][nc] != symbol)
                    {
                        ok4 = false;
                        break;
                    }
                    cells4.insert({nr, nc});
                }
                if (ok4)
                    fours.push_back({d, cells4});
            }
        }
    }

    for (const auto &l3 : threes)
    {
        for (const auto &l4 : fours)
        {
            if (l3.dir == l4.dir)
                continue;

            int shared = 0;
            for (const auto &cell : l3.cells)
            {
                if (l4.cells.count(cell))
                    ++shared;
            }
            if (shared <= 1)
                return true;
        }
    }

    return false;
}

bool DiamondBoard::is_win(const bgf::Player<char> &player) const
{
    return has_required_lines(player.get_symbol());
}

bool DiamondBoard::is_draw(const bgf::Player<char> &player) const
{
    return n_moves == 25 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const
{
    return std::make_unique<DiamondBoard>(*this);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25 - n_moves);

    for (int r = 0; r < SIZE; ++r)
    {
        for (int c = 0; c < SIZE; ++c)
        {
            if (board[r][c] == BLANK)
            {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}

DiamondAIPlayer::DiamondAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI)
{
}

int DiamondAIPlayer::evaluate(const DiamondBoard &b, char me, char opp) const
{
    if (b.has_required_lines(me))
        return 10000;
    if (b.has_required_lines(opp))
        return -10000;

    int score = 0;
    const auto &mat = b.get_board_matrix();
    const int dr[4] = {0, 1, 1, 1};
    const int dc[4] = {1, 0, 1, -1};

    for (int r = 0; r < 7; ++r)
    {
        for (int c = 0; c < 7; ++c)
        {
            if (!b.is_diamond_cell(r, c))
                continue;

            if (mat[r][c] == me)
                score += (4 - (std::abs(r - 3) + std::abs(c - 3))) * 3;
            else if (mat[r][c] == opp)
                score -= (4 - (std::abs(r - 3) + std::abs(c - 3))) * 3;

            for (int d = 0; d < 4; ++d)
            {
                int me_cnt = 0, opp_cnt = 0, empty_cnt = 0;
                bool valid_win = true;

                for (int k = 0; k < 4; ++k)
                {
                    int nr = r + k * dr[d];
                    int nc = c + k * dc[d];
                    if (!b.is_diamond_cell(nr, nc))
                    {
                        valid_win = false;
                        break;
                    }
                    if (mat[nr][nc] == me)
                        ++me_cnt;
                    else if (mat[nr][nc] == opp)
                        ++opp_cnt;
                    else
                        ++empty_cnt;
                }

                if (valid_win)
                {
                    if (opp_cnt == 0 && me_cnt > 0)
                        score += me_cnt * me_cnt * 12;
                    else if (me_cnt == 0 && opp_cnt > 0)
                        score -= opp_cnt * opp_cnt * 12;
                }
            }
        }
    }

    return score;
}

int DiamondAIPlayer::alphabeta(DiamondBoard &b, int depth, int alpha, int beta,
                               bool maximizing, char me, char opp) const
{
    if (b.has_required_lines(me))
        return 10000 + depth;
    if (b.has_required_lines(opp))
        return -10000 - depth;
    if (b.get_n_moves() == 25 || depth == 0)
        return evaluate(b, me, opp);

    char turn = maximizing ? me : opp;
    auto moves = b.get_valid_moves(turn);

    if (maximizing)
    {
        int best = std::numeric_limits<int>::min();
        for (const auto &m : moves)
        {
            b.update_board(m);
            best = std::max(best, alphabeta(b, depth - 1, alpha, beta, false, me, opp));
            b.undo_move(m);
            alpha = std::max(alpha, best);
            if (beta <= alpha)
                break;
        }
        return best;
    }
    else
    {
        int best = std::numeric_limits<int>::max();
        for (const auto &m : moves)
        {
            b.update_board(m);
            best = std::min(best, alphabeta(b, depth - 1, alpha, beta, true, me, opp));
            b.undo_move(m);
            beta = std::min(beta, best);
            if (beta <= alpha)
                break;
        }
        return best;
    }
}

std::optional<bgf::Move<char>> DiamondAIPlayer::choose_move()
{
    auto *real = dynamic_cast<const DiamondBoard *>(get_board_ptr());
    if (!real || real->get_n_moves() >= 25)
        return std::nullopt;

    char me = get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';

    int remaining = 25 - real->get_n_moves();
    int depth = (remaining <= 8) ? 4 : 3;

    DiamondBoard sim = *real;
    auto moves = sim.get_valid_moves(me);

    std::optional<bgf::Move<char>> best_move;
    int best_score = std::numeric_limits<int>::min();

    for (const auto &m : moves)
    {
        sim.update_board(m);
        int score = alphabeta(sim, depth - 1,
                              std::numeric_limits<int>::min(),
                              std::numeric_limits<int>::max(),
                              false, me, opp);
        sim.undo_move(m);

        if (!best_move || score > best_score)
        {
            best_score = score;
            best_move = m;
        }
    }

    return best_move;
}

DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(3)
{
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players()
{
    auto create_player = [this](const std::string &label, char symbol) -> std::shared_ptr<bgf::Player<char>>
    {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM)
        {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        if (type == bgf::PlayerType::AI)
        {
            return std::make_shared<DiamondAIPlayer>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')};
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int x, y;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter row and col (0 to 6, inside diamond): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6)
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter two numbers between 0 and 6: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}