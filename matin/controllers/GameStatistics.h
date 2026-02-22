#ifndef GAMESTATISTICS_H
#define GAMESTATISTICS_H

#include <string>
#include <vector>

class GameStatistics {
private:
    int gamesPlayed;
    int gamesWon;
    int gamesLost;
    int totalMoves;
    int totalTimePlayed; 
    std::vector<int> moveCountsPerGame;
    
public:
    GameStatistics();
    
    void recordGame(bool won, int moves, int timeInSeconds);
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
    
    int getGamesPlayed() const;
    int getGamesWon() const;
    int getGamesLost() const;
    double getWinRate() const;
    int getTotalMoves() const;
    int getTotalTimePlayed() const;
    double getAverageMovesPerGame() const;
    int getBestGameMoveCount() const;
    int getWorstGameMoveCount() const;
    
    void reset();
};

#endif