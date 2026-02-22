#ifndef MENUSYSTEM_H
#define MENUSYSTEM_H

#include "../controllers/Game.h"
#include "../views/TerminalUI.h"
#include "../controllers/GameStateSerializer.h"
#include "../controllers/GameStatistics.h"
#include <string>
#include <vector>
#include <memory>

class MenuSystem {
private:
    std::unique_ptr<Game> currentGame;
    std::unique_ptr<TerminalUI> currentUI;
    bool gameRunning;
    GameStatistics statistics;
    
public:
    MenuSystem();
    
    void run();
    
private:
    void showMainMenu();
    void handleMainMenuChoice(int choice);
    
    void showNewGameMenu();
    void handleNewGameChoice(int choice);
    
    void showLoadGameMenu();
    void handleLoadGameChoice(int choice);
    
    void showStatistics();
    
    void startNewGame(GameMode mode, bool useSpecialPieces);
    void startLoadedGame(int slot);
    
    void runGameLoop();
    void showGameMenu();
    void handleGameMenuChoice(const std::string& input);
    
    void saveGame(int slot);
    void loadGame(int slot);
    
    void clearScreen() const;
    void pause() const;
};

#endif