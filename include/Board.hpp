#pragma once

#include <array>
#include <vector>
#include <optional>
#include <set>
#include <iostream>
#include "Exceptions.hpp"

namespace sudoku {

class Board {
public:
    static constexpr size_t SIZE = 9;
    static constexpr size_t BOX_SIZE = 3;
    static constexpr int EMPTY_CELL = 0;
    
    using Grid = std::array<std::array<int, SIZE>, SIZE>;
    
    // Board() = default;
    Board(const Board&) = default;
    explicit Board(const Grid& grid);
    
    // Accessors
    int getCell(size_t row, size_t col) const;
    void setCell(size_t row, size_t col, int value);
    
    // Board analysis
    std::vector<int> getRow(size_t row) const;
    std::vector<int> getColumn(size_t col) const;
    std::vector<int> getBox(size_t row, size_t col) const;
    bool isEmpty(size_t row, size_t col) const;
    std::optional<std::pair<size_t, size_t>> findEmptyCell() const;
    std::set<int> getPossibleValues(size_t row, size_t col) const;
    
    // Validation
    bool isValid() const;
    
    // Utility
    const Grid& getGrid() const;
    
    // Operators
    bool operator==(const Board& other) const;
    bool operator!=(const Board& other) const;
    
    // Output
    friend std::ostream& operator<<(std::ostream& os, const Board& board);
    
private:
    Grid grid_{};
    
    void validateDimensions() const;
    size_t getBoxStartIndex(size_t index) const;
};

} // namespace sudoku