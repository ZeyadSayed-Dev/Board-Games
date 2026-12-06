#include "InfinityXO_Game.h"

#include <iostream>
#include <limits>
#include <utility>

// ============================================================
// InfinityXOBoard
// ============================================================

InfinityXOBoard::InfinityXOBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

int InfinityXOBoard::count_marks(char symbol) const {
    int count = 0;

    for (const auto& move : history) {
        if (move.get_symbol() == symbol) {
            ++count;
        }
    }

    return count;
}

int InfinityXOBoard::oldest_index(char symbol) const {
    for (int i = 0; i < static_cast<int>(history.size()); ++i) {
        if (history[i].get_symbol() == symbol) {
            return i;
        }
    }

    return -1;
}

bool InfinityXOBoard::update_board(const bgf::Move<char>& move) {
    const int x = move.get_x();
    const int y = move.get_y();
    const char symbol = move.get_symbol();

    // 1) Validate symbol and bounds.
    if (symbol != 'X' && symbol != 'O') {
        return false;
    }

    if (!in_bounds(x, y)) {
        return false;
    }

    // 2) Marks may only be placed on an empty cell.
    if (board[x][y] != BLANK) {
        return false;
    }

    // 3) Does the player already have 3 marks? Then the oldest must go.
    const int count = count_marks(symbol);
    const int oldest = oldest_index(symbol);
    const bool will_remove = (count == 3);

    // 4) If removing, make sure the oldest mark is really on the board.
    if (will_remove) {
        if (oldest == -1) {
            return false;
        }

        const int old_x = history[oldest].get_x();
        const int old_y = history[oldest].get_y();

        if (board[old_x][old_y] != symbol) {
            return false;
        }

        board[old_x][old_y] = BLANK;
        history.erase(history.begin() + oldest);
    }

    // 5) Place the new mark.
    board[x][y] = symbol;
    history.push_back(move);

    // 6) n_moves = number of marks currently on the board.
    n_moves = static_cast<int>(history.size());

    return true;
}

bool InfinityXOBoard::is_win(const bgf::Player<char>& player) const {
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

bool InfinityXOBoard::is_draw(const bgf::Player<char>&) const {
    // There are no draws in Infinity X-O.
    return false;
}

std::vector<bgf::Move<char>>
InfinityXOBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(static_cast<std::size_t>(rows * columns));

    // 1) Every empty cell.
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}

std::unique_ptr<bgf::Board<char>> InfinityXOBoard::clone() const {
    return std::make_unique<InfinityXOBoard>(*this);
}

std::vector<std::vector<char>> InfinityXOBoard::get_display_matrix() const {
    std::vector<std::vector<char>> display = board;

    const char symbols[] = { 'X', 'O' };
    for (char symbol : symbols) {
        if (count_marks(symbol) != 3) {
            continue;
        }

        const int oldest = oldest_index(symbol);
        if (oldest == -1) {
            continue;
        }

        const int x = history[oldest].get_x();
        const int y = history[oldest].get_y();

        if (display[x][y] == symbol) {
            display[x][y] = (symbol == 'X') ? 'x' : 'o';
        }
    }

    return display;
}

// ========== Console UI ==============

InfinityXOConsoleUI::InfinityXOConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
InfinityXOConsoleUI::setup_players() {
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
InfinityXOConsoleUI::get_human_move(const bgf::Player<char>& player) {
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
