#include "Game3.h"
#include <algorithm>
#include <iostream>
#include <limits>

FiveByFiveBoard::FiveByFiveBoard()
    : bgf::Board<char>(5, 5, BLANK)
{
}

bool FiveByFiveBoard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (n_moves >= 24 || !in_bounds(x, y) || board[x][y] != BLANK)
    {
        return false;
    }

    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

bool FiveByFiveBoard::undo_move(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != move.get_symbol() || n_moves <= 0)
    {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

int FiveByFiveBoard::count_three_in_row(char symbol) const
{
    int count = 0;

    // Horizontal 3-in-a-row
    for (int r = 0; r < 5; ++r)
    {
        for (int c = 0; c <= 2; ++c)
        {
            if (board[r][c] == symbol && board[r][c + 1] == symbol && board[r][c + 2] == symbol)
                ++count;
        }
    }

    // Vertical 3-in-a-row
    for (int r = 0; r <= 2; ++r)
    {
        for (int c = 0; c < 5; ++c)
        {
            if (board[r][c] == symbol && board[r + 1][c] == symbol && board[r + 2][c] == symbol)
                ++count;
        }
    }

    // Main diagonal (top-left to bottom-right)
    for (int r = 0; r <= 2; ++r)
    {
        for (int c = 0; c <= 2; ++c)
        {
            if (board[r][c] == symbol && board[r + 1][c + 1] == symbol && board[r + 2][c + 2] == symbol)
                ++count;
        }
    }

    // Anti-diagonal (top-right to bottom-left)
    for (int r = 0; r <= 2; ++r)
    {
        for (int c = 2; c < 5; ++c)
        {
            if (board[r][c] == symbol && board[r + 1][c - 1] == symbol && board[r + 2][c - 2] == symbol)
                ++count;
        }
    }

    return count;
}

bool FiveByFiveBoard::is_win(const bgf::Player<char> &player) const
{
    if (n_moves < 24)
        return false;
    char me = player.get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';
    return count_three_in_row(me) > count_three_in_row(opp);
}

bool FiveByFiveBoard::is_lose(const bgf::Player<char> &player) const
{
    if (n_moves < 24)
        return false;
    char me = player.get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';
    return count_three_in_row(me) < count_three_in_row(opp);
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char> &player) const
{
    if (n_moves < 24)
        return false;
    char me = player.get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';
    return count_three_in_row(me) == count_three_in_row(opp);
}

std::unique_ptr<bgf::Board<char>> FiveByFiveBoard::clone() const
{
    return std::make_unique<FiveByFiveBoard>(*this);
}

std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    if (n_moves >= 24)
        return moves;

    moves.reserve(25 - n_moves);
    for (int r = 0; r < rows; ++r)
    {
        for (int c = 0; c < columns; ++c)
        {
            if (board[r][c] == BLANK)
            {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}

FiveByFiveAIPlayer::FiveByFiveAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI)
{
}

int FiveByFiveAIPlayer::evaluate(const FiveByFiveBoard &b, char me, char opp) const
{
    const auto &mat = b.get_board_matrix();
    int score = (b.count_three_in_row(me) - b.count_three_in_row(opp)) * 100;

    auto score_window = [&](char a, char c1, char d)
    {
        int me_cnt = (a == me) + (c1 == me) + (d == me);
        int opp_cnt = (a == opp) + (c1 == opp) + (d == opp);
        int empty_cnt = (a == ' ') + (c1 == ' ') + (d == ' ');

        if (me_cnt == 2 && empty_cnt == 1)
            score += 10;
        if (opp_cnt == 2 && empty_cnt == 1)
            score -= 10;
    };

    for (int r = 0; r < 5; ++r)
        for (int c = 0; c <= 2; ++c)
            score_window(mat[r][c], mat[r][c + 1], mat[r][c + 2]);

    for (int r = 0; r <= 2; ++r)
        for (int c = 0; c < 5; ++c)
            score_window(mat[r][c], mat[r + 1][c], mat[r + 2][c]);

    for (int r = 0; r <= 2; ++r)
        for (int c = 0; c <= 2; ++c)
            score_window(mat[r][c], mat[r + 1][c + 1], mat[r + 2][c + 2]);

    for (int r = 0; r <= 2; ++r)
        for (int c = 2; c < 5; ++c)
            score_window(mat[r][c], mat[r + 1][c - 1], mat[r + 2][c - 2]);

    return score;
}

int FiveByFiveAIPlayer::alphabeta(FiveByFiveBoard &b, int depth, int alpha, int beta, bool maximizing, char me, char opp) const
{
    if (b.get_n_moves() == 24)
    {
        return (b.count_three_in_row(me) - b.count_three_in_row(opp)) * 1000;
    }
    if (depth == 0)
    {
        return evaluate(b, me, opp);
    }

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

std::optional<bgf::Move<char>> FiveByFiveAIPlayer::choose_move()
{
    auto *real = dynamic_cast<const FiveByFiveBoard *>(get_board_ptr());
    if (!real || real->get_n_moves() >= 24)
        return std::nullopt;

    char me = get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';

    int remaining = 24 - real->get_n_moves();
    int depth = (remaining <= 6) ? remaining : (remaining <= 12 ? 4 : 3);

    FiveByFiveBoard sim = *real;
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

FiveByFiveConsoleUI::FiveByFiveConsoleUI()
    : bgf::ConsoleUI<char>(3)
{
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFiveConsoleUI::setup_players()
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
            return std::make_shared<FiveByFiveAIPlayer>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')};
}

std::optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    if (auto *b = dynamic_cast<const FiveByFiveBoard *>(player.get_board_ptr()))
    {
        std::cout << "Score -> X: " << b->count_three_in_row('X')
                  << " | O: " << b->count_three_in_row('O')
                  << "  (Moves: " << b->get_n_moves() << "/24)\n";
    }

    int x, y;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter row and col (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4)
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}