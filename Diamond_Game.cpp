#include "Diamond_Game.h"
#include <iostream>

DiamondBoard::DiamondBoard()
    : bgf::Board<char>(7, 7, BLOCKED) {
    for (int r = 0; r < 7; ++r) {
        for (int c = 0; c < 7; ++c) {
            int dr = r - 3; if (dr < 0) dr = -dr;
            int dc = c - 3; if (dc < 0) dc = -dc;
            if (dr + dc <= 3) board[r][c] = BLANK;
            else board[r][c] = BLOCKED;
        }
    }
}

bool DiamondBoard::is_playable(int r, int c) const {
    if (!in_bounds(r, c)) return false;
    return board[r][c] != BLOCKED;
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!is_playable(x, y) || board[x][y] != BLANK) return false;
    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    const int drs[4] = {0, 1, 1, 1};
    const int dcs[4] = {1, 0, 1, -1};

    struct Line { int r, c, d, len; };
    std::vector<Line> lines3;
    std::vector<Line> lines4;

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            for (int d = 0; d < 4; ++d) {
                bool ok4 = true;
                for (int k = 0; k < 4; ++k) {
                    int rr = r + k * drs[d], cc = c + k * dcs[d];
                    if (!is_playable(rr, cc) || board[rr][cc] != s) { ok4 = false; break; }
                }
                if (ok4) lines4.push_back({r, c, d, 4});

                bool ok3 = true;
                for (int k = 0; k < 3; ++k) {
                    int rr = r + k * drs[d], cc = c + k * dcs[d];
                    if (!is_playable(rr, cc) || board[rr][cc] != s) { ok3 = false; break; }
                }
                if (ok3) lines3.push_back({r, c, d, 3});
            }
        }
    }

    for (const auto& l4 : lines4) {
        for (const auto& l3 : lines3) {
            if (l3.d == l4.d) continue;
            for (int i = 0; i < 4; ++i) {
                int r4 = l4.r + i * drs[l4.d];
                int c4 = l4.c + i * dcs[l4.d];
                for (int j = 0; j < 3; ++j) {
                    int r3 = l3.r + j * drs[l3.d];
                    int c3 = l3.c + j * dcs[l3.d];
                    if (r4 == r3 && c4 == c3) return true;
                }
            }
        }
    }
    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    if (is_win(player)) return false;
    return get_valid_moves(player.get_symbol()).empty();
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (is_playable(r, c) && board[r][c] == BLANK) {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}

std::vector<std::vector<char>> DiamondBoard::get_display_matrix() const {
    auto m = bgf::Board<char>::get_display_matrix();
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (m[r][c] == BLOCKED) m[r][c] = ' ';
        }
    }
    return m;
}

DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        std::cout << "Choose " << label << " type:\n"
            << "1. Human\n"
            << "2. Random Computer\n> ";
        int choice = 1;
        while (!(std::cin >> choice) || choice < 1 || choice > 2) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid choice. Enter 1 or 2: ";
        }
        if (choice == 2) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return { create_player("Player X", 'X'), create_player("Player O", 'O') };
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol() << "), enter row and col (0-6): ";
    while (!(std::cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Invalid input. Enter row and col (0-6): ";
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}

void play_diamond() {
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
