#include "pieces.h"
#include "Board.h"

Piece::Piece(bool white) : isWhite(white), isAlive(true), hasMoved(false) {}

Piece::~Piece() {}

bool Piece::getIsWhite() const {
    return isWhite;
}

bool Piece::getIsAlive() const {
    return isAlive;
}

void Piece::setIsAlive(bool alive) {
    isAlive = alive;
}

bool Piece::getHasMoved() const {
    return hasMoved;
}

void Piece::setHasMoved(bool moved) {
    hasMoved = moved;
}

Pawn::Pawn(bool white) : Piece(white), justMovedTwoSquares(false) {}

bool Pawn::canMove(Board* board, int startRow, int startCol, int endRow, int endCol) {
    int direction = isWhite ? -1 : 1;
    
    if (startCol == endCol && endRow == startRow + direction) {
        return board->getPiece(endRow, endCol) == nullptr;
    }
    
    if (startCol == endCol && 
        ((isWhite && startRow == 6 && endRow == 4) || 
         (!isWhite && startRow == 1 && endRow == 3))) {
        bool canMove = board->getPiece(startRow + direction, startCol) == nullptr &&
               board->getPiece(endRow, endCol) == nullptr;
        if (canMove) {
            justMovedTwoSquares = true;
        }
        return canMove;
    }
    
    if (abs(startCol - endCol) == 1 && endRow == startRow + direction) {
        Piece* target = board->getPiece(endRow, endCol);
        return target != nullptr && target->getIsWhite() != isWhite;
    }
    
    return false;
}

bool Pawn::canMoveWithSeasonalEffects(Board* board, int startRow, int startCol, int endRow, int endCol, SeasonManager* seasonManager) {
    if (seasonManager->isPieceRestrictedThisTurn(this)) {
        return false;
    }
    return canMove(board, startRow, startCol, endRow, endCol);
}

bool Pawn::getJustMovedTwoSquares() const {
    return justMovedTwoSquares;
}

void Pawn::setJustMovedTwoSquares(bool moved) {
    justMovedTwoSquares = moved;
}

Rook::Rook(bool white) : Piece(white) {}

bool Rook::canMove(Board* board, int startRow, int startCol, int endRow, int endCol) {
    if (startRow != endRow && startCol != endCol) {
        return false;
    }
    
    if (startRow == endRow) {
        int step = (endCol > startCol) ? 1 : -1;
        for (int col = startCol + step; col != endCol; col += step) {
            if (board->getPiece(startRow, col) != nullptr) {
                return false;
            }
        }
    } else {
        int step = (endRow > startRow) ? 1 : -1;
        for (int row = startRow + step; row != endRow; row += step) {
            if (board->getPiece(row, startCol) != nullptr) {
                return false;
            }
        }
    }
    
    Piece* target = board->getPiece(endRow, endCol);
    return target == nullptr || target->getIsWhite() != isWhite;
}

bool Rook::canMoveWithSeasonalEffects(Board* board, int startRow, int startCol, int endRow, int endCol, SeasonManager* seasonManager) {
    int distance = abs(startRow - endRow) + abs(startCol - endCol);
    if (seasonManager->isMovementRangeLimited(this, distance)) {
        return false;
    }
    return canMove(board, startRow, startCol, endRow, endCol);
}

Knight::Knight(bool white) : Piece(white) {}

bool Knight::canMove(Board* board, int startRow, int startCol, int endRow, int endCol) {
    int rowDiff = abs(startRow - endRow);
    int colDiff = abs(startCol - endCol);
    
    if (!((rowDiff == 2 && colDiff == 1) || (rowDiff == 1 && colDiff == 2))) {
        return false;
    }
    
    Piece* target = board->getPiece(endRow, endCol);
    return target == nullptr || target->getIsWhite() != isWhite;
}

bool Knight::canMoveWithSeasonalEffects(Board* board, int startRow, int startCol, int endRow, int endCol, SeasonManager* seasonManager) {
    if (seasonManager->isPieceRestrictedThisTurn(this)) {
        return false;
    }
    return canMove(board, startRow, startCol, endRow, endCol);
}

Bishop::Bishop(bool white) : Piece(white) {}

bool Bishop::canMove(Board* board, int startRow, int startCol, int endRow, int endCol) {
    int rowDiff = abs(startRow - endRow);
    int colDiff = abs(startCol - endCol);
    
    if (rowDiff != colDiff) {
        return false;
    }
    
    int rowStep = (endRow > startRow) ? 1 : -1;
    int colStep = (endCol > startCol) ? 1 : -1;
    
    int row = startRow + rowStep;
    int col = startCol + colStep;
    
    while (row != endRow && col != endCol) {
        if (board->getPiece(row, col) != nullptr) {
            return false;
        }
        row += rowStep;
        col += colStep;
    }
    
    Piece* target = board->getPiece(endRow, endCol);
    return target == nullptr || target->getIsWhite() != isWhite;
}

