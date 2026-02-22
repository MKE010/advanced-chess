#include "TerminalUI.h"
#include "../models/pieces.h"
#include "../controllers/GameStateSerializer.h"
#include <iostream>
#include <cctype>
#include <algorithm>

const std::string TerminalUI::RESET = "\033[0m";
const std::string TerminalUI::BLACK = "\033[30m";
const std::string TerminalUI::RED = "\033[31m";
const std::string TerminalUI::GREEN = "\033[32m";
const std::string TerminalUI::YELLOW = "\033[33m";
const std::string TerminalUI::BLUE = "\033[34m";
const std::string TerminalUI::MAGENTA = "\033[35m";
const std::string TerminalUI::CYAN = "\033[36m";
const std::string TerminalUI::WHITE = "\033[37m";
const std::string TerminalUI::BRIGHT_BLACK = "\033[90m";
const std::string TerminalUI::BRIGHT_RED = "\033[91m";
const std::string TerminalUI::BRIGHT_GREEN = "\033[92m";
const std::string TerminalUI::BRIGHT_YELLOW = "\033[93m";
const std::string TerminalUI::BRIGHT_BLUE = "\033[94m";
const std::string TerminalUI::BRIGHT_MAGENTA = "\033[95m";
const std::string TerminalUI::BRIGHT_CYAN = "\033[96m";
const std::string TerminalUI::BRIGHT_WHITE = "\033[97m";

const std::string TerminalUI::BG_BLACK = "\033[40m";
const std::string TerminalUI::BG_WHITE = "\033[47m";
const std::string TerminalUI::BG_BRIGHT_BLACK = "\033[100m";
const std::string TerminalUI::BG_BRIGHT_WHITE = "\033[107m";

TerminalUI::TerminalUI(Game* game) : game(game) {}

void TerminalUI::displayBoard() const {
    std::cout << "  a b c d e f g h" << std::endl;
    
    for (int i = 0; i < 8; i++) {
        std::cout << (8 - i) << " ";
        for (int j = 0; j < 8; j++) {
            Piece* piece = game->getBoard()->getPiece(i, j);
            if (piece == nullptr) {
                if ((i + j) % 2 == 0) {
                    std::cout << BG_BRIGHT_WHITE << BRIGHT_BLACK << ". " << RESET;
                } else {
                    std::cout << BG_BRIGHT_BLACK << BRIGHT_WHITE << ". " << RESET;
                }
            } else {
                std::cout << getColorizedPiece(piece) << " ";
            }
        }
        std::cout << (8 - i) << std::endl;
    }
    
    std::cout << "  a b c d e f g h" << std::endl;
}

void TerminalUI::displayGameState() const {
    std::cout << std::endl;
    
    if (game->getIsWhiteTurn()) {
        std::cout << "Current player: " << BRIGHT_WHITE << "White" << RESET << std::endl;
    } else {
        std::cout << "Current player: " << BRIGHT_BLACK << "Black" << RESET << std::endl;
    }
    
    GameMode mode = game->getCurrentMode();
    std::string modeName;
    switch (mode) {
        case GameMode::STANDARD:
            modeName = "Standard";
            break;
        case GameMode::ENERGY:
            modeName = "Energy";
            break;
        case GameMode::MISSION:
            modeName = "Mission";
            break;
    }
    std::cout << "Game Mode: " << modeName << std::endl;
    
    if (mode == GameMode::ENERGY) {
        std::cout << "Energy - " << BRIGHT_WHITE << "White: " << game->getModeManager().getEnergy(true) << RESET 
                  << ", " << BRIGHT_BLACK << "Black: " << game->getModeManager().getEnergy(false) << RESET << std::endl;
    }
    
    if (mode == GameMode::MISSION) {
        std::cout << "Moves remaining: " << game->getModeManager().getMovesRemaining() << std::endl;
        const std::vector<MissionObjective>& objectives = game->getModeManager().getObjectives();
        for (size_t i = 0; i < objectives.size(); i++) {
            std::cout << "Objective " << (i + 1) << ": " << objectives[i].description 
                      << " [" << (objectives[i].isCompleted ? GREEN + std::string("COMPLETED") : RED + std::string("PENDING")) << RESET << "]" << std::endl;
        }
    }
    
    Season season = game->getCurrentSeason();
    if (season != Season::NONE) {
        std::string seasonName;
        switch (season) {
            case Season::SPRING:
                seasonName = "Spring";
                break;
            case Season::SUMMER:
                seasonName = "Summer";
                break;
            case Season::AUTUMN:
                seasonName = "Autumn";
                break;
            case Season::WINTER:
                seasonName = "Winter";
                break;
            default:
                seasonName = "";
                break;
        }
        std::cout << "Season: " << seasonName << std::endl;
    }
    
    if (game->isInCheck(game->getIsWhiteTurn())) {
        if (game->getIsWhiteTurn()) {
            std::cout << BRIGHT_RED << "White is in CHECK!" << RESET << std::endl;
        } else {
            std::cout << BRIGHT_RED << "Black is in CHECK!" << RESET << std::endl;
        }
    }
    
    std::cout << std::endl;
}

