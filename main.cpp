#include "BoardGame_Framework.h"
#include "Numerical.h"
#include "InfinityXO_Game.h"
#include <iostream>

void play_numerical() {
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<Numerical>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_infinity() {
    auto ui = std::make_shared<InfinityXOConsoleUI>();
    auto board = std::make_shared<InfinityXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "      XO Board Games Menu\n"
            << "==============================\n"
            << "1. SUS (not ready yet)\n"
            << "2. Four-in-a-row (not ready yet)\n"
            << "3. 5 x 5 Tic Tac Toe (not ready yet)\n"
            << "4. Word Tic-tac-toe (not ready yet)\n"
            << "5. Misere Tic Tac Toe (not ready yet)\n"
            << "6. Diamond Tic-Tac-Toe (not ready yet)\n"
            << "7. 4 x 4 Tic-Tac-Toe (not ready yet)\n"
            << "8. Pyramid Tic-Tac-Toe (not ready yet)\n"
            << "9. Numerical Tic-Tac-Toe\n"
            << "10. Infinity Tic-Tac-Toe\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            std::cout << "This game is not ready yet.\n";
            break;
        case 9:
            play_numerical();
            break;
        case 10:
            play_infinity();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}
