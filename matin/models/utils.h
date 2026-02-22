#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <vector>

class Move {
private:
    int startRow;
    int startCol;
    int endRow;
    int endCol;
    bool isCapture;
    bool isSpecialMove;

public:
    Move(int startRow, int startCol, int endRow, int endCol, bool isCapture = false, bool isSpecialMove = false);
    
    int getStartRow() const;
    int getStartCol() const;
    int getEndRow() const;
    int getEndCol() const;
    bool getIsCapture() const;
    bool getIsSpecialMove() const;
    
    bool operator==(const Move& other) const;
};

namespace FileUtils {
    bool fileExists(const std::string& filename);
    bool deleteFile(const std::string& filename);
}

namespace StringUtils {
    std::string toLowerCase(const std::string& str);
    bool isNumeric(const std::string& str);
}

#endif