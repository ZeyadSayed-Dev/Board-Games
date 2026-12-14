#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Numerical.h"
#include "InfinityXO_Game.h"
#include "Misere_Game.h"
#include "Four-in-a-row.h"
#include "SUS.h"
#include "Pyramid_Tic-Tac-Toe.h"
#include "Diamond_Game.h"
#include "FiveXO_Game.h"
#include "Word Tic-tac-toe.h"
#include "MemoryXO_Game.h"
#include <iostream>

void play_numerical()
{
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<Numerical>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_infinity()
{
    auto ui = std::make_shared<InfinityXOConsoleUI>();
    auto board = std::make_shared<InfinityXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_in_a_row()
{
    auto ui = std::make_shared<FourInARowConsoleUI>();
    auto board = std::make_shared<FourInARowBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_xo()
{
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_sus()
{
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_pyramid()
{
    auto ui = std::make_shared<PyramidConsoleUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_fivexo()
{
    auto ui = std::make_shared<FiveXOConsoleUI>();
    auto board = std::make_shared<FiveXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_wordxo()
{
    auto dict = load_word_dictionary("dic.txt");
    auto ui = std::make_shared<WordXOConsoleUI>();
    auto board = std::make_shared<WordXOBoard>(dict);
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_4x4_xo()
{
    std::cout << "4 x 4 Tic-Tac-Toe is not added yet.\n";
}

void play_memory()
{
    auto ui = std::make_shared<MemoryXOConsoleUI>();
    auto board = std::make_shared<MemoryXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main()
{
    while (true)
    {
        std::cout << "\n==============================\n"
                  << "      XO Board Games Menu\n"
                  << "==============================\n"
                  << "1. SUS\n"
                  << "2. Four-in-a-row\n"
                  << "3. 5 x 5 Tic Tac Toe\n"
                  << "4. Word Tic-tac-toe\n"
                  << "5. Misere Tic Tac Toe\n"
                  << "6. Diamond Tic-Tac-Toe\n"
                  << "7. 4 x 4 Tic-Tac-Toe (not ready yet)\n"
                  << "8. Pyramid Tic-Tac-Toe\n"
                  << "9. Numerical Tic-Tac-Toe\n"
                  << "10. Infinity Tic-Tac-Toe\n"
                  << "11. Memory Tic-Tac-Toe\n"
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

        switch (choice)
        {
        case 1:
            play_sus();
            break;
        case 2:
            play_four_in_a_row();
            break;
        case 3:
            play_fivexo();
            break;
        case 4:
            play_wordxo();
            break;
        case 5:
            play_misere();
            break;
        case 6:
            play_diamond();
            break;
        case 7:
            std::cout << "4 x 4 Tic-Tac-Toe is not added yet.\n";
            break;
        case 8:
            play_pyramid();
            break;
        case 9:
            play_numerical();
            break;
        case 10:
            play_infinity();
            break;
        case 11:
            play_memory();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}
