#include "game5.h"


misereBoard::misereBoard() : bgf::Board<char>(3, 3, ' ') 
{
}
bool misereBoard::has_three_in_row(char s) const
{
    for (int i = 0; i < 3; ++i)
    {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s))
        {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
           (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}
bool misereBoard::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != ' ')
    {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}
bool misereBoard::is_win(const bgf::Player<char>& player) const
{
    return false;
}
bool misereBoard::is_lose(const bgf::Player<char>& player) const
{
    return has_three_in_row(player.get_symbol());
}
bool misereBoard::is_draw(const bgf::Player<char>& player) const
{
    return n_moves == 9 && !is_lose(player);
}
bool misereBoard::undo_move(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != move.get_symbol() || n_moves <= 0)
    {
        return false;
    }

    board[x][y] = ' ';
    --n_moves;
    return true;
}
std::unique_ptr<bgf::Board<char>> misereBoard::clone() const
{
    return std::make_unique<misereBoard>(*this);
}
std::vector<bgf::Move<char>>misereBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            if (board[i][j] == ' ')
            {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}
misereUI::misereUI() : bgf::ConsoleUI<char>(3) {}
std::array<std::shared_ptr<bgf::Player<char>>, 2>misereUI::setup_players()
{
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>>
    {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM)
        {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        if (type == bgf::PlayerType::AI)
        {
            return std::make_shared<misereplayer1>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')};
}
std::optional<bgf::Move<char>>misereUI::get_human_move(const bgf::Player<char>& player)
{
    int x, y;
    std::cout << player.get_name() << " (" << player.get_symbol() << "), enter your move (row and column): ";
    while (!(std::cin >> x >> y)|| x < 0 || x > 4 || y < 0 || y > 4)
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two integers for row and column: ";
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}
misereplayer1::misereplayer1(std::string name, char symbol)
: bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

std::optional<bgf::Move<char>>misereplayer1::choose_move()
{
    if (!boardPtr)
    {
        return std::nullopt;
    }

    auto* real = dynamic_cast<const misereBoard*>(boardPtr);
    if (!real) return std::nullopt;
    misereBoard board_copy = *real;
    char ai_sym = this->get_symbol();
    char opp_sym = (ai_sym == 'X') ? 'O' : 'X';

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move;

    for (const auto& move : board_copy.get_valid_moves(ai_sym))
    {
        board_copy.update_board(move);
        int score = minimax(board_copy, 0, false, ai_sym, opp_sym);
        board_copy.undo_move(move);

        if (!best_move || score > best_score)
        {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}
int misereplayer1::minimax(misereBoard& board, int depth, bool is_maximizing, char ai_sym, char opp_sym)
{
    if (board.has_three_in_row(ai_sym))
        return -10 + depth; 

    if (board.has_three_in_row(opp_sym))
        return 10 - depth;  

    if (board.get_n_moves() == 9)
        return 0;

    if (board.is_draw(*this))
    {
        return 0;
    }

    if (is_maximizing)
    {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : board.get_valid_moves(ai_sym))
        {
            board.update_board(move);
            int score = minimax(board, depth + 1, false, ai_sym, opp_sym);
            board.undo_move(move);
            best_score = std::max(best_score, score);
        }
        return best_score;
    }
    else
    {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : board.get_valid_moves(opp_sym))
        {
            board.update_board(move);
            int score = minimax(board, depth + 1, true, ai_sym, opp_sym);
            board.undo_move(move);
            best_score = std::min(best_score, score);
        }
        return best_score;
    }
}    