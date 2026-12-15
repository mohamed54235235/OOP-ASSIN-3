#include "BoardGame_Framework.h"
#include <iostream>
#include <limits>
#include <memory>
#include "Game_11.h"
#include "Game3.h"
#include "game5.h"
#include "Game_2.h"
#include "game7.h"
#include "game6.h"
#include "Game 4.h"
#include "Game_1.h"
#include "game9.h"
#include "game 13.h"
#include "Game_8.h"

void play_memory_xo()
{
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_infinity_xo()
{
    auto ui = std::make_shared<player2>();
    auto board = std::make_shared<GameBoard>();

    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_five_by_five_xo()
{
    auto ui = std::make_shared<FiveByFiveConsoleUI>();
    auto board = std::make_shared<FiveByFiveBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();

    std::cout << "Final Score -> X: " << board->count_three_in_row('X') << " | O: " << board->count_three_in_row('O') << "\n";
}

void play_misere_xo()
{
    auto ui = std::make_shared<misereUI>();
    auto board = std::make_shared<misereBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_four_in_a_row()
{
    auto ui = std::make_shared<FIR_ConsoleUI>();
    auto board = std::make_shared<FIR_Board>();

    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_four_by_four_xo()
{
    auto ui = std::make_shared<initialUI>();
    auto board = std::make_shared<initialBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_diamond_xo()
{
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_word_xo()
{
    auto ui = std::make_shared<WordConsoleUI>();
    auto board = std::make_shared<WordBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_SUS()
{
    auto ui = std::make_shared<SUS_Player2>();
    auto board = std::make_shared<SUS_Board>();

    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_numerical_xo()
{
    auto ui = std::make_shared<NumericalUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> engine(board, players, ui);
    engine.run();
}

void play_PYR() {
    auto ui    = std::make_shared<PYR_Player2>();
    auto board = std::make_shared<PYR_Board>();

    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

int main()
{
    while (true)
    {
        std::cout << "\n==============================\n"
                  << " Board Games Menu\n"
                  << "==============================\n"
                  << "1. Memory Tic-Tac-Toe (3x3)\n"
                  << "2. Infinity Tic-Tac-Toe\n"
                  << "3. 5x5_Tic_Tac_Toe\n"
                  << "4. Misere Tic-Tac-Toe\n"
                  << "5. Four in a row\n"
                  << "6. 4x4 Moving Tic-Tac-Toe\n"
                  << "7. Diamond Tic-Tac-Toe\n"
                  << "8. word-xo\n"
                  << "9. SUS\n"
                  << "10. Numerical Tic-Tac-Toe\n"
                  << "11. Pyramid Tic-Tac-Toe\n"
                  << "0. Exit\n"
                  << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice))
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0)
            break;

        if (choice == 1)
        {
            play_memory_xo();
        }
        else if (choice == 2)
        {
            play_infinity_xo();
        }
        else if (choice == 3)
        {
            play_five_by_five_xo();
        }
        else if (choice == 4)
        {
            play_misere_xo();
        }
        else if (choice == 5)
        {
            play_four_in_a_row();
        }
        else if (choice == 6)
        {
            play_four_by_four_xo();
        }
        else if (choice == 7)
        {
            play_diamond_xo();
        }
        else if (choice == 8)
        {
            play_word_xo();
        }
        else if (choice == 9)
        {
            play_SUS();
        }
        else if (choice == 10)
        {
            play_numerical_xo();
        }
        else if (choice == 11)
        {
            play_PYR();
        }       
        else
        {
            std::cout << "Invalid choice. Try again.\n";
        }
    }
    return 0;
}

// g++ -std=c++17 Main.cpp "game 13.cpp" Game_11.cpp Game3.cpp game5.cpp Game_2.cpp game7.cpp game6.cpp "Game 4.cpp" Game_1.cpp game9.cpp -o board_games.exe
// .\board_games.exe
