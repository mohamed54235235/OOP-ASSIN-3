#include "Game_11.h"
#include <algorithm>
#include <iostream>
#include <limits>

GameBoard::GameBoard() : bgf::Board<char>(3,3,' '){}

bool GameBoard::update_board(const bgf::Move<char> &move) {
    int x = move.get_x(), y = move.get_y();
    if (!in_bounds(x,y) || board[x][y] != ' ') return false;

    board[x][y] = move.get_symbol();
    history.push_back({x,y});
    n_moves++;

    if (history.size() > 6) {
        board[history.front().first][history.front().second] = ' ';
        history.pop_front();
    }
    return true;
}

bool GameBoard::has_won(char symbol) const {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol) {
            return true;
        }
        if (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol) {
            return true;
        }
    }

    return (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) ||
           (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol);
}   

bool GameBoard::is_win(const bgf::Player<char>& p) const {
    return has_won(p.get_symbol());
}

bool GameBoard::is_draw(const bgf::Player<char>& ) const {
    return false;
}

std::vector<bgf::Move<char> > GameBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char> > moves;
    for (int x = 0; x < 3; x++)
        for (int y = 0; y < 3; y++)
            if (board[x][y]== ' ')moves.emplace_back(x,y,symbol);
    return moves;
}


std::unique_ptr<bgf::Board<char>> GameBoard::clone() const {
    return std::make_unique<GameBoard>(*this);
}


player1::player1(std::string name, char symbol, int depth) : bgf::Player<char>(name, symbol, bgf::PlayerType::AI), depth_limit(depth){}

int player1::minmax(const GameBoard& b, int depth,
                                     bool myTurn, char me, char opp) const {
    if (b.has_won(me))  return 10 + depth;
    if (b.has_won(opp)) return -10 - depth;
    if (depth == 0)     return 0;

    char turn = myTurn ? me : opp;
    int best = myTurn ? -1000 : 1000;

    for (const auto& move : b.get_valid_moves(turn)) {
        GameBoard next = b;
        next.update_board(move);
        int score = minmax(next, depth - 1, !myTurn, me, opp);
        best = myTurn ? std::max(best, score) : std::min(best, score);
    }
    return best;
}

std::optional<bgf::Move<char>> player1::choose_move() {

    auto* real = dynamic_cast<const GameBoard*>(get_board_ptr());
    if (!real) return std::nullopt;

    char me = get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';

    std::optional<bgf::Move<char>> bestMove;
    int bestScore = -1000;

    for (const auto& move : real->get_valid_moves(me)) {
        GameBoard next = *real;         
        next.update_board(move);
        int score = minmax(next, depth_limit - 1, false, me, opp);
        if (score > bestScore) { bestScore = score; bestMove = move; }
    }
    return bestMove;
}


player2::player2() : bgf::ConsoleUI<char>(1) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> player2::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    const char symbols[2] = {'X', 'O'};

    for (int i = 0; i < 2; i++) {
        std::string label = "Player " + std::to_string(i + 1) + " (" + symbols[i] + ")";
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        while (type == bgf::PlayerType::AI) {
            display_message("Smart AI is not available for this game. Please choose 1 (Human) or 2 (Random Computer).");
            type = prompt_player_type(label);
        }

        if (type == bgf::PlayerType::RANDOM)
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        else
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
    }
    return players;
}

std::optional<bgf::Move<char>> player2::get_human_move(const bgf::Player<char>& p) {
    int x, y;
    std::cout << p.get_name() << " (" << p.get_symbol() << ") enter row and col (0-2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }
    return bgf::Move<char>(x, y, p.get_symbol());
}
