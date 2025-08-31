#include "FileParser.hpp"
#include <iostream>
#include <algorithm>

namespace sudoku {

Board FileParser::parseFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw SudokuError("Cannot open file: " + filename);
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string content = buffer.str();
    
    file.close();
    
    return parseFromString(content);
}

Board FileParser::parseFromString(const std::string& content) {
    if (content.empty()) {
        throw InvalidBoardError("Empty content");
    }
    
    Format format = detectFormat(content);
    return parse(content, format);
}

Board FileParser::parse(const std::string& content, Format format) {
    switch (format) {
        case Format::GRID:
            return parseGridFormat(content);
        case Format::LINE:
            return parseLineFormat(content);
        case Format::CSV:
            return parseCSVFormat(content);
        case Format::AUTO_DETECT:
        default:
            return parseFromString(content); // Recursive call with detected format
    }
}

FileParser::Format FileParser::detectFormat(const std::string& content) {
    // Count lines to determine format
    std::istringstream stream(content);
    std::string line;
    size_t lineCount = 0;
    
    while (std::getline(stream, line)) {
        if (!line.empty()) {
            lineCount++;
        }
    }
    
    // If we have exactly 9 lines, it's probably grid format
    if (lineCount == 9) {
        return Format::GRID;
    }
    
    // If we have 1 line with exactly 81 characters, it's line format
    std::string cleanContent = content;
    cleanContent.erase(std::remove(cleanContent.begin(), cleanContent.end(), '\n'), cleanContent.end());
    cleanContent.erase(std::remove(cleanContent.begin(), cleanContent.end(), '\r'), cleanContent.end());
    
    if (cleanContent.length() == 81) {
        return Format::LINE;
    }
    
    // If we find many commas, it's CSV format
    if (std::count(cleanContent.begin(), cleanContent.end(), ',') >= 80) {
        return Format::CSV;
    }
    
    // Default to grid format
    return Format::GRID;
}

Board FileParser::parseGridFormat(const std::string& content) {
    Board::Grid grid;
    std::istringstream stream(content);
    std::string line;
    size_t row = 0;
    
    while (std::getline(stream, line) && row < Board::SIZE) {
        // Skip empty lines
        if (line.empty()) continue;
        
        // Remove comments
        size_t commentPos = line.find('#');
        if (commentPos != std::string::npos) {
            line = line.substr(0, commentPos);
        }
        
        std::istringstream lineStream(line);
        size_t col = 0;
        char c;
        
        while (lineStream >> c && col < Board::SIZE) {
            if (c == '.' || c == '0') {
                grid[row][col] = Board::EMPTY_CELL;
            } else if (std::isdigit(c)) {
                grid[row][col] = c - '0';
            } else {
                // Skip non-digit characters (spaces, tabs, etc.)
                continue;
            }
            col++;
        }
        
        // If we didn't read enough columns, fill with empty cells
        while (col < Board::SIZE) {
            grid[row][col] = Board::EMPTY_CELL;
            col++;
        }
        
        row++;
    }
    
    // Fill remaining rows with empty cells if needed
    while (row < Board::SIZE) {
        for (size_t col = 0; col < Board::SIZE; col++) {
            grid[row][col] = Board::EMPTY_CELL;
        }
        row++;
    }
    
    validateParsedGrid(grid);
    return Board(grid);
}

Board FileParser::parseLineFormat(const std::string& content) {
    Board::Grid grid;
    std::string cleanContent = content;
    
    // Remove all whitespace
    cleanContent.erase(std::remove_if(cleanContent.begin(), cleanContent.end(), 
        [](unsigned char c) { return std::isspace(c); }), cleanContent.end());
    
    if (cleanContent.length() != 81) {
        throw InvalidBoardError("Line format must contain exactly 81 characters");
    }
    
    for (size_t i = 0; i < 81; i++) {
        size_t row = i / 9;
        size_t col = i % 9;
        char c = cleanContent[i];
        
        if (c == '.' || c == '0') {
            grid[row][col] = Board::EMPTY_CELL;
        } else if (std::isdigit(c)) {
            grid[row][col] = c - '0';
        } else {
            throw InvalidBoardError("Invalid character in line format: " + std::string(1, c));
        }
    }
    
    validateParsedGrid(grid);
    return Board(grid);
}

Board FileParser::parseCSVFormat(const std::string& content) {
    Board::Grid grid;
    std::string cleanContent = content;
    
    // Remove all whitespace
    cleanContent.erase(std::remove_if(cleanContent.begin(), cleanContent.end(), 
        [](unsigned char c) { return std::isspace(c); }), cleanContent.end());
    
    std::istringstream stream(cleanContent);
    std::string token;
    size_t index = 0;
    
    while (std::getline(stream, token, ',') && index < 81) {
        size_t row = index / 9;
        size_t col = index % 9;
        
        if (token.empty() || token == "." || token == "0") {
            grid[row][col] = Board::EMPTY_CELL;
        } else if (token.length() == 1 && std::isdigit(token[0])) {
            grid[row][col] = std::stoi(token);
        } else {
            throw InvalidBoardError("Invalid value in CSV format: " + token);
        }
        
        index++;
    }
    
    // Fill remaining cells with empty values
    while (index < 81) {
        size_t row = index / 9;
        size_t col = index % 9;
        grid[row][col] = Board::EMPTY_CELL;
        index++;
    }
    
    validateParsedGrid(grid);
    return Board(grid);
}

void FileParser::validateParsedGrid(const Board::Grid& grid) {
    // Basic validation - check if all values are between 0-9
    for (size_t row = 0; row < Board::SIZE; row++) {
        for (size_t col = 0; col < Board::SIZE; col++) {
            int value = grid[row][col];
            if (value < 0 || value > 9) {
                throw InvalidBoardError("Invalid cell value: " + std::to_string(value));
            }
        }
    }
}

int FileParser::charToInt(char c) {
    if (c == '.' || c == '0') {
        return Board::EMPTY_CELL;
    } else if (std::isdigit(c)) {
        return c - '0';
    } else {
        throw InvalidBoardError("Invalid character: " + std::string(1, c));
    }
}

} // namespace sudoku