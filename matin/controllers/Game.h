#ifndef GAME_H
#define GAME_H

#include "../models/Board.h"
#include "../models/Player.h"
#include "../models/utils.h"
#include "../models/game_modes.h"
#include <vector>
#include <string>

class Game {
private:
    Board* board;
    Player* whitePlayer;
    Player* blackPlayer;
    bool isWhiteTurn;
    int lastMoveRow;
    int lastMoveCol;
    std::vector<Move> moveHistory;
    std::vector<std::vector<std::pair<int, bool>>> boardHistory;    
    std::vector<Piece*> capturedPieces;
    bool massacreMode;
    bool whiteQueenCaptured;
    bool blackQueenCaptured;
    int turnCount;
    std::vector<std::pair<int, int>> timeBombPieces;
    std::vector<int> timeBombTurns;
    SeasonManager seasonManager;
    ModeManager modeManager;

public:
    Game();
    Game(bool useSpecialPieces);
    Game(GameMode mode, bool useSpecialPieces);
    ~Game();
    
    void startGame();
    bool makeMove(int startRow, int startCol, int endRow, int endCol);
    bool isGameOver() const;
    void displayGame() const;
    bool isInCheck(bool isWhite) const;
    bool isCheckmate(bool isWhite) const;
    
    bool getIsWhiteTurn() const;
    Board* getBoard() const;
    ModeManager& getModeManager();
    const ModeManager& getModeManager() const;
    int getLastMoveRow() const;
    int getLastMoveCol() const;
    int getTurnCount() const;
    bool getMassacreMode() const;
    bool getWhiteQueenCaptured() const;
    bool getBlackQueenCaptured() const;
    const std::vector<Move>& getMoveHistory() const;
    const std::vector<std::pair<int, int>>& getTimeBombPieces() const;
    const std::vector<int>& getTimeBombTurns() const;
    
    void setIsWhiteTurn(bool isWhiteTurn);
    void setLastMoveRow(int row);
    void setLastMoveCol(int col);
    void setTurnCount(int count);
    void setMassacreMode(bool enabled);
    void setWhiteQueenCaptured(bool captured);
    void setBlackQueenCaptured(bool captured);
    
    std::vector<Move> getAllValidMoves() const;
    std::vector<Move> getValidMovesForPiece(int row, int col) const;
    void displayValidMoves(int row, int col) const;
    std::string getMoveErrorMessage(int startRow, int startCol, int endRow, int endCol) const;
    void undoLastMove();
    bool canUndo() const;
    void triggerTimeBomb();
    void explodePiece(int row, int col);
    
    Season getCurrentSeason() const;
    void displaySeason() const;
    
    void setGameMode(GameMode mode);
    GameMode getCurrentMode() const;
    void displayGameMode() const;
    void displayEnergy() const;
    void displayMissionStatus() const;
    
private:
    bool canCastleKingSide(bool isWhite) const;
    bool canCastleQueenSide(bool isWhite) const;
    bool canEnPassant(int startRow, int startCol, int endRow, int endCol) const;
    void promotePawn(int row, int col);
    void handleSpecialPieceCapture(Piece* capturedPiece);
    void handleJokerMove(Piece* jokerPiece, int startRow, int startCol, int endRow, int endCol);
    void saveBoardState();
    bool isMassacreModeTriggered() const;
    void activateMassacreMode();
    int calculateDistance(int startRow, int startCol, int endRow, int endCol) const;
    
    bool canMakeMoveInEnergyMode(Piece* piece) const;
    bool canMakeMoveInMissionMode() const;
};

#endif