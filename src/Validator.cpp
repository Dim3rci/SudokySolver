#include "Validator.hpp"
#include <set>

namespace sudoku {

bool Validator::isValidBoard(const Board& board) {
    if (!hasValidValues(board)) {
        return false;
    }
    
    // Check rows
    for (size_t row = 0; row < Board::SIZE; ++row) {
        std::vector<int> rowValues = board.getRow(row);
        if (!hasUniqueValues(rowValues)) {
            return false;
        }
    }
    
    // Check columns
    for (size_t col = 0; col < Board::SIZE; ++col) {
        std::vector<int> colValues = board.getColumn(col);
        if (!hasUniqueValues(colValues)) {
            return false;
        }
    }
    
    // Check boxes
    for (size_t boxRow = 0; boxRow < Board::SIZE; boxRow += Board::BOX_SIZE) {
        for (size_t boxCol = 0; boxCol < Board::SIZE; boxCol += Board::BOX_SIZE) {
            std::vector<int> boxValues = board.getBox(boxRow, boxCol);
            if (!hasUniqueValues(boxValues)) {
                return false;
            }
        }
    }
    
    return true;
}

bool Validator::isSolved(const Board& board) {
    if (!isValidBoard(board)) {
        return false;
    }
    
    // Check if there are any empty cells
    for (size_t row = 0; row < Board::SIZE; ++row) {
        for (size_t col = 0; col < Board::SIZE; ++col) {
            if (board.isEmpty(row, col)) {
                return false;
            }
        }
    }
    
    return true;
}

bool Validator::hasValidValues(const Board& board) {
    for (size_t row = 0; row < Board::SIZE; ++row) {
        for (size_t col = 0; col < Board::SIZE; ++col) {
            int value = board.getCell(row, col);
            if (value < Board::EMPTY_CELL || value > 9) {
                return false;
            }
        }
    }
    return true;
}

bool Validator::hasUniqueValues(const std::vector<int>& values) {
    std::set<int> uniqueValues;
    
    for (int value : values) {
        if (value != Board::EMPTY_CELL) {
            if (uniqueValues.find(value) != uniqueValues.end()) {
                return false;
            }
            uniqueValues.insert(value);
        }
    }
    
    return true;
}

} // namespace sudoku