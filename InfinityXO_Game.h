#pragma once
#include "BoardGame_Framework.h"

#include <array>
#include <cstddef>
#include <deque>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class InfinityXOBoard : public bgf::Board<char> {
    
private:
    static constexpr char BLANK = ' ';
    std::deque<bgf::Move<char>> history;
    int count_marks(char symbol) const;
    int oldest_index(char symbol) const;

public:
    InfinityXOBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;

    std::vector<std::vector<char>> get_display_matrix() const override;
};

// ========== Console UI ==============

class InfinityXOConsoleUI : public bgf::ConsoleUI<char> {
public:
    InfinityXOConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
        setup_players() override;

    std::optional<bgf::Move<char>>
        get_human_move(const bgf::Player<char>& player) override;
};