void TerminalUI::displayStatusMessage(const std::string& message) const {
    std::cout << GREEN << message << RESET << std::endl;
}

void TerminalUI::displayErrorMessage(const std::string& message) const {
    std::cout << RED << message << RESET << std::endl;
}

void TerminalUI::displayHelp() const {
    std::cout << std::endl << "Commands:" << std::endl;
    std::cout << "  e2e4     - Move piece from e2 to e4" << std::endl;
    std::cout << "  help     - Show this help" << std::endl;
    std::cout << "  quit     - Quit the game" << std::endl;
    std::cout << "  board    - Redisplay the board" << std::endl;
    std::cout << "  status   - Show game status" << std::endl;
    std::cout << "  save N   - Save game to slot N (1-5)" << std::endl;
    std::cout << "  load N   - Load game from slot N (1-5)" << std::endl;
    std::cout << "  saves    - List available save slots" << std::endl;
    std::cout << "  undo     - Undo last move" << std::endl;
    std::cout << std::endl;
}

void TerminalUI::displaySaveSlots() const {
    std::cout << std::endl << "Save Slots:" << std::endl;
    std::vector<std::string> slots = GameStateSerializer::getSaveSlots();
    for (size_t i = 0; i < slots.size(); i++) {
        std::cout << "  " << (i + 1) << ". " << slots[i] << std::endl;
    }
    std::cout << std::endl;
}

bool TerminalUI::parseMoveInput(const std::string& input, int& startRow, int& startCol, int& endRow, int& endCol) const {
    if (input.length() != 4) {
        return false;
    }
    
    char startColChar = std::tolower(input[0]);
    char startRowChar = input[1];
    
    if (startColChar < 'a' || startColChar > 'h' || startRowChar < '1' || startRowChar > '8') {
        return false;
    }
    
    startCol = startColChar - 'a';
    startRow = 8 - (startRowChar - '0');
    
    char endColChar = std::tolower(input[2]);
    char endRowChar = input[3];
    
    if (endColChar < 'a' || endColChar > 'h' || endRowChar < '1' || endRowChar > '8') {
        return false;
    }
    
    endCol = endColChar - 'a';
    endRow = 8 - (endRowChar - '0');
    
    return true;
}

std::string TerminalUI::getPieceSymbol(Piece* piece) const {
    if (dynamic_cast<King*>(piece)) {
        return "K";
    } else if (dynamic_cast<Queen*>(piece) || dynamic_cast<ArmoredQueen*>(piece)) {
        return "Q";
    } else if (dynamic_cast<Rook*>(piece)) {
        return "R";
    } else if (dynamic_cast<Bishop*>(piece)) {
        return "B";
    } else if (dynamic_cast<Knight*>(piece)) {
        return "N";
    } else if (dynamic_cast<Pawn*>(piece) || dynamic_cast<SuperPawn*>(piece)) {
        return "P";
    } else if (dynamic_cast<Spy*>(piece)) {
        return "S";
    } else if (dynamic_cast<Joker*>(piece)) {
        return "J";
    }
    return ".";
}

std::string TerminalUI::getColorizedPiece(Piece* piece) const {
    std::string symbol = getPieceSymbol(piece);
    
    if (piece->getIsWhite()) {
        return BRIGHT_WHITE + BG_BRIGHT_BLACK + symbol + RESET;
    } else {
        return BRIGHT_BLACK + BG_BRIGHT_WHITE + symbol + RESET;
    }
}

void TerminalUI::clearScreen() const {
    std::cout << "\033[2J\033[H";
}

void TerminalUI::waitForInput() const {
    std::cout << std::endl << "Press Enter to continue...";
    std::cin.ignore();
    std::cin.get();
}