bool Bishop::canMoveWithSeasonalEffects(Board* board, int startRow, int startCol, int endRow, int endCol, SeasonManager* seasonManager) {
    int distance = abs(startRow - endRow);
    if (seasonManager->isMovementRangeLimited(this, distance)) {
        return false;
    }
    return canMove(board, startRow, startCol, endRow, endCol);
}

Queen::Queen(bool white) : Piece(white) {}

bool Queen::canMove(Board* board, int startRow, int startCol, int endRow, int endCol) {
    int rowDiff = abs(startRow - endRow);
    int colDiff = abs(startCol - endCol);
    
    if (!( (startRow == endRow || startCol == endCol) || (rowDiff == colDiff) )) {
        return false;
    }
    
    if (startRow == endRow) {
        int step = (endCol > startCol) ? 1 : -1;
        for (int col = startCol + step; col != endCol; col += step) {
            if (board->getPiece(startRow, col) != nullptr) {
                return false;
            }
        }
    } else if (startCol == endCol) {
        int step = (endRow > startRow) ? 1 : -1;
        for (int row = startRow + step; row != endRow; row += step) {
            if (board->getPiece(row, startCol) != nullptr) {
                return false;
            }
        }
    } else {
        int rowStep = (endRow > startRow) ? 1 : -1;
        int colStep = (endCol > startCol) ? 1 : -1;
        
        int row = startRow + rowStep;
        int col = startCol + colStep;
        
        while (row != endRow && col != endCol) {
            if (board->getPiece(row, col) != nullptr) {
                return false;
            }
            row += rowStep;
            col += colStep;
        }
    }
    
    Piece* target = board->getPiece(endRow, endCol);
    return target == nullptr || target->getIsWhite() != isWhite;
}

bool Queen::canMoveWithSeasonalEffects(Board* board, int startRow, int startCol, int endRow, int endCol, SeasonManager* seasonManager) {
    (void)seasonManager;
    return canMove(board, startRow, startCol, endRow, endCol);
}

King::King(bool white) : Piece(white), isInCheck(false) {}

bool King::canMove(Board* board, int startRow, int startCol, int endRow, int endCol) {
    int rowDiff = abs(startRow - endRow);
    int colDiff = abs(startCol - endCol);
    
    if (rowDiff > 1 || colDiff > 1) {
        return false;
    }
    
    Piece* target = board->getPiece(endRow, endCol);
    return target == nullptr || target->getIsWhite() != isWhite;
}

bool King::canMoveWithSeasonalEffects(Board* board, int startRow, int startCol, int endRow, int endCol, SeasonManager* seasonManager) {
    (void)seasonManager;
    return canMove(board, startRow, startCol, endRow, endCol);
}

bool King::getIsInCheck() const {
    return isInCheck;
}

void King::setIsInCheck(bool check) {
    isInCheck = check;
}

SuperPawn::SuperPawn(bool white) : Piece(white), justMovedTwoSquares(false) {}

bool SuperPawn::canMove(Board* board, int startRow, int startCol, int endRow, int endCol) {
    int direction = isWhite ? -1 : 1;
    
    if (startCol == endCol && endRow == startRow + direction) {
        return board->getPiece(endRow, endCol) == nullptr;
    }
    
    if (startCol == endCol && 
        ((isWhite && startRow == 6 && endRow == 4) || 
         (!isWhite && startRow == 1 && endRow == 3))) {
        bool canMove = board->getPiece(startRow + direction, startCol) == nullptr &&
               board->getPiece(endRow, endCol) == nullptr;
        if (canMove) {
            justMovedTwoSquares = true;
        }
        return canMove;
    }
    
    if (abs(startCol - endCol) == 1 && endRow == startRow + direction) {
        Piece* target = board->getPiece(endRow, endCol);
        return target != nullptr && target->getIsWhite() != isWhite;
    }
    
    if (startRow == endRow && abs(startCol - endCol) == 1) {
        Piece* target = board->getPiece(endRow, endCol);
        return target != nullptr && target->getIsWhite() != isWhite;
    }
    
    return false;
}

bool SuperPawn::canMoveWithSeasonalEffects(Board* board, int startRow, int startCol, int endRow, int endCol, SeasonManager* seasonManager) {
    if (seasonManager->isPieceRestrictedThisTurn(this)) {
        return false;
    }
    return canMove(board, startRow, startCol, endRow, endCol);
}

