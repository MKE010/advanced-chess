#ifndef GAME_MODES_H
#define GAME_MODES_H

#include <string>
#include <vector>

class Piece;
class Game;

enum class GameMode {
    STANDARD,
    ENERGY,
    MISSION
};

enum class MissionType {
    CAPTURE_PIECE,
    REACH_POSITION,
    ESCAPE_CHECK
};

enum class Season {
    NONE,
    SPRING,
    SUMMER,
    AUTUMN,
    WINTER
};

struct MissionObjective {
    MissionType type;
    int targetRow;
    int targetCol;
    bool isCompleted;
    std::string description;
};

class ModeManager {
private:
    GameMode currentMode;
    int energyWhite;
    int energyBlack;
    int maxMoves;
    int movesUsed;
    std::vector<MissionObjective> objectives;

public:
    ModeManager();
    
    void setMode(GameMode mode);
    GameMode getCurrentMode() const;
    
    void initializeEnergy();
    int getEnergy(bool isWhite) const;
    void setEnergy(bool isWhite, int energy);
    void consumeEnergy(bool isWhite, int amount);
    void restoreEnergy(bool isWhite, int amount);
    int getMoveEnergyCost(Piece* piece) const;
    
    void setMissionObjectives(const std::vector<MissionObjective>& missionObjectives);
    void setMaxMoves(int max);
    int getMovesRemaining() const;
    void incrementMoves();
    const std::vector<MissionObjective>& getObjectives() const;
    void updateObjectives(Game* game, int startRow, int startCol, int endRow, int endCol, bool isCapture);
    bool areAllObjectivesCompleted() const;
    bool isMissionFailed() const;
};

class SeasonManager {
private:
    Season currentSeason;
    int turnCount;
    int seasonDuration;

public:
    SeasonManager();
    
    void updateSeason();
    Season getCurrentSeason() const;
    void nextTurn();
    bool isPieceRestrictedThisTurn(Piece* piece) const;
    bool isMovementRangeLimited(Piece* piece, int distance) const;
};

#endif