#include "FiveXO_Game.h"

#include <iostream>
#include <limits>
#include <string>

namespace {
    char other_symbol(char symbol) {
        return (symbol == 'X') ? 'O' : 'X';
    }
}

FiveXOBoard::FiveXOBoard()
    : bgf::Board<char>(5, 5, BLANK) {
}

bool FiveXOBoard::update_board(const bgf::Move<char>& move) {
    const int x = move.get_x();
    const int y = move.get_y();
    const char symbol = move.get_symbol();

    if (symbol != 'X' && symbol != 'O') {
        return false;
    }

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = symbol;
    ++n_moves;
    return true;
}

int FiveXOBoard::count_sequences(char symbol) const {
    int count = 0;

    //Horizontal 
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c + 2 < columns; ++c) {
            if (board[r][c] == symbol &&
                board[r][c + 1] == symbol &&
                board[r][c + 2] == symbol) {
                ++count;
            }
        }
    }

    //Vertical
    for (int c = 0; c < columns; ++c) {
        for (int r = 0; r + 2 < rows; ++r) {
            if (board[r][c] == symbol &&
                board[r + 1][c] == symbol &&
                board[r + 2][c] == symbol) {
                ++count;
            }
        }
    }

    //Diagonal [left to right]
    for (int r = 0; r + 2 < rows; ++r) {
        for (int c = 0; c + 2 < columns; ++c) {
            if (board[r][c] == symbol &&
                board[r + 1][c + 1] == symbol &&
                board[r + 2][c + 2] == symbol) {
                ++count;
            }
        }
    }

    //Diagonal [right to left]
    for (int r = 0; r + 2 < rows; ++r) {
        for (int c = 2; c < columns; ++c) {
            if (board[r][c] == symbol &&
                board[r + 1][c - 1] == symbol &&
                board[r + 2][c - 2] == symbol) {
                ++count;
            }
        }
    }

    return count;
}

bool FiveXOBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < rows * columns - 1) {
        return false;
    }

    const char me = player.get_symbol();
    return count_sequences(me) > count_sequences(other_symbol(me));
}

bool FiveXOBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < rows * columns - 1) {
        return false;
    }

    const char me = player.get_symbol();
    return count_sequences(me) < count_sequences(other_symbol(me));
}

bool FiveXOBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < rows * columns - 1) {
        return false;
    }

    const char me = player.get_symbol();
    return count_sequences(me) == count_sequences(other_symbol(me));
}

std::unique_ptr<bgf::Board<char>> FiveXOBoard::clone() const {
    return std::make_unique<FiveXOBoard>(*this);
}

std::vector<bgf::Move<char>> FiveXOBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(static_cast<std::size_t>(rows * columns));

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}

// ========== Console UI ==============

FiveXOConsoleUI::FiveXOConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
FiveXOConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {

        const std::string name = prompt_player_name(label);

        int kind = 1;
        std::cout << "Choose " << label << " type:\n"
            << "1. Human\n"
            << "2. Random Computer\n> ";

        while (!(std::cin >> kind) || kind < 1 || kind > 2) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Enter 1 or 2: ";
        }

        if (kind == 2) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }

        return std::make_shared<bgf::Player<char>>(
            name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>>
FiveXOConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x = 0;
    int y = 0;

    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
