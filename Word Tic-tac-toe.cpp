#include "Word Tic-tac-toe.h"

#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <utility>


// ========== Dictionary loading ==============

std::shared_ptr<const WordDictionary>
load_word_dictionary(const std::string& path) {
    std::ifstream in(path);
    if (!in) {
        return nullptr;
    }

    auto dict = std::make_shared<WordDictionary>();

    std::string word;
    while (in >> word) {
        if (word.size() != 3) {
            continue;
        }

        bool valid = true;
        for (char& c : word) {
            c = static_cast<char>(
                std::toupper(static_cast<unsigned char>(c)));
            if (c < 'A' || c > 'Z') {
                valid = false;
                break;
            }
        }

        if (valid) {
            dict->insert(word);
        }
    }

    if (dict->empty()) {
        return nullptr;
    }

    return dict;
}

// =================== WordXOBoard ==================

WordXOBoard::WordXOBoard(std::shared_ptr<const WordDictionary> dict)
    : bgf::Board<char>(3, 3, BLANK), dictionary(std::move(dict)) {
}

bool WordXOBoard::update_board(const bgf::Move<char>& move) {
    const int x = move.get_x();
    const int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    char letter = static_cast<char>(
        std::toupper(static_cast<unsigned char>(move.get_symbol())));

    if (letter < 'A' || letter > 'Z') {
        return false;
    }

    board[x][y] = letter;
    ++n_moves;
    return true;
}

bool WordXOBoard::has_word_on_board() const {
    if (!dictionary) {
        return false;
    }

    static const int lines[8][3][2] = {
        { {0, 0}, {0, 1}, {0, 2} },
        { {1, 0}, {1, 1}, {1, 2} },
        { {2, 0}, {2, 1}, {2, 2} },
        { {0, 0}, {1, 0}, {2, 0} },
        { {0, 1}, {1, 1}, {2, 1} },
        { {0, 2}, {1, 2}, {2, 2} },
        { {0, 0}, {1, 1}, {2, 2} },
        { {0, 2}, {1, 1}, {2, 0} }
    };

    for (const auto& line : lines) {
        std::string word;
        word.reserve(3);

        bool complete = true;
        for (int k = 0; k < 3; ++k) {
            const char c = board[line[k][0]][line[k][1]];
            if (c == BLANK) {
                complete = false;
                break;
            }
            word.push_back(c);
        }

        if (!complete) {
            continue;
        }

        if (dictionary->count(word) > 0) {
            return true;
        }

        const std::string reversed(word.rbegin(), word.rend());
        if (dictionary->count(reversed) > 0) {
            return true;
        }
    }

    return false;
}

bool WordXOBoard::is_win(const bgf::Player<char>&) const {
    return has_word_on_board();
}

bool WordXOBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == 9 && !has_word_on_board();
}

std::unique_ptr<bgf::Board<char>> WordXOBoard::clone() const {
    return std::make_unique<WordXOBoard>(*this);
}

std::vector<bgf::Move<char>> WordXOBoard::get_valid_moves(char) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(static_cast<std::size_t>(rows * columns * 26));

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] != BLANK) {
                continue;
            }

            for (char letter = 'A'; letter <= 'Z'; ++letter) {
                moves.emplace_back(i, j, letter);
            }
        }
    }

    return moves;
}

// ========== Console UI ==============

WordXOConsoleUI::WordXOConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
WordXOConsoleUI::setup_players() {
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
        create_player("Player 1", 'X'),
        create_player("Player 2", 'O')
    };
}

std::optional<bgf::Move<char>>
WordXOConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x = 0;
    int y = 0;
    char letter = ' ';

    std::cout << "\n" << player.get_name()
        << ", enter row, column and a letter (e.g. 0 0 C): ";

    while (!(std::cin >> x >> y >> letter) ||
           x < 0 || x > 2 || y < 0 || y > 2 ||
           !std::isalpha(static_cast<unsigned char>(letter))) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row, column and a letter: ";
    }

    letter = static_cast<char>(
        std::toupper(static_cast<unsigned char>(letter)));

    return bgf::Move<char>(x, y, letter);
}
