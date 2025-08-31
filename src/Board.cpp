#include "Board.hpp"
#include <sstream>
#include <algorithm>

namespace sudoku {

Board::Board(const Grid& grid) : grid_(grid) {
    validateDimensions();
}

void Board::validateDimensions() const {
    if (grid_.size() != SIZE) {
        throw InvalidBoardError("Invalid number of rows");
    }
    
    for (const auto& row : grid_) {
        if (row.size() != SIZE) {
            throw InvalidBoardError("Invalid number of columns in a row");
        }
    }
}

int Board::getCell(size_t row, size_t col) const {
    if (row >= SIZE || col >= SIZE) {
        throw InvalidBoardError("Cell index out of bounds");
    }
    return grid_[row][col];
}

void Board::setCell(size_t row, size_t col, int value) {
    if (row >= SIZE || col >= SIZE) {
        throw InvalidBoardError("Cell index out of bounds");
    }
    if (value < 0 || value > 9) {
        throw InvalidBoardError("Cell value must be between 0 and 9");
    }
    grid_[row][col] = value;
}

std::vector<int> Board::getRow(size_t row) const {
    if (row >= SIZE) {
        throw InvalidBoardError("Row index out of bounds");
    }
    return std::vector<int>(grid_[row].begin(), grid_[row].end());
}

std::vector<int> Board::getColumn(size_t col) const {
    if (col >= SIZE) {
        throw InvalidBoardError("Column index out of bounds");
    }
    
    std::vector<int> column;
    column.reserve(SIZE);
    for (size_t row = 0; row < SIZE; ++row) {
        column.push_back(grid_[row][col]);
    }
    return column;
}

std::vector<int> Board::getBox(size_t row, size_t col) const {
    if (row >= SIZE || col >= SIZE) {
        throw InvalidBoardError("Cell index out of bounds");
    }
    
    std::vector<int> box;
    box.reserve(SIZE);
    
    size_t startRow = getBoxStartIndex(row);
    size_t startCol = getBoxStartIndex(col);
    
    for (size_t i = 0; i < BOX_SIZE; ++i) {
        for (size_t j = 0; j < BOX_SIZE; ++j) {
            box.push_back(grid_[startRow + i][startCol + j]);
        }
    }
    
    return box;
}

bool Board::isEmpty(size_t row, size_t col) const {
    return getCell(row, col) == EMPTY_CELL;
}

std::optional<std::pair<size_t, size_t>> Board::findEmptyCell() const {
    for (size_t row = 0; row < SIZE; ++row) {
        for (size_t col = 0; col < SIZE; ++col) {
            if (isEmpty(row, col)) {
                return std::make_pair(row, col);
            }
        }
    }
    return std::nullopt;
}

std::set<int> Board::getPossibleValues(size_t row, size_t col) const {
    if (!isEmpty(row, col)) {
        return {};
    }
    
    std::set<int> usedValues;
    
    // Check row
    auto rowValues = getRow(row);
    for (int value : rowValues) {
        if (value != EMPTY_CELL) {
            usedValues.insert(value);
        }
    }
    
    // Check column
    auto colValues = getColumn(col);
    for (int value : colValues) {
        if (value != EMPTY_CELL) {
            usedValues.insert(value);
        }
    }
    
    // Check box
    auto boxValues = getBox(row, col);
    for (int value : boxValues) {
        if (value != EMPTY_CELL) {
            usedValues.insert(value);
        }
    }
    
    // Get possible values (1-9 minus used values)
    std::set<int> possibleValues;
    for (int i = 1; i <= 9; ++i) {
        if (usedValues.find(i) == usedValues.end()) {
            possibleValues.insert(i);
        }
    }
    
    return possibleValues;
}

bool Board::isValid() const {
    // Check rows
    for (size_t row = 0; row < SIZE; ++row) {
        std::set<int> rowValues;
        for (size_t col = 0; col < SIZE; ++col) {
            int value = getCell(row, col);
            if (value != EMPTY_CELL) {
                if (rowValues.find(value) != rowValues.end()) {
                    return false;
                }
                rowValues.insert(value);
            }
        }
    }
    
    // Check columns
    for (size_t col = 0; col < SIZE; ++col) {
        std::set<int> colValues;
        for (size_t row = 0; row < SIZE; ++row) {
            int value = getCell(row, col);
            if (value != EMPTY_CELL) {
                if (colValues.find(value) != colValues.end()) {
                    return false;
                }
                colValues.insert(value);
            }
        }
    }
    
    // Check boxes
    for (size_t boxRow = 0; boxRow < SIZE; boxRow += BOX_SIZE) {
        for (size_t boxCol = 0; boxCol < SIZE; boxCol += BOX_SIZE) {
            std::set<int> boxValues;
            for (size_t i = 0; i < BOX_SIZE; ++i) {
                for (size_t j = 0; j < BOX_SIZE; ++j) {
                    int value = getCell(boxRow + i, boxCol + j);
                    if (value != EMPTY_CELL) {
                        if (boxValues.find(value) != boxValues.end()) {
                            return false;
                        }
                        boxValues.insert(value);
                    }
                }
            }
        }
    }
    
    return true;
}

const Board::Grid& Board::getGrid() const {
    return grid_;
}

bool Board::operator==(const Board& other) const {
    return grid_ == other.grid_;
}

bool Board::operator!=(const Board& other) const {
    return !(*this == other);
}

size_t Board::getBoxStartIndex(size_t index) const {
    return (index / BOX_SIZE) * BOX_SIZE;
}

std::ostream& operator<<(std::ostream& os, const Board& board) {
    for (size_t i = 0; i < Board::SIZE; ++i) {
        if (i % Board::BOX_SIZE == 0 && i != 0) {
            for (size_t j = 0; j < Board::SIZE + Board::BOX_SIZE - 1; ++j) {
                os << "--";
            }
            os << "\n";
        }
        
        for (size_t j = 0; j < Board::SIZE; ++j) {
            if (j % Board::BOX_SIZE == 0 && j != 0) {
                os << "| ";
            }
            
            int value = board.getCell(i, j);
            if (value == Board::EMPTY_CELL) {
                os << ". ";
            } else {
                os << value << " ";
            }
        }
        os << "\n";
    }
    return os;
}

} // namespace sudoku