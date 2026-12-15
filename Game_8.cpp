#include "Game_8.h"
#include <iostream>
#include <algorithm>
#include <limits>

PYR_Board::PYR_Board() : bgf::Board<char>(3, 5, ' ') {
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < columns; c++)
            if (!is_cell(r, c)) board[r][c] = '#';
}

bool PYR_Board::is_cell(int x, int y) const {
    if (x == 0) return y == 2;
    if (x == 1) return y >= 1 && y <= 3;
    return x == 2 && y >= 0 && y <= 4;
}

bool PYR_Board::update_board(const bgf::Move<char>& m) {
    int x = m.get_x(), y = m.get_y();
    char s = m.get_symbol();
    if (!in_bounds(x, y) || board[x][y] != ' ') return false;
    if (s != 'X' && s != 'O') return false;

    board[x][y] = s;
    n_moves++;
    return true;
}

bool PYR_Board::has_won(char symbol) const {
    const int dr[4] = {0, 1, 1, 1};
    const int dc[4] = {1, 0, 1, -1};

    for (int r = 0; r < rows; r++)
        for (int c = 0; c < columns; c++)
            for (int d = 0; d < 4; d++) {
                int count = 0;
                while (count < 3) {
                    int rr = r + dr[d] * count, cc = c + dc[d] * count;
                    if (!in_bounds(rr, cc) || board[rr][cc] != symbol) break;
                    count++;
                }
                if (count == 3) return true;
            }
    return false;
}

bool PYR_Board::is_win(const bgf::Player<char>& p) const { return has_won(p.get_symbol()); }

bool PYR_Board::is_draw(const bgf::Player<char>& p) const {
    return n_moves == 9 && !has_won(p.get_symbol());
}

std::vector<bgf::Move<char>> PYR_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int x = 0; x < rows; x++)
        for (int y = 0; y < columns; y++)
            if (board[x][y] == ' ') moves.emplace_back(x, y, symbol);
    return moves;
}


PYR_Player1::PYR_Player1(std::string name, char symbol, int depth)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI), depth_limit(depth) {}

int PYR_Player1::min_max(const PYR_Board& b, int depth, int min, int max,
                         bool myTurn, char me, char opp) const {
    if (b.has_won(me))  return 10 + depth;
    if (b.has_won(opp)) return -10 - depth;

    auto moves = b.get_valid_moves(myTurn ? me : opp);
    if (moves.empty() || depth == 0) return 0;

    int best = myTurn ? std::numeric_limits<int>::min() : std::numeric_limits<int>::max();
    for (const auto& move : moves) {
        PYR_Board next = b;
        next.update_board(move);
        int score = min_max(next, depth - 1, min, max, !myTurn, me, opp);

        if (myTurn) { best = std::max(best, score); min = std::max(min, best); }
        else        { best = std::min(best, score); max  = std::min(max,  best); }
        if (max <= min) break;
    }
    return best;
}

std::optional<bgf::Move<char>> PYR_Player1::choose_move() {
    const auto& real = dynamic_cast<const PYR_Board&>(*get_board_ptr());

    char me = get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';

    std::optional<bgf::Move<char>> bestMove;
    int bestScore = std::numeric_limits<int>::min();

    for (const auto& move : real.get_valid_moves(me)) {
        PYR_Board next = real;
        next.update_board(move);
        int score = min_max(next, depth_limit - 1, std::numeric_limits<int>::min(),
                            std::numeric_limits<int>::max(), false, me, opp);
        if (score > bestScore) { bestScore = score; bestMove = move; }
    }
    return bestMove;
}


PYR_Player2::PYR_Player2() : bgf::ConsoleUI<char>(1) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> PYR_Player2::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    const char symbols[2] = {'X', 'O'};

    for (int i = 0; i < 2; i++) {
        std::string label = "Player " + std::to_string(i + 1) + " (" + symbols[i] + ")";
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM)
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        else if (type == bgf::PlayerType::AI)
            players[i] = std::make_shared<PYR_Player1>(name, symbols[i]);
        else
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], type);
    }
    return players;
}

std::optional<bgf::Move<char>> PYR_Player2::get_human_move(const bgf::Player<char>& p) {
    std::cout << p.get_name() << " (" << p.get_symbol()
              << ") enter row (0-2) and col (0-4)  [# = outside the pyramid]: ";
    int x, y;
    if (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(x, y, p.get_symbol());
}

