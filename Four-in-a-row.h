#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class FourInARowBoard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';
    static constexpr int ROWS = 6;
    static constexpr int COLOMNS = 7;

    int find_lowest_empty_row(int col) const;
    bool check_four_in_row(char sym) const;

public:
    FourInARowBoard();

    bool update_board(const bgf::Move<char> &move);
    bool is_win(const bgf::Player<char> &player) const;
    bool is_draw(const bgf::Player<char> &player) const;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const;
};

class FourInARowConsoleUI : public bgf::ConsoleUI<char>
{
public:
    FourInARowConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players();
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player);
};