bool SuperPawn::getJustMovedTwoSquares() const {
    return justMovedTwoSquares;
}

void SuperPawn::setJustMovedTwoSquares(bool moved) {
    justMovedTwoSquares = moved;
}

ArmoredQueen::ArmoredQueen(bool white) : Piece(white), shieldCounter(1) {}

bool ArmoredQueen::canMove(Board* board, int startRow, int startCol, int endRow, int endCol) {
    int rowDiff = abs(startRow - endRow);
    int colDiff = abs(startCol - endCol);
    
    if (!( (startRow == endRow || startCol == endCol) || (rowDiff == colDiff) )) {
        return false;
    }
    
    if (startRow == endRow) {
        int step = (endCol > startCol) ? 1 : -1;
        for (int col = startCol + step; col != endCol; col += step) {
            if (board->getPiece(startRow, col) != nullptr) {
                return false;
            }
        }
    } else if (startCol == endCol) {
        int step = (endRow > startRow) ? 1 : -1;
        for (int row = startRow + step; row != endRow; row += step) {
            if (board->getPiece(row, startCol) != nullptr) {
                return false;
            }
        }
    } else {
        int rowStep = (endRow > startRow) ? 1 : -1;
        int colStep = (endCol > startCol) ? 1 : -1;
        
        int row = startRow + rowStep;
        int col = startCol + colStep;
        
        while (row != endRow && col != endCol) {
            if (board->getPiece(row, col) != nullptr) {
                return false;
            }
            row += rowStep;
            col += colStep;
        }
    }
    
    Piece* target = board->getPiece(endRow, endCol);
    return target == nullptr || target->getIsWhite() != isWhite;
}

bool ArmoredQueen::canMoveWithSeasonalEffects(Board* board, int startRow, int startCol, int endRow, int endCol, SeasonManager* seasonManager) {
    (void)seasonManager;
    return canMove(board, startRow, startCol, endRow, endCol);
}

int ArmoredQueen::getShieldCounter() const {
    return shieldCounter;
}

void ArmoredQueen::decrementShield() {
    if (shieldCounter > 0) {
        shieldCounter--;
    }
}

bool ArmoredQueen::isArmored() const {
    return shieldCounter > 0;
}

Spy::Spy(bool white) : Piece(white), identityRevealed(false) {}

bool Spy::canMove(Board* board, int startRow, int startCol, int endRow, int endCol) {
    int rowDiff = abs(startRow - endRow);
    int colDiff = abs(startCol - endCol);
    
    if (rowDiff > 1 || colDiff > 1) {
        return false;
    }
    
    Piece* target = board->getPiece(endRow, endCol);
    return target == nullptr || target->getIsWhite() != getActualColor();
}

bool Spy::canMoveWithSeasonalEffects(Board* board, int startRow, int startCol, int endRow, int endCol, SeasonManager* seasonManager) {
    (void)seasonManager;
    return canMove(board, startRow, startCol, endRow, endCol);
}

bool Spy::getIdentityRevealed() const {
    return identityRevealed;
}

void Spy::setIdentityRevealed(bool revealed) {
    identityRevealed = revealed;
}

bool Spy::getActualColor() const {
    return !isWhite;
}

Joker::Joker(bool white) : Piece(white), mimicCount(0), lastMimicRow(-1), lastMimicCol(-1) {}

bool Joker::canMove(Board* board, int startRow, int startCol, int endRow, int endCol) {
    if (!canStillMimic()) {
        return false;
    }
    
    return mimicAsQueen(board, startRow, startCol, endRow, endCol) ||
           mimicAsRook(board, startRow, startCol, endRow, endCol) ||
           mimicAsBishop(board, startRow, startCol, endRow, endCol) ||
           mimicAsKnight(board, startRow, startCol, endRow, endCol) ||
           mimicAsKing(board, startRow, startCol, endRow, endCol) ||
           mimicAsPawn(board, startRow, startCol, endRow, endCol);
}

bool Joker::canMoveWithSeasonalEffects(Board* board, int startRow, int startCol, int endRow, int endCol, SeasonManager* seasonManager) {
    (void)seasonManager;
    return canMove(board, startRow, startCol, endRow, endCol);
}

int Joker::getMimicCount() const {
    return mimicCount;
}

void Joker::incrementMimicCount() {
    if (mimicCount < 2) {
        mimicCount++;
    }
}

bool Joker::canStillMimic() const {
    return mimicCount < 2;
}

