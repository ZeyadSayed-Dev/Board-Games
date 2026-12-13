#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
class SUSBoard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';
    int score_s;
    int score_u;
    int count_Of_suslines() const;

public:
    SUSBoard();
    int get_score_s() const;
    int get_score_u() const;
    bool update_board(const bgf::Move<char> &move);
    bool is_win(const bgf::Player<char> &player) const;
    bool is_lose(const bgf::Player<char> &player) const;
    bool is_draw(const bgf::Player<char> &player) const;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const;
};
class SUSConsoleUI : public bgf::ConsoleUI<char>
{
public:
    SUSConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players();
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player);
};
