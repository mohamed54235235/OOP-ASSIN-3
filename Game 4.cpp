#include "Game 4.h"
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <random>

std::unordered_set<std::string> WordBoard::dict;

WordBoard::WordBoard() : bgf::Board<char>(3, 3, ' ')
{
    if (dict.empty())
    {
        std::ifstream file("dic.txt");
        std::string w;
        while (file >> w)
        {
            for (char &c : w)
                c = std::toupper(static_cast<unsigned char>(c));
            if (w.size() == 3)
                dict.insert(w);
        }
    }
}

bool WordBoard::check_word(char a, char b, char c) const
{
    if (a == ' ' || b == ' ' || c == ' ')
        return false;
    return dict.count(std::string{a, b, c}) > 0;
}

bool WordBoard::has_word() const
{
    for (int i = 0; i < 3; ++i)
    {
        if (check_word(board[i][0], board[i][1], board[i][2]))
            return true;
        if (check_word(board[0][i], board[1][i], board[2][i]))
            return true;
    }
    return check_word(board[0][0], board[1][1], board[2][2]) ||
           check_word(board[0][2], board[1][1], board[2][0]);
}

bool WordBoard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x(), y = move.get_y();
    char ch = std::toupper(static_cast<unsigned char>(move.get_symbol()));

    if (!in_bounds(x, y) || board[x][y] != ' ' || !std::isalpha(static_cast<unsigned char>(ch)))
        return false;

    board[x][y] = ch;
    ++n_moves;
    return true;
}

bool WordBoard::is_win(const bgf::Player<char> &) const
{
    return has_word();
}

bool WordBoard::is_draw(const bgf::Player<char> &) const
{
    return n_moves == 9 && !has_word();
}

std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char) const
{
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            if (board[r][c] == ' ')
                for (char ch = 'A'; ch <= 'Z'; ++ch)
                    moves.emplace_back(r, c, ch);
    return moves;
}

WordAIPlayer::WordAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

std::optional<bgf::Move<char>> WordAIPlayer::choose_move()
{
    auto *real = dynamic_cast<const WordBoard *>(get_board_ptr());
    if (!real)
        return std::nullopt;

    auto moves = real->get_valid_moves('A');
    if (moves.empty())
        return std::nullopt;

    // Play a winning move if one exists
    for (const auto &m : moves)
    {
        WordBoard copy = *real;
        copy.update_board(m);
        if (copy.has_word())
            return m;
    }

    // Otherwise pick a random valid move
    static std::mt19937 rng{std::random_device{}()};
    std::uniform_int_distribution<int> dist(0, static_cast<int>(moves.size()) - 1);
    return moves[dist(rng)];
}

WordConsoleUI::WordConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players()
{
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    const char symbols[2] = {'1', '2'};

    for (int i = 0; i < 2; ++i)
    {
        std::string label = "Player " + std::to_string(i + 1);
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM)
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        else if (type == bgf::PlayerType::AI)
            players[i] = std::make_shared<WordAIPlayer>(name, symbols[i]);
        else
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
    }
    return players;
}

std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int x, y;
    char ch;
    std::cout << player.get_name() << ", enter row (0-2), col (0-2), and letter (A-Z): ";

    while (!(std::cin >> x >> y >> ch) || x < 0 || x > 2 || y < 0 || y > 2 ||
           !std::isalpha(static_cast<unsigned char>(ch)))
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row (0-2), col (0-2), and letter (A-Z): ";
    }

    return bgf::Move<char>(x, y, std::toupper(static_cast<unsigned char>(ch)));
}