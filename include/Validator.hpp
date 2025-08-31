#pragma once

#include "Board.hpp"

namespace sudoku {

class Validator {
public:
    static bool isValidBoard(const Board& board);
    static bool isSolved(const Board& board);
    
private:
    static bool hasValidValues(const Board& board);
    static bool hasUniqueValues(const std::vector<int>& values);
};

} // namespace sudoku