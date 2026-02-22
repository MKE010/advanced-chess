#ifndef PIECES_H
#define PIECES_H

#include "game_modes.h"
#include <cmath>

class Board;
class SeasonManager;

class Piece {
protected:
    bool isWhite;
    bool isAlive;
    bool hasMoved;

public:
    Piece(bool white);
    virtual ~Piece();
    
    bool getIsWhite() const;
    bool getIsAlive() const;
    void setIsAlive(bool alive);
    bool getHasMoved() const;
    void setHasMoved(bool moved);
    
    virtual bool canMove(Board* board, int startRow, int startCol, int endRow, int endCol) = 0;
    virtual bool canMoveWithSeasonalEffects(Board* board, int startRow, int startCol, int endRow, int endCol, SeasonManager* seasonManager) = 0;
};

class Pawn : public Piece {
private:
    bool justMovedTwoSquares;

public:
    Pawn(bool white);
    bool canMove(Board* board, int startRow, int startCol, int endRow, int endCol) override;
    bool canMoveWithSeasonalEffects(Board* board, int startRow, int startCol, int endRow, int endCol, SeasonManager* seasonManager) override;
    bool getJustMovedTwoSquares() const;
    void setJustMovedTwoSquares(bool moved);
};

class Rook : public Piece {
public:
    Rook(bool white);
    bool canMove(Board* board, int startRow, int startCol, int endRow, int endCol) override;
    bool canMoveWithSeasonalEffects(Board* board, int startRow, int startCol, int endRow, int endCol, SeasonManager* seasonManager) override;
};

class Knight : public Piece {
public:
    Knight(bool white);
    bool canMove(Board* board, int startRow, int startCol, int endRow, int endCol) override;
    bool canMoveWithSeasonalEffects(Board* board, int startRow, int startCol, int endRow, int endCol, SeasonManager* seasonManager) override;
};

class Bishop : public Piece {
public:
    Bishop(bool white);
    bool canMove(Board* board, int startRow, int startCol, int endRow, int endCol) override;
    bool canMoveWithSeasonalEffects(Board* board, int startRow, int startCol, int endRow, int endCol, SeasonManager* seasonManager) override;
};

class Queen : public Piece {
public:
    Queen(bool white);
    bool canMove(Board* board, int startRow, int startCol, int endRow, int endCol) override;
    bool canMoveWithSeasonalEffects(Board* board, int startRow, int startCol, int endRow, int endCol, SeasonManager* seasonManager) override;
};

class King : public Piece {
private:
    bool isInCheck;

public:
    King(bool white);
    bool canMove(Board* board, int startRow, int startCol, int endRow, int endCol) override;
    bool canMoveWithSeasonalEffects(Board* board, int startRow, int startCol, int endRow, int endCol, SeasonManager* seasonManager) override;
    bool getIsInCheck() const;
    void setIsInCheck(bool check);
};

class SuperPawn : public Piece {
private:
    bool justMovedTwoSquares;

public:
    SuperPawn(bool white);
    bool canMove(Board* board, int startRow, int startCol, int endRow, int endCol) override;
    bool canMoveWithSeasonalEffects(Board* board, int startRow, int startCol, int endRow, int endCol, SeasonManager* seasonManager) override;
    bool getJustMovedTwoSquares() const;
    void setJustMovedTwoSquares(bool moved);
};

class ArmoredQueen : public Piece {
private:
    int shieldCounter;

public:
    ArmoredQueen(bool white);
    bool canMove(Board* board, int startRow, int startCol, int endRow, int endCol) override;
    bool canMoveWithSeasonalEffects(Board* board, int startRow, int startCol, int endRow, int endCol, SeasonManager* seasonManager) override;
    int getShieldCounter() const;
    void decrementShield();
    bool isArmored() const;
};

class Spy : public Piece {
private:
    bool identityRevealed;

public:
    Spy(bool white);
    bool canMove(Board* board, int startRow, int startCol, int endRow, int endCol) override;
    bool canMoveWithSeasonalEffects(Board* board, int startRow, int startCol, int endRow, int endCol, SeasonManager* seasonManager) override;
    bool getIdentityRevealed() const;
    void setIdentityRevealed(bool revealed);
    bool getActualColor() const;
};

class Joker : public Piece {
private:
    int mimicCount;
    int lastMimicRow;
    int lastMimicCol;

public:
    Joker(bool white);
    bool canMove(Board* board, int startRow, int startCol, int endRow, int endCol) override;
    bool canMoveWithSeasonalEffects(Board* board, int startRow, int startCol, int endRow, int endCol, SeasonManager* seasonManager) override;
    int getMimicCount() const;
    void incrementMimicCount();
    bool canStillMimic() const;
    bool mimicAsQueen(Board* board, int startRow, int startCol, int endRow, int endCol) const;
    bool mimicAsRook(Board* board, int startRow, int startCol, int endRow, int endCol) const;
    bool mimicAsBishop(Board* board, int startRow, int startCol, int endRow, int endCol) const;
    bool mimicAsKnight(Board* board, int startRow, int startCol, int endRow, int endCol) const;
    bool mimicAsKing(Board* board, int startRow, int startCol, int endRow, int endCol) const;
    bool mimicAsPawn(Board* board, int startRow, int startCol, int endRow, int endCol) const;
};

#endif