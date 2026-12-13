#include "Game_2.h"
#include <algorithm>
#include <limits>
#include <iostream>

FIR_Board::FIR_Board():bgf::Board<char>(rows, columns, ' '){}

bool FIR_Board::update_board(const bgf::Move<char> &move) {
    int col = move.get_y();
    if (col < 0 || col>=columns)
        return false;

    for (int row=rows-1;row>=0;row--) {
        if (board[row][col] == ' ') {
            board[row][col] = move.get_symbol();
            n_moves++;
            return true;
        }
    }
    return false;
}

bool FIR_Board::has_won(char s) const {
    const int dr[4] = {0, 1, 1, 1};
    const int dc[4] = {1, 0, 1, -1};

    for (int r = 0; r < rows; r++)
        for (int c = 0; c < columns; c++)
            for (int d = 0; d < 4; d++) {
                int count = 0;
                while (count < 4) {
                    int rr = r + dr[d] * count, cc = c + dc[d] * count;
                    if (!in_bounds(rr, cc) || board[rr][cc] != s) break;
                    count++;
                }
                if (count == 4) return true;
            }
    return false;
}

bool FIR_Board::is_win(const bgf::Player<char>& p) const { return has_won(p.get_symbol()); }

bool FIR_Board::is_draw(const bgf::Player<char>& p) const {
    return n_moves == rows * columns && !has_won(p.get_symbol());
}

std::vector<bgf::Move<char>> FIR_Board::get_valid_moves(char symbol) const {
    const int order[columns] = {3, 2, 4, 1, 5, 0, 6};
    std::vector<bgf::Move<char>> moves;
    for (int col : order)
        for (int row = rows - 1; row >= 0; row--)
            if (board[row][col] == ' ') {
                moves.emplace_back(row, col, symbol);
                break;
            }
    return moves;
}

int FIR_Board::evaluate(char me) const {
    char opp = (me == 'X') ? 'O' : 'X';
    int score = 0;

    for (int r = 0; r < rows; r++) {
        if (board[r][columns / 2] == me)  score += 3;
        if (board[r][columns / 2] == opp) score -= 3;
    }

    const int dr[4] = {0, 1, 1, 1};
    const int dc[4] = {1, 0, 1, -1};

    for (int r = 0; r < rows; r++)
        for (int c = 0; c < columns; c++)
            for (int d = 0; d < 4; d++) {
                int mine = 0, theirs = 0, empty = 0;
                bool inside = true;

                for (int k = 0; k < 4; k++) {
                    int rr = r + dr[d] * k, cc = c + dc[d] * k;
                    if (!in_bounds(rr, cc)) { inside = false; break; }
                    if (board[rr][cc] == me) mine++;
                    else if (board[rr][cc] == opp) theirs++;
                    else empty++;
                }
                if (!inside) continue;
                if (mine == 3 && empty == 1)   score += 5;
                if (mine == 2 && empty == 2)   score += 2;
                if (theirs == 3 && empty == 1) score -= 6;
                if (theirs == 2 && empty == 2) score -= 2;
            }
    return score;
}

FIR_Player1::FIR_Player1(std::string name, char symbol, int depth)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI), depth_limit(depth) {}

int FIR_Player1::min_max(const FIR_Board& b, int depth, int min, int max,
                                    bool myTurn, char me, char opp) const {
    if (b.has_won(me))  return 100000 + depth;
    if (b.has_won(opp)) return -100000 - depth;

    auto moves = b.get_valid_moves(myTurn ? me : opp);
    if (moves.empty()) return 0;
    if (depth == 0)    return b.evaluate(me);

    int best = myTurn ? std::numeric_limits<int>::min() : std::numeric_limits<int>::max();
    for (const auto& move : moves) {
        FIR_Board next = b;
        next.update_board(move);
        int score = min_max(next, depth - 1, min, max, !myTurn, me, opp);

        if (myTurn) { best = std::max(best, score); min = std::max(max, best); }
        else        { best = std::min(best, score); min  = std::min(max,  best); }
        if (max <= min) break;
    }
    return best;
}

std::optional<bgf::Move<char>> FIR_Player1::choose_move() {
    const auto& real = dynamic_cast<const FIR_Board&>(*get_board_ptr());

    char me = get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';

    std::optional<bgf::Move<char>> bestMove;
    int bestScore = std::numeric_limits<int>::min();

    for (const auto& move : real.get_valid_moves(me)) {
        FIR_Board next = real;
        next.update_board(move);
        int score = min_max(next, depth_limit - 1, std::numeric_limits<int>::min(),
                            std::numeric_limits<int>::max(), false, me, opp);
        if (score > bestScore) { bestScore = score; bestMove = move; }
    }
    return bestMove;
}


FIR_ConsoleUI::FIR_ConsoleUI():bgf::ConsoleUI<char>(1){}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FIR_ConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    const char symbols[2] = {'X', 'O'};

    for (int i = 0; i < 2; i++) {
        std::string label = "Player " + std::to_string(i + 1) + " (" + symbols[i] + ")";
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM)
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        else if (type == bgf::PlayerType::AI)
            players[i] = std::make_shared<FIR_Player1>(name, symbols[i]);
        else
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], type);
    }
    return players;
}

std::optional<bgf::Move<char>> FIR_ConsoleUI::get_human_move(const bgf::Player<char>& p) {
    std::cout << p.get_name() << " (" << p.get_symbol() << ") choose column (0-6): ";
    int col;
    if (!(std::cin >> col)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(0, col, p.get_symbol());
}

void run_four_in_a_row() {
    auto ui    = std::make_shared<FIR_ConsoleUI>();
    auto board = std::make_shared<FIR_Board>();

    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}