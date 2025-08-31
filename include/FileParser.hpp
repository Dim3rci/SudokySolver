#pragma once

#include "Board.hpp"
#include "Exceptions.hpp"
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <regex>

namespace sudoku {

class FileParser {
public:
    static Board parseFromFile(const std::string& filename);
    static Board parseFromString(const std::string& content);
    
    enum class Format {
        AUTO_DETECT,
        GRID,      // 9x9 grid with numbers
        LINE,      // Single line with 81 characters
        CSV        // Comma separated values
    };
    
    static Board parse(const std::string& content, Format format);

private:
    static Format detectFormat(const std::string& content);
    static Board parseGridFormat(const std::string& content);
    static Board parseLineFormat(const std::string& content);
    static Board parseCSVFormat(const std::string& content);
    
    static void validateParsedGrid(const Board::Grid& grid);
    static int charToInt(char c);
};

} // namespace sudoku