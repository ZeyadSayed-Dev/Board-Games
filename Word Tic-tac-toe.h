#pragma once

#include "BoardGame_Framework.h"

#include <array>
#include <memory>
#include <optional>
#include <string>
#include <unordered_set>
#include <vector>

using WordDictionary = std::unordered_set<std::string>;

std::shared_ptr<const WordDictionary>
load_word_dictionary(const std::string& path);

class WordXOBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

    std::shared_ptr<const WordDictionary> dictionary;

    bool has_word_on_board() const;

public:
    explicit WordXOBoard(std::shared_ptr<const WordDictionary> dict);

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// ========== Console UI ==============

class WordXOConsoleUI : public bgf::ConsoleUI<char> {
public:
    WordXOConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
        setup_players() override;

    std::optional<bgf::Move<char>>
        get_human_move(const bgf::Player<char>& player) override;
};
