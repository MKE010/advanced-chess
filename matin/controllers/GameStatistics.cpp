#include "GameStatistics.h"
#include <fstream>
#include <iostream>
#include <limits>
#include <algorithm>

GameStatistics::GameStatistics() 
    : gamesPlayed(0), gamesWon(0), gamesLost(0), totalMoves(0), totalTimePlayed(0) {}

void GameStatistics::recordGame(bool won, int moves, int timeInSeconds) {
    gamesPlayed++;
    if (won) {
        gamesWon++;
    } else {
        gamesLost++;
    }
    
    totalMoves += moves;
    totalTimePlayed += timeInSeconds;
    moveCountsPerGame.push_back(moves);
}

void GameStatistics::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (file.is_open()) {
        file << gamesPlayed << std::endl;
        file << gamesWon << std::endl;
        file << gamesLost << std::endl;
        file << totalMoves << std::endl;
        file << totalTimePlayed << std::endl;
        
        file << moveCountsPerGame.size() << std::endl;
        for (int count : moveCountsPerGame) {
            file << count << " ";
        }
        file << std::endl;
        
        file.close();
    }
}

void GameStatistics::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (file.is_open()) {
        file >> gamesPlayed;
        file >> gamesWon;
        file >> gamesLost;
        file >> totalMoves;
        file >> totalTimePlayed;
        
        size_t count;
        file >> count;
        moveCountsPerGame.clear();
        moveCountsPerGame.reserve(count);
        
        for (size_t i = 0; i < count; i++) {
            int moves;
            file >> moves;
            moveCountsPerGame.push_back(moves);
        }
        
        file.close();
    }
}

int GameStatistics::getGamesPlayed() const {
    return gamesPlayed;
}

int GameStatistics::getGamesWon() const {
    return gamesWon;
}

int GameStatistics::getGamesLost() const {
    return gamesLost;
}

double GameStatistics::getWinRate() const {
    if (gamesPlayed == 0) return 0.0;
    return static_cast<double>(gamesWon) / gamesPlayed * 100.0;
}

int GameStatistics::getTotalMoves() const {
    return totalMoves;
}

int GameStatistics::getTotalTimePlayed() const {
    return totalTimePlayed;
}

double GameStatistics::getAverageMovesPerGame() const {
    if (gamesPlayed == 0) return 0.0;
    return static_cast<double>(totalMoves) / gamesPlayed;
}

int GameStatistics::getBestGameMoveCount() const {
    if (moveCountsPerGame.empty()) return 0;
    return *std::min_element(moveCountsPerGame.begin(), moveCountsPerGame.end());
}

int GameStatistics::getWorstGameMoveCount() const {
    if (moveCountsPerGame.empty()) return 0;
    return *std::max_element(moveCountsPerGame.begin(), moveCountsPerGame.end());
}

void GameStatistics::reset() {
    gamesPlayed = 0;
    gamesWon = 0;
    gamesLost = 0;
    totalMoves = 0;
    totalTimePlayed = 0;
    moveCountsPerGame.clear();
}