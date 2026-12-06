#include "BoardGame_Framework.h"
#include "game 13.h"
#include <iostream>
#include <limits>
#include <memory>
#include "Game_11.h"

void play_memory_xo() 
{
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}


void play_infinity_xo() {
    auto ui    = std::make_shared<player2>();
    auto board = std::make_shared<GameBoard>();

    auto players = ui->setup_players();                
    bgf::GameEngine<char> engine(board, players, ui);  
    engine.run();


int main() 
{
    while (true) 
    {
        std::cout << "\n==============================\n"
                  << " Board Games Menu\n"
                  << "==============================\n"
                  << "1. Memory Tic-Tac-Toe (3x3)\n"
                  << "0. Exit\n"
                  << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) 
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        if (choice == 1) 
        {
            play_memory_xo();
        }
        elif (choice == 2)
        {
            play_infinity_xo()
        {
        else
        {
            std::cout << "Invalid choice. Try again.\n";
        }
    }
    return 0;
}
//g++ -std=c++17 main.cpp "game 13.cpp" -o memory_game.exe
//./memory_game.exe
