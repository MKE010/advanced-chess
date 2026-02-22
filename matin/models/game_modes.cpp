#include "game_modes.h"
#include "pieces.h"
#include "../controllers/Game.h"

ModeManager::ModeManager() : currentMode(GameMode::STANDARD), energyWhite(100), energyBlack(100), maxMoves(50), movesUsed(0) {}

void ModeManager::setMode(GameMode mode) {
    currentMode = mode;
    if (mode == GameMode::ENERGY) {
        initializeEnergy();
    }
}

GameMode ModeManager::getCurrentMode() const {
    return currentMode;
}

void ModeManager::initializeEnergy() {
    energyWhite = 100;
    energyBlack = 100;
}

int ModeManager::getEnergy(bool isWhite) const {
    return isWhite ? energyWhite : energyBlack;
}

void ModeManager::setEnergy(bool isWhite, int energy) {
    if (isWhite) {
        energyWhite = energy;
    } else {
        energyBlack = energy;
    }
}

void ModeManager::consumeEnergy(bool isWhite, int amount) {
    if (isWhite) {
        energyWhite -= amount;
        if (energyWhite < 0) energyWhite = 0;
    } else {
        energyBlack -= amount;
        if (energyBlack < 0) energyBlack = 0;
    }
}

void ModeManager::restoreEnergy(bool isWhite, int amount) {
    if (isWhite) {
        energyWhite += amount;
        if (energyWhite > 100) energyWhite = 100;
    } else {
        energyBlack += amount;
        if (energyBlack > 100) energyBlack = 100;
    }
}

int ModeManager::getMoveEnergyCost(Piece* piece) const {
    if (dynamic_cast<Pawn*>(piece) || dynamic_cast<SuperPawn*>(piece)) {
        return 5;
    } else if (dynamic_cast<Knight*>(piece) || dynamic_cast<Bishop*>(piece)) {
        return 10;
    } else if (dynamic_cast<Rook*>(piece)) {
        return 15;
    } else if (dynamic_cast<Queen*>(piece) || dynamic_cast<ArmoredQueen*>(piece)) {
        return 20;
    } else if (dynamic_cast<King*>(piece) || dynamic_cast<Spy*>(piece)) {
        return 25;
    } else if (dynamic_cast<Joker*>(piece)) {
        return 30;
    }
    return 10;
}

void ModeManager::setMissionObjectives(const std::vector<MissionObjective>& missionObjectives) {
    objectives = missionObjectives;
}

void ModeManager::setMaxMoves(int max) {
    maxMoves = max;
}

int ModeManager::getMovesRemaining() const {
    return maxMoves - movesUsed;
}

void ModeManager::incrementMoves() {
    movesUsed++;
}

const std::vector<MissionObjective>& ModeManager::getObjectives() const {
    return objectives;
}

void ModeManager::updateObjectives(Game* game, int startRow, int startCol, int endRow, int endCol, bool isCapture) {
    (void)startRow;
    (void)startCol;
    for (auto& objective : objectives) {
        if (objective.isCompleted) continue;
        
        switch (objective.type) {
            case MissionType::CAPTURE_PIECE:
                if (isCapture && endRow == objective.targetRow && endCol == objective.targetCol) {
                    objective.isCompleted = true;
                }
                break;
            case MissionType::REACH_POSITION:
                if (endRow == objective.targetRow && endCol == objective.targetCol) {
                    objective.isCompleted = true;
                }
                break;
            case MissionType::ESCAPE_CHECK:
                if (!game->isInCheck(game->getIsWhiteTurn())) {
                    objective.isCompleted = true;
                }
                break;
        }
    }
}

bool ModeManager::areAllObjectivesCompleted() const {
    for (const auto& objective : objectives) {
        if (!objective.isCompleted) {
            return false;
        }
    }
    return true;
}

bool ModeManager::isMissionFailed() const {
    return movesUsed >= maxMoves;
}

SeasonManager::SeasonManager() : currentSeason(Season::NONE), turnCount(0), seasonDuration(10) {}

void SeasonManager::updateSeason() {
    int seasonIndex = (turnCount / seasonDuration) % 4;
    switch (seasonIndex) {
        case 0:
            currentSeason = Season::SPRING;
            break;
        case 1:
            currentSeason = Season::SUMMER;
            break;
        case 2:
            currentSeason = Season::AUTUMN;
            break;
        case 3:
            currentSeason = Season::WINTER;
            break;
        default:
            currentSeason = Season::NONE;
            break;
    }
}

Season SeasonManager::getCurrentSeason() const {
    return currentSeason;
}

void SeasonManager::nextTurn() {
    turnCount++;
    updateSeason();
}

bool SeasonManager::isPieceRestrictedThisTurn(Piece* piece) const {
    switch (currentSeason) {
        case Season::SPRING:
            if (dynamic_cast<Pawn*>(piece) || dynamic_cast<SuperPawn*>(piece)) {
                return turnCount > 0 && turnCount % 2 == 1;
            }
            break;
        case Season::AUTUMN:
            if (dynamic_cast<Knight*>(piece)) {
                return turnCount > 0 && turnCount % 2 == 1;
            }
            break;
        default:
            break;
    }
    return false;
}

bool SeasonManager::isMovementRangeLimited(Piece* piece, int distance) const {
    switch (currentSeason) {
        case Season::SUMMER:
            if (dynamic_cast<Bishop*>(piece)) {
                return distance > 3;
            }
            break;
        case Season::WINTER:
            if (dynamic_cast<Rook*>(piece)) {
                return distance > 4;
            }
            break;
        default:
            break;
    }
    return false;
}