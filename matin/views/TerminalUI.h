#ifndef TERMINALUI_H
#define TERMINALUI_H

#include "../controllers/Game.h"
#include "../controllers/GameStateSerializer.h"
#include <string>
#include <vector>

class TerminalUI {
private:
    Game* game;
    
    static const std::string RESET;
    static const std::string BLACK;
    static const std::string RED;
    static const std::string GREEN;
    static const std::string YELLOW;
    static const std::string BLUE;
    static const std::string MAGENTA;
    static const std::string CYAN;
    static const std::string WHITE;
    static const std::string BRIGHT_BLACK;
    static const std::string BRIGHT_RED;
    static const std::string BRIGHT_GREEN;
    static const std::string BRIGHT_YELLOW;
    static const std::string BRIGHT_BLUE;
    static const std::string BRIGHT_MAGENTA;
    static const std::string BRIGHT_CYAN;
    static const std::string BRIGHT_WHITE;
    
    static const std::string BG_BLACK;
    static const std::string BG_WHITE;
    static const std::string BG_BRIGHT_BLACK;
    static const std::string BG_BRIGHT_WHITE;

public:
    TerminalUI(Game* game);
    
    void displayBoard() const;
    void displayGameState() const;
    void displayStatusMessage(const std::string& message) const;
    void displayErrorMessage(const std::string& message) const;
    void displayHelp() const;
    void displaySaveSlots() const;
    
    bool parseMoveInput(const std::string& input, int& startRow, int& startCol, int& endRow, int& endCol) const;
    std::string getPieceSymbol(Piece* piece) const;
    std::string getColorizedPiece(Piece* piece) const;
    
    void clearScreen() const;
    void waitForInput() const;
};

#endif