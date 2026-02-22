#include "MenuSystem.h"
#include <iostream>
#include <algorithm>
#include <limits>
#include <chrono>

MenuSystem::MenuSystem() : gameRunning(false) {
    statistics.loadFromFile("statistics.dat");
}

void MenuSystem::run() {
    gameRunning = true;
    
    while (gameRunning) {
        showMainMenu();
        
        int choice;
        std::cin >> choice;
        
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            choice = -1;
        }
        
        handleMainMenuChoice(choice);
    }
}

void MenuSystem::showMainMenu() {
    clearScreen();
    std::cout << "==================================" << std::endl;
    std::cout << "      ADVANCED CHESS GAME         " << std::endl;
    std::cout << "==================================" << std::endl;
    std::cout << "1. New Game" << std::endl;
    std::cout << "2. Load Game" << std::endl;
    std::cout << "3. Statistics" << std::endl;
    std::cout << "4. Exit" << std::endl;
    std::cout << "==================================" << std::endl;
    std::cout << "Enter your choice (1-4): ";
}

void MenuSystem::handleMainMenuChoice(int choice) {
    switch (choice) {
        case 1:
            showNewGameMenu();
            break;
        case 2:
            showLoadGameMenu();
            break;
        case 3:
            showStatistics();
            break;
        case 4:
            gameRunning = false;
            std::cout << "Thanks for playing!" << std::endl;
            break;
        default:
            std::cout << "Invalid choice. Please try again." << std::endl;
            pause();
            break;
    }
}

void MenuSystem::showNewGameMenu() {
    clearScreen();
    std::cout << "==================================" << std::endl;
    std::cout << "         NEW GAME SETUP           " << std::endl;
    std::cout << "==================================" << std::endl;
    std::cout << "Select game mode:" << std::endl;
    std::cout << "1. Standard Mode (Classic chess)" << std::endl;
    std::cout << "2. Energy Mode (Moves cost energy)" << std::endl;
    std::cout << "3. Mission Mode (Complete objectives)" << std::endl;
    std::cout << "4. Back to Main Menu" << std::endl;
    std::cout << "==================================" << std::endl;
    std::cout << "Enter your choice (1-4): ";
    
    int choice;
    std::cin >> choice;
    
    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        choice = -1;
    }
    
    handleNewGameChoice(choice);
}

void MenuSystem::handleNewGameChoice(int choice) {
    GameMode selectedMode = GameMode::STANDARD;
    bool validChoice = true;
    
    switch (choice) {
        case 1:
            selectedMode = GameMode::STANDARD;
            break;
        case 2:
            selectedMode = GameMode::ENERGY;
            break;
        case 3:
            selectedMode = GameMode::MISSION;
            break;
        case 4:
            return;
        default:
            std::cout << "Invalid choice. Starting Standard Mode." << std::endl;
            selectedMode = GameMode::STANDARD;
            pause();
            break;
    }
    
    if (validChoice) {
        std::cout << "\nInclude special pieces? (y/n): ";
        char specialPiecesChoice;
        std::cin >> specialPiecesChoice;
        bool useSpecialPieces = (specialPiecesChoice == 'y' || specialPiecesChoice == 'Y');
        
        startNewGame(selectedMode, useSpecialPieces);
    }
}

void MenuSystem::showLoadGameMenu() {
    clearScreen();
    std::cout << "==================================" << std::endl;
    std::cout << "         LOAD GAME MENU           " << std::endl;
    std::cout << "==================================" << std::endl;
    
    std::vector<std::string> slots = GameStateSerializer::getSaveSlots();
    for (size_t i = 0; i < slots.size(); i++) {
        std::cout << (i + 1) << ". " << slots[i] << std::endl;
    }
    std::cout << (slots.size() + 1) << ". Back to Main Menu" << std::endl;
    std::cout << "==================================" << std::endl;
    std::cout << "Enter slot number to load (1-" << (slots.size() + 1) << "): ";
    
    int choice;
    std::cin >> choice;
    
    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        choice = -1;
    }
    
    if (choice >= 1 && choice <= static_cast<int>(slots.size())) {
        startLoadedGame(choice);
    } else if (choice == static_cast<int>(slots.size()) + 1) {
        return;
    } else {
        std::cout << "Invalid choice." << std::endl;
        pause();
    }
}

void MenuSystem::handleLoadGameChoice(int choice) {
    (void)choice;
}

