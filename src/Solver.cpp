#include "Solver.hpp"
#include "Validator.hpp"
#include <algorithm>

namespace sudoku {

Board Solver::solve(const Board& board) {
    if (!Validator::isValidBoard(board)) {
        throw InvalidBoardError("Board is invalid");
    }
    
    Board workingBoard = board;
    
    if (solveRecursive(workingBoard)) {
        return workingBoard;
    } else {
        throw UnsolvablePuzzleError("No solution exists");
    }
}

bool Solver::solveRecursive(Board& board) {
    // If the board is already solved, return true
    if (Validator::isSolved(board)) {
        return true;
    }
    
    // Find the most constrained cell (cell with fewest possibilities)
    auto constrainedCell = findMostConstrainedCell(board);
    if (!constrainedCell) {
        return false; // No empty cells but not solved - invalid state
    }
    
    auto [row, col] = constrainedCell.value();
    auto possibleValues = board.getPossibleValues(row, col);
    
    // If no possible values, this path is invalid
    if (possibleValues.empty()) {
        return false;
    }
    
    // Try each possible value
    for (int value : possibleValues) {
        board.setCell(row, col, value);
        
        if (solveRecursive(board)) {
            return true;
        }
        
        // Backtrack
        board.setCell(row, col, Board::EMPTY_CELL);
    }
    
    return false;
}

std::optional<std::pair<size_t, size_t>> Solver::findMostConstrainedCell(const Board& board) {
    std::optional<std::pair<size_t, size_t>> bestCell;
    size_t minPossibilities = Board::SIZE + 1; // Start with a value larger than possible
    
    for (size_t row = 0; row < Board::SIZE; ++row) {
        for (size_t col = 0; col < Board::SIZE; ++col) {
            if (board.isEmpty(row, col)) {
                auto possibilities = board.getPossibleValues(row, col);
                if (possibilities.size() < minPossibilities) {
                    minPossibilities = possibilities.size();
                    bestCell = {row, col};
                    
                    // If we found a cell with only one possibility, we can return immediately
                    if (minPossibilities == 1) {
                        return bestCell;
                    }
                }
            }
        }
    }
    
    return bestCell;
}

} // namespace sudoku