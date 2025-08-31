#pragma once

#include <stdexcept>
#include <string>

namespace sudoku {

class SudokuError : public std::runtime_error {
public:
    explicit SudokuError(const std::string& message) 
        : std::runtime_error(message) {}
};

class InvalidBoardError : public SudokuError {
public:
    explicit InvalidBoardError(const std::string& message) 
        : SudokuError("Invalid board: " + message) {}
};

class UnsolvablePuzzleError : public SudokuError {
public:
    explicit UnsolvablePuzzleError(const std::string& message) 
        : SudokuError("Unsolvable puzzle: " + message) {}
};

} // namespace sudoku