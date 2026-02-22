#include "utils.h"
#include <algorithm>
#include <cctype>
#include <sys/stat.h>

Move::Move(int startRow, int startCol, int endRow, int endCol, bool isCapture, bool isSpecialMove)
    : startRow(startRow), startCol(startCol), endRow(endRow), endCol(endCol), isCapture(isCapture), isSpecialMove(isSpecialMove) {}

int Move::getStartRow() const {
    return startRow;
}

int Move::getStartCol() const {
    return startCol;
}

int Move::getEndRow() const {
    return endRow;
}

int Move::getEndCol() const {
    return endCol;
}

bool Move::getIsCapture() const {
    return isCapture;
}

bool Move::getIsSpecialMove() const {
    return isSpecialMove;
}

bool Move::operator==(const Move& other) const {
    return startRow == other.startRow && startCol == other.startCol && 
           endRow == other.endRow && endCol == other.endCol;
}

bool FileUtils::fileExists(const std::string& filename) {
    struct stat buffer;
    return (stat(filename.c_str(), &buffer) == 0);
}

bool FileUtils::deleteFile(const std::string& filename) {
    return remove(filename.c_str()) == 0;
}

std::string StringUtils::toLowerCase(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(), ::tolower);
    return result;
}

bool StringUtils::isNumeric(const std::string& str) {
    return !str.empty() && std::find_if(str.begin(), str.end(), [](char c) { return !std::isdigit(c); }) == str.end();
}