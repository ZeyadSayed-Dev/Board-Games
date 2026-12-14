#include "MemoryXO_Game.h"

#include <iostream>
#include <limits>
#include <string>

MemoryXOBoard::MemoryXOBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool MemoryXOBoard::update_board(const bgf::Move<char>& move) {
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

bool MemoryXOBoard::is_win(const bgf::Player<char>& player) const {
    const char s = player.get_symbol();

    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
        (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

bool MemoryXOBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> MemoryXOBoard::clone() const {
    return std::make_unique<MemoryXOBoard>(*this);
}

std::vector<bgf::Move<char>> MemoryXOBoard::get_valid_moves(char symbol) const {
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

std::vector<std::vector<char>> MemoryXOBoard::get_display_matrix() const {
    std::vector<std::vector<char>> display = board;

    for (auto& row : display) {
        for (char& cell : row) {
            if (cell != BLANK) {
                cell = HIDDEN;
            }
        }
    }

    return display;
}

// ========== Console UI ==============

MemoryXOConsoleUI::MemoryXOConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
MemoryXOConsoleUI::setup_players() {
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
MemoryXOConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x = 0;
    int y = 0;

    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