bool Joker::mimicAsQueen(Board* board, int startRow, int startCol, int endRow, int endCol) const {
    int rowDiff = abs(startRow - endRow);
    int colDiff = abs(startCol - endCol);
    
    if (!( (startRow == endRow || startCol == endCol) || (rowDiff == colDiff) )) {
        return false;
    }
    
    if (startRow == endRow) {
        int step = (endCol > startCol) ? 1 : -1;
        for (int col = startCol + step; col != endCol; col += step) {
            if (board->getPiece(startRow, col) != nullptr) {
                return false;
            }
        }
    } else if (startCol == endCol) {
        int step = (endRow > startRow) ? 1 : -1;
        for (int row = startRow + step; row != endRow; row += step) {
            if (board->getPiece(row, startCol) != nullptr) {
                return false;
            }
        }
    } else {
        int rowStep = (endRow > startRow) ? 1 : -1;
        int colStep = (endCol > startCol) ? 1 : -1;
        
        int row = startRow + rowStep;
        int col = startCol + colStep;
        
        while (row != endRow && col != endCol) {
            if (board->getPiece(row, col) != nullptr) {
                return false;
            }
            row += rowStep;
            col += colStep;
        }
    }
    
    Piece* target = board->getPiece(endRow, endCol);
    return target == nullptr || target->getIsWhite() != isWhite;
}

bool Joker::mimicAsRook(Board* board, int startRow, int startCol, int endRow, int endCol) const {
    if (startRow != endRow && startCol != endCol) {
        return false;
    }
    
    if (startRow == endRow) {
        int step = (endCol > startCol) ? 1 : -1;
        for (int col = startCol + step; col != endCol; col += step) {
            if (board->getPiece(startRow, col) != nullptr) {
                return false;
            }
        }
    } else {
        int step = (endRow > startRow) ? 1 : -1;
        for (int row = startRow + step; row != endRow; row += step) {
            if (board->getPiece(row, startCol) != nullptr) {
                return false;
            }
        }
    }
    
    Piece* target = board->getPiece(endRow, endCol);
    return target == nullptr || target->getIsWhite() != isWhite;
}

bool Joker::mimicAsBishop(Board* board, int startRow, int startCol, int endRow, int endCol) const {
    int rowDiff = abs(startRow - endRow);
    int colDiff = abs(startCol - endCol);
    
    if (rowDiff != colDiff) {
        return false;
    }
    
    int rowStep = (endRow > startRow) ? 1 : -1;
    int colStep = (endCol > startCol) ? 1 : -1;
    
    int row = startRow + rowStep;
    int col = startCol + colStep;
    
    while (row != endRow && col != endCol) {
        if (board->getPiece(row, col) != nullptr) {
            return false;
        }
        row += rowStep;
        col += colStep;
    }
    
    Piece* target = board->getPiece(endRow, endCol);
    return target == nullptr || target->getIsWhite() != isWhite;
}

bool Joker::mimicAsKnight(Board* board, int startRow, int startCol, int endRow, int endCol) const {
    int rowDiff = abs(startRow - endRow);
    int colDiff = abs(startCol - endCol);
    
    if (!((rowDiff == 2 && colDiff == 1) || (rowDiff == 1 && colDiff == 2))) {
        return false;
    }
    
    Piece* target = board->getPiece(endRow, endCol);
    return target == nullptr || target->getIsWhite() != isWhite;
}

bool Joker::mimicAsKing(Board* board, int startRow, int startCol, int endRow, int endCol) const {
    int rowDiff = abs(startRow - endRow);
    int colDiff = abs(startCol - endCol);
    
    if (rowDiff > 1 || colDiff > 1) {
        return false;
    }
    
    Piece* target = board->getPiece(endRow, endCol);
    return target == nullptr || target->getIsWhite() != isWhite;
}

bool Joker::mimicAsPawn(Board* board, int startRow, int startCol, int endRow, int endCol) const {
    int direction = isWhite ? -1 : 1;
    
    if (startCol == endCol && endRow == startRow + direction) {
        return board->getPiece(endRow, endCol) == nullptr;
    }
    
    if (startCol == endCol && 
        ((isWhite && startRow == 6 && endRow == 4) || 
         (!isWhite && startRow == 1 && endRow == 3))) {
        return board->getPiece(startRow + direction, startCol) == nullptr &&
               board->getPiece(endRow, endCol) == nullptr;
    }
    
    if (abs(startCol - endCol) == 1 && endRow == startRow + direction) {
        Piece* target = board->getPiece(endRow, endCol);
        return target != nullptr && target->getIsWhite() != isWhite;
    }
    
    return false;
}