void MenuSystem::showStatistics() {
    clearScreen();
    std::cout << "==================================" << std::endl;
    std::cout << "         GAME STATISTICS          " << std::endl;
    std::cout << "==================================" << std::endl;
    std::cout << "Games Played: " << statistics.getGamesPlayed() << std::endl;
    std::cout << "Games Won: " << statistics.getGamesWon() << std::endl;
    std::cout << "Games Lost: " << statistics.getGamesLost() << std::endl;
    std::cout << "Win Rate: " << statistics.getWinRate() << "%" << std::endl;
    std::cout << "Total Moves: " << statistics.getTotalMoves() << std::endl;
    std::cout << "Total Time Played: " << statistics.getTotalTimePlayed() << " seconds" << std::endl;
    std::cout << "Average Moves Per Game: " << statistics.getAverageMovesPerGame() << std::endl;
    std::cout << "Best Game (Fewest Moves): " << statistics.getBestGameMoveCount() << std::endl;
    std::cout << "Worst Game (Most Moves): " << statistics.getWorstGameMoveCount() << std::endl;
    std::cout << "==================================" << std::endl;
    pause();
}

void MenuSystem::startNewGame(GameMode mode, bool useSpecialPieces) {
    currentGame.reset(new Game(mode, useSpecialPieces));
    currentUI.reset(new TerminalUI(currentGame.get()));
    
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    clearScreen();
    std::cout << "Starting new game..." << std::endl;
    currentUI->displayBoard();
    currentUI->displayGameState();
    currentUI->displayHelp();
    
    runGameLoop();
}

void MenuSystem::startLoadedGame(int slot) {
    Game* loadedGame = GameStateSerializer::loadGameFromSlot(slot);
    if (loadedGame != nullptr) {
        currentGame.reset(loadedGame);
        currentUI.reset(new TerminalUI(currentGame.get()));
        
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        clearScreen();
        std::cout << "Game loaded successfully!" << std::endl;
        currentUI->displayBoard();
        currentUI->displayGameState();
        currentUI->displayHelp();
        
        runGameLoop();
    } else {
        std::cout << "Failed to load game from slot " << slot << std::endl;
        pause();
    }
}

void MenuSystem::runGameLoop() {
    auto startTime = std::chrono::steady_clock::now();
    int moveCount = 0;
    
    std::string input;
    while (currentGame && !currentGame->isGameOver()) {
        std::cout << "> ";
        std::getline(std::cin, input);
        
        if (input.empty()) {
            continue;
        }
        
        std::transform(input.begin(), input.end(), input.begin(), ::tolower);
        
        input.erase(0, input.find_first_not_of(" \t"));
        input.erase(input.find_last_not_of(" \t") + 1);
        
        if (input == "quit" || input == "q") {
            currentGame.reset();
            currentUI.reset();
            return;
        } else if (input == "help" || input == "h") {
            currentUI->displayHelp();
            continue;
        } else if (input == "board" || input == "b") {
            clearScreen();
            currentUI->displayBoard();
            currentUI->displayGameState();
            continue;
        } else if (input == "status" || input == "s") {
            currentUI->displayGameState();
            continue;
        } else if (input == "saves") {
            currentUI->displaySaveSlots();
            continue;
        } else if (input.substr(0, 4) == "save") {
            size_t spacePos = input.find_first_of(" \t", 4);
            if (spacePos != std::string::npos && spacePos < input.length()) {
                std::string slotStr = input.substr(spacePos + 1);
                slotStr.erase(0, slotStr.find_first_not_of(" \t"));
                if (!slotStr.empty() && slotStr.length() == 1 && slotStr[0] >= '1' && slotStr[0] <= '5') {
                    int slot = slotStr[0] - '0';
                    if (GameStateSerializer::saveGameToSlot(currentGame.get(), slot)) {
                        currentUI->displayStatusMessage("Game saved to slot " + std::to_string(slot));
                    } else {
                        currentUI->displayErrorMessage("Failed to save game to slot " + std::to_string(slot));
                    }
                } else {
                    currentUI->displayErrorMessage("Invalid slot number. Use 1-5.");
                }
            } else {
                currentUI->displayErrorMessage("Invalid save command. Use 'save N' where N is 1-5.");
            }
            continue;
        } else if (input.substr(0, 4) == "load") {
            size_t spacePos = input.find_first_of(" \t", 4);
            if (spacePos != std::string::npos && spacePos < input.length()) {
                std::string slotStr = input.substr(spacePos + 1);
                slotStr.erase(0, slotStr.find_first_not_of(" \t"));
                if (!slotStr.empty() && slotStr.length() == 1 && slotStr[0] >= '1' && slotStr[0] <= '5') {
                    int slot = slotStr[0] - '0';
                    Game* loadedGame = GameStateSerializer::loadGameFromSlot(slot);
                    if (loadedGame != nullptr) {
                        currentGame.reset(loadedGame);
                        currentUI.reset(new TerminalUI(currentGame.get()));
                        clearScreen();
                        currentUI->displayBoard();
                        currentUI->displayGameState();
                        currentUI->displayStatusMessage("Game loaded from slot " + std::to_string(slot));
                    } else {
                        currentUI->displayErrorMessage("Failed to load game from slot " + std::to_string(slot));
                    }
                } else {
                    currentUI->displayErrorMessage("Invalid slot number. Use 1-5.");
                }
            } else {
                currentUI->displayErrorMessage("Invalid load command. Use 'load N' where N is 1-5.");
            }
            continue;
        } else if (input == "undo" || input == "u") {
            if (currentGame->canUndo()) {
                currentGame->undoLastMove();
                clearScreen();
                currentUI->displayBoard();
                currentUI->displayGameState();
                currentUI->displayStatusMessage("Move undone.");
            } else {
                currentUI->displayErrorMessage("Cannot undo. No moves to undo.");
            }
            continue;
        }
        
        if (input.length() == 4) {
            int startRow, startCol, endRow, endCol;
            if (currentUI->parseMoveInput(input, startRow, startCol, endRow, endCol)) {
                if (currentGame->makeMove(startRow, startCol, endRow, endCol)) {
                    moveCount++;
                    clearScreen();
                    currentUI->displayBoard();
                    currentUI->displayGameState();
                } else {
                    std::string errorMessage = currentGame->getMoveErrorMessage(startRow, startCol, endRow, endCol);
                    currentUI->displayErrorMessage("Invalid move: " + errorMessage);
                }
            } else {
                currentUI->displayErrorMessage("Invalid move format. Use algebraic notation (e.g., 'e2e4')");
            }
        } else {
            currentUI->displayErrorMessage("Unknown command. Type 'help' for available commands.");
        }
    }
    
    bool gameWon = false;
    if (currentGame) {
        if (currentGame->getCurrentMode() == GameMode::MISSION) {
            if (currentGame->getModeManager().areAllObjectivesCompleted()) {
                currentUI->displayStatusMessage("Mission completed! Congratulations!");
                gameWon = true;
            } else {
                currentUI->displayErrorMessage("Mission failed! Out of moves.");
            }
        } else {
            if (currentGame->isCheckmate(true)) {
                currentUI->displayStatusMessage("Checkmate! Black wins!");
                gameWon = (currentGame->getIsWhiteTurn() == false);
            } else if (currentGame->isCheckmate(false)) {
                currentUI->displayStatusMessage("Checkmate! White wins!");
                gameWon = (currentGame->getIsWhiteTurn() == true);
            }
        }
    }
    
    auto endTime = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::seconds>(endTime - startTime);
    statistics.recordGame(gameWon, moveCount, static_cast<int>(duration.count()));
    statistics.saveToFile("statistics.dat");
    
    std::cout << "\nGame ended. Press Enter to return to main menu...";
    std::cin.ignore();
    std::cin.get();
    
    currentGame.reset();
    currentUI.reset();
}

void MenuSystem::showGameMenu() {
}

void MenuSystem::handleGameMenuChoice(const std::string& input) {
    (void)input;
    if (currentUI) {
        currentUI->displayErrorMessage("Unknown command. Type 'help' for available commands.");
    }
}

void MenuSystem::saveGame(int slot) {
    if (currentGame && GameStateSerializer::saveGameToSlot(currentGame.get(), slot)) {
        if (currentUI) {
            currentUI->displayStatusMessage("Game saved to slot " + std::to_string(slot));
        }
    } else {
        if (currentUI) {
            currentUI->displayErrorMessage("Failed to save game to slot " + std::to_string(slot));
        }
    }
}

void MenuSystem::loadGame(int slot) {
    Game* loadedGame = GameStateSerializer::loadGameFromSlot(slot);
    if (loadedGame != nullptr) {
        currentGame.reset(loadedGame);
        currentUI.reset(new TerminalUI(currentGame.get()));
        clearScreen();
        currentUI->displayBoard();
        currentUI->displayGameState();
        currentUI->displayStatusMessage("Game loaded from slot " + std::to_string(slot));
    } else {
        if (currentUI) {
            currentUI->displayErrorMessage("Failed to load game from slot " + std::to_string(slot));
        }
    }
}

void MenuSystem::clearScreen() const {
    std::cout << "\033[2J\033[H";
}

void MenuSystem::pause() const {
    std::cout << "Press Enter to continue...";
    std::cin.ignore();
    std::cin.get();
}