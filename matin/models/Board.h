#ifndef BOARD_H
#define BOARD_H

#include "pieces.h"
#include <iostream>

class Board {
private:
    Piece* grid[8][8];

public:
    Board();
    ~Board();
    
    Piece* getPiece(int row, int col) const;
    void setPiece(int row, int col, Piece* piece);
    bool isValidPosition(int row, int col) const;
    void display() const;
    void initialize();
    void initializeWithSpecialPieces();
    
    bool isSquareUnderAttack(int row, int col, bool byWhite) const;
    bool wouldMoveCauseCheck(int startRow, int startCol, int endRow, int endCol, bool isWhiteMoving) const;
    Piece* findKing(bool isWhite) const;
};

#endif