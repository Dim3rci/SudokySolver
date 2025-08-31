#pragma once

#include "Board.hpp"
#include "Exceptions.hpp"

namespace sudoku {

class Solver {
public:
    // static Board solve(Board& board);
    static Board solve(const Board& board);
    
private:
    static bool solveRecursive(Board& board);
    static std::optional<std::pair<size_t, size_t>> findMostConstrainedCell(const Board& board);
};

} // namespace sudoku