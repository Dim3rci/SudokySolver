#include "Board.hpp"
#include "Solver.hpp"
#include "Validator.hpp"
#include "FileParser.hpp"
#include <iostream>
#include <chrono>

using namespace sudoku;

void printUsage(const std::string& programName) {
    std::cout << "Usage: " << programName << " [filename|puzzle]" << std::endl;
    std::cout << "  filename: Path to a Sudoku puzzle file" << std::endl;
    std::cout << "  puzzle:   Sudoku puzzle as a string (81 characters)" << std::endl;
    std::cout << "  If no argument provided, uses built-in example" << std::endl;
}

Board getBoard(int argc, char* argv[]) {
    if (argc == 2) {
        std::string input = argv[1];
        
        try {
            // Check if input is a file path or a puzzle string
            if (input.length() == 81 && input.find_first_not_of("0123456789.") == std::string::npos) {
                // It's a puzzle string
                return FileParser::parseFromString(input);
            } else {
                // Assume it's a file path
                return FileParser::parseFromFile(input);
            }
        } catch (const SudokuError& e) {
            std::cerr << "Error parsing input: " << e.what() << std::endl;
            printUsage(argv[0]);
            throw;
        }
    } else {
        Board::Grid puzzle = {{
            {5, 3, 0, 0, 7, 0, 0, 0, 0},
            {6, 0, 0, 1, 9, 5, 0, 0, 0},
            {0, 9, 8, 0, 0, 0, 0, 6, 0},
            {8, 0, 0, 0, 6, 0, 0, 0, 3},
            {4, 0, 0, 8, 0, 3, 0, 0, 1},
            {7, 0, 0, 0, 2, 0, 0, 0, 6},
            {0, 6, 0, 0, 0, 0, 2, 8, 0},
            {0, 0, 0, 4, 1, 9, 0, 0, 5},
            {0, 0, 0, 0, 8, 0, 0, 7, 9}
        }};
        return Board(puzzle);
    }
}

int main(int argc, char* argv[]) {

    try {
        Board board = getBoard(argc, argv);

        std::cout << "Original Sudoku puzzle:" << std::endl;
        std::cout << board << std::endl;

        auto start = std::chrono::high_resolution_clock::now();
        Board solved = Solver::solve(board);
        
        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        
        std::cout << "Solved Sudoku puzzle:" << std::endl;
        std::cout << solved << std::endl;
        
        std::cout << "Time taken: " << duration.count() << " ms" << std::endl;
        
        if (Validator::isSolved(solved)) {
            std::cout << "Solution is valid!" << std::endl;
        } else {
            std::cout << "Solution is invalid!" << std::endl;
            return 1;
        }  
    } catch (const SudokuError& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Unexpected error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}