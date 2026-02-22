#include "Board.h"
#include "pieces.h"
#include "game_modes.h"
#include <iostream>

Board::Board() {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            grid[i][j] = nullptr;
        }
    }
}

Board::~Board() {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (grid[i][j] != nullptr) {
                delete grid[i][j];
            }
        }
    }
}

Piece* Board::getPiece(int row, int col) const {
    if (!isValidPosition(row, col)) {
        return nullptr;
    }
    return grid[row][col];
}

void Board::setPiece(int row, int col, Piece* piece) {
    if (isValidPosition(row, col)) {
        grid[row][col] = piece;
    }
}

bool Board::isValidPosition(int row, int col) const {
    return row >= 0 && row < 8 && col >= 0 && col < 8;
}

void Board::display() const {
    std::cout << "  a b c d e f g h" << std::endl;
    for (int i = 0; i < 8; i++) {
        std::cout << (8 - i) << " ";
        for (int j = 0; j < 8; j++) {
            if (grid[i][j] == nullptr) {
                std::cout << ". ";
            } else {
                std::cout << (grid[i][j]->getIsWhite() ? "W" : "B") << " ";
            }
        }
        std::cout << (8 - i) << std::endl;
    }
    std::cout << "  a b c d e f g h" << std::endl;
}

void Board::initialize() {
    for (int i = 0; i < 8; i++) {
        setPiece(1, i, new Pawn(false));
        setPiece(6, i, new Pawn(true));
    }
    
    setPiece(0, 0, new Rook(false));
    setPiece(0, 7, new Rook(false));
    setPiece(7, 0, new Rook(true));
    setPiece(7, 7, new Rook(true));
    
    setPiece(0, 1, new Knight(false));
    setPiece(0, 6, new Knight(false));
    setPiece(7, 1, new Knight(true));
    setPiece(7, 6, new Knight(true));
    
    setPiece(0, 2, new Bishop(false));
    setPiece(0, 5, new Bishop(false));
    setPiece(7, 2, new Bishop(true));
    setPiece(7, 5, new Bishop(true));
    
    setPiece(0, 3, new Queen(false));
    setPiece(7, 3, new Queen(true));
    
    setPiece(0, 4, new King(false));
    setPiece(7, 4, new King(true));
}

void Board::initializeWithSpecialPieces() {
    for (int i = 0; i < 8; i++) {
        setPiece(1, i, new Pawn(false));
        setPiece(6, i, new Pawn(true));
    }
    
    setPiece(0, 0, new Rook(false));
    setPiece(0, 7, new Rook(false));
    setPiece(7, 0, new Rook(true));
    setPiece(7, 7, new Rook(true));
    
    setPiece(0, 1, new Knight(false));
    setPiece(0, 6, new Knight(false));
    setPiece(7, 1, new Knight(true));
    setPiece(7, 6, new Knight(true));
    
    setPiece(0, 2, new Bishop(false));
    setPiece(0, 5, new Bishop(false));
    setPiece(7, 2, new Bishop(true));
    setPiece(7, 5, new Bishop(true));
    
    setPiece(0, 3, new ArmoredQueen(false));
    setPiece(7, 3, new SuperPawn(true));
    
    setPiece(1, 0, new Spy(true));
    setPiece(6, 7, new Spy(false));
    
    setPiece(1, 7, new Joker(false));
    setPiece(6, 0, new Joker(true));
    
    setPiece(0, 4, new King(false));
    setPiece(7, 4, new King(true));
}

bool Board::isSquareUnderAttack(int row, int col, bool byWhite) const {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            Piece* piece = grid[i][j];
            if (piece != nullptr && piece->getIsAlive() && piece->getIsWhite() == byWhite) {
                if (piece->canMove(const_cast<Board*>(this), i, j, row, col)) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool Board::wouldMoveCauseCheck(int startRow, int startCol, int endRow, int endCol, bool isWhiteMoving) const {
    Piece* tempGrid[8][8];
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            tempGrid[i][j] = grid[i][j];
        }
    }
    
    Piece* movingPiece = tempGrid[startRow][startCol];
    Piece* capturedPiece = tempGrid[endRow][endCol];
    tempGrid[endRow][endCol] = movingPiece;
    tempGrid[startRow][startCol] = nullptr;
    
    int kingRow = -1, kingCol = -1;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            Piece* piece = tempGrid[i][j];
            if (piece != nullptr && piece->getIsAlive()) {
                King* king = dynamic_cast<King*>(piece);
                if (king && king->getIsWhite() == isWhiteMoving) {
                    kingRow = i;
                    kingCol = j;
                    break;
                }
            }
        }
        if (kingRow != -1) break;
    }
    
    tempGrid[startRow][startCol] = movingPiece;
    tempGrid[endRow][endCol] = capturedPiece;
    
    if (kingRow != -1) {
        return isSquareUnderAttack(kingRow, kingCol, !isWhiteMoving);
    }
    
    return false;
}

Piece* Board::findKing(bool isWhite) const {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            Piece* piece = grid[i][j];
            if (piece != nullptr && piece->getIsAlive()) {
                King* king = dynamic_cast<King*>(piece);
                if (king && king->getIsWhite() == isWhite) {
                    return piece;
                }
            }
        }
    }
    return nullptr;
}