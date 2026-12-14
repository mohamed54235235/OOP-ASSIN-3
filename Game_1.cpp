#include "Game_1.h"
#include <iostream>
#include <algorithm>
#include <limits>


SUS_Board::SUS_Board() : bgf::Board<char>(3, 3, ' ') {};


int SUS_Board::count_lines(int x, int y) const {
    const int lines[8][3][2] = {
        {{0, 0}, {0, 1}, {0, 2}}, {{1, 0}, {1, 1}, {1, 2}}, {{2, 0}, {2, 1}, {2, 2}},
        {{0, 0}, {1, 0}, {2, 0}}, {{0, 1}, {1, 1}, {2, 1}}, {{0, 2}, {1, 2}, {2, 2}},
        {{0, 0}, {1, 1}, {2, 2}}, {{0, 2}, {1, 1}, {2, 0}}
    };

    int count = 0;
    for (const auto& line : lines) {
        bool contains = false;
        for (const auto& cell : line)
            if (cell[0] == x && cell[1] == y) contains = true;
        if (!contains) continue;

        if (board[line[0][0]][line[0][1]] == 'S' &&
            board[line[1][0]][line[1][1]] == 'U' &&
            board[line[2][0]][line[2][1]] == 'S')
            count++;
    }
    return count;
}

bool SUS_Board::update_board(const bgf::Move<char> &move) {
    int x = move.get_x();
    int y = move.get_y();
    char s = move.get_symbol();

    if (!in_bounds(x,y) || board[x][y]!=' ')
        return false;
    if (s !='S' && s !='U')
        return false;

    board[x][y] = s;
    n_moves++;

    int points=count_lines(x,y);
    if (s=='S')
        score_s += points;
    else if (s=='U')
        score_u += points;
    return true;
}

int SUS_Board::get_score(char symbol) const {
    return symbol=='S' ? score_s : score_u;
}

bool SUS_Board::is_win(const bgf::Player<char> &player) const {
    char me=player.get_symbol();
    char other=(me =='S' )? 'U' : 'S';
    return n_moves==9 && get_score(me)>get_score(other);
}

bool SUS_Board::is_lose(const bgf::Player<char> &player) const {
    char me=player.get_symbol();
    char other=(me =='S' )? 'U' : 'S';
    return n_moves==9 && get_score(me)<get_score(other);
}

bool SUS_Board::is_draw(const bgf::Player<char> &player) const {
    char me=player.get_symbol();
    char other=(me =='S' )? 'U' : 'S';
    return n_moves==9 && get_score(me)==get_score(other);
}

std::vector<bgf::Move<char>> SUS_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int x = 0; x < 3; x++)
        for (int y = 0; y < 3; y++)
            if (board[x][y] == ' ') moves.emplace_back(x, y, symbol);
    return moves;
}


SUS_Player1::SUS_Player1(std::string name, char symbol, int depth): bgf::Player<char>(name, symbol, bgf::PlayerType::AI), depth_limit(depth) {}

int SUS_Player1::min_max(const SUS_Board &b, int depth, int min, int max, bool myTurn, char me, char opp) const {
    auto moves=b.get_valid_moves(myTurn ? me : opp);
    if (moves.empty() || depth == 0) return b.get_score(me) - b.get_score(opp);

    int best= myTurn ? std::numeric_limits<int>::min() : std::numeric_limits<int>::max();

    for (const auto& move : moves) {
        SUS_Board next = b;
        next.update_board(move);
        int score = min_max(next, depth - 1, min, max, !myTurn, me, opp);

        if (myTurn) { best = std::max(best, score); min = std::max(min, best); }
        else        { best = std::min(best, score); max  = std::min(max,  best); }
        if (max <= min) break;
    }
    return best;
}


std::optional<bgf::Move<char>> SUS_Player1::choose_move() {
    const auto& real = dynamic_cast<const SUS_Board&>(*get_board_ptr());

    char me = get_symbol();
    char opp = (me == 'S') ? 'U' : 'S';

    std::optional<bgf::Move<char>> bestMove;
    int bestScore = std::numeric_limits<int>::min();

    for (const auto& move : real.get_valid_moves(me)) {
        SUS_Board next = real;
        next.update_board(move);
        int score = min_max(next, depth_limit - 1, std::numeric_limits<int>::min(),
                            std::numeric_limits<int>::max(), false, me, opp);
        if (score > bestScore) { bestScore = score; bestMove = move; }
    }
    return bestMove;
}


SUS_Player2::SUS_Player2():bgf::ConsoleUI<char>(1){}

std::array<std::shared_ptr<bgf::Player<char> >, 2> SUS_Player2::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    const char symbols[2] = {'S', 'U'};

    for (int i = 0; i < 2; i++) {
        std::string label = "Player " + std::to_string(i + 1) + " (" + symbols[i] + ")";
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM)
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        else if (type == bgf::PlayerType::AI)
            players[i] = std::make_shared<SUS_Player1>(name, symbols[i]);
        else
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], type);
    }
    return players;
}

std::optional<bgf::Move<char>> SUS_Player2::get_human_move(const bgf::Player<char>& p) {
    std::cout << p.get_name() << " (" << p.get_symbol() << ") enter row and col (0-2): ";
    int x, y;
    if (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(x, y, p.get_symbol());
}
