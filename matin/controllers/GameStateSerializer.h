#ifndef GAMESTATESERIALIZER_H
#define GAMESTATESERIALIZER_H

#include "../controllers/Game.h"
#include <string>
#include <vector>

class GameStateSerializer {
private:
    static const int MAX_SAVE_SLOTS = 5;
    
public:
    struct GameData {
        bool isWhiteTurn;
        int lastMoveRow;
        int lastMoveCol;
        int turnCount;
        GameMode gameMode;
        bool useSpecialPieces;
        std::vector<std::vector<int>> boardState;
        std::vector<std::vector<int>> pieceColors;
        std::vector<std::vector<int>> pieceAlive;
        std::vector<std::vector<int>> pieceMoved;
        std::vector<std::string> moveHistory;
        std::vector<int> timeBombPiecesRow;
        std::vector<int> timeBombPiecesCol;
        std::vector<int> timeBombTurns;
        int energyWhite;
        int energyBlack;
        int massacreMode;
        int whiteQueenCaptured;
        int blackQueenCaptured;
        std::vector<std::string> missionObjectives;
        int movesUsed;
        Season currentSeason;
    };
    
    static bool saveGame(const Game* game, const std::string& filename);
    static Game* loadGame(const std::string& filename);
    static bool saveGameToSlot(const Game* game, int slot);
    static Game* loadGameFromSlot(int slot);
    static std::vector<std::string> getSaveSlots();
    static bool deleteSaveSlot(int slot);
    
    static int getPieceTypeCode(Piece* piece);
    static Piece* createPieceFromCode(int typeCode, bool isWhite);
    
private:
    static std::string getSaveFilename(int slot);
    static bool validateGameData(const GameData& data);
    static void serializeBoardState(const Game* game, GameData& data);
    static void deserializeBoardState(Game* game, const GameData& data);
};

#endif