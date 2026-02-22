#include "GameStateSerializer.h"
#include "../models/pieces.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <sys/stat.h>

bool GameStateSerializer::saveGame(const Game* game, const std::string& filename) {
    GameData data;
    
    data.isWhiteTurn = game->getIsWhiteTurn();
    data.lastMoveRow = game->getLastMoveRow();
    data.lastMoveCol = game->getLastMoveCol();
    data.turnCount = game->getTurnCount();
    data.gameMode = game->getCurrentMode();
    data.useSpecialPieces = true;
    
    serializeBoardState(game, data);
    
    data.energyWhite = game->getModeManager().getEnergy(true);
    data.energyBlack = game->getModeManager().getEnergy(false);
    data.massacreMode = game->getMassacreMode();
    data.whiteQueenCaptured = game->getWhiteQueenCaptured();
    data.blackQueenCaptured = game->getBlackQueenCaptured();
    data.movesUsed = 0;
    data.currentSeason = game->getCurrentSeason();
    
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    file << static_cast<int>(data.gameMode) << "\n";
    
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            file << data.boardState[i][j] << " " 
                 << data.pieceColors[i][j] << " " 
                 << data.pieceAlive[i][j] << " " 
                 << data.pieceMoved[i][j] << " ";
        }
        file << "\n";
    }
    
    file << data.isWhiteTurn << "\n";
    file << data.lastMoveRow << " " << data.lastMoveCol << "\n";
    file << data.turnCount << "\n";
    file << data.energyWhite << " " << data.energyBlack << "\n";
    file << data.massacreMode << "\n";
    file << data.whiteQueenCaptured << " " << data.blackQueenCaptured << "\n";
    file << data.movesUsed << "\n";
    file << static_cast<int>(data.currentSeason) << "\n";
    
    file.close();
    return true;
}

Game* GameStateSerializer::loadGame(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return nullptr;
    }
    
    GameData data;
    
    int gameModeInt;
    file >> gameModeInt;
    data.gameMode = static_cast<GameMode>(gameModeInt);
    
    data.boardState.resize(8, std::vector<int>(8, 0));
    data.pieceColors.resize(8, std::vector<int>(8, 0));
    data.pieceAlive.resize(8, std::vector<int>(8, 0));
    data.pieceMoved.resize(8, std::vector<int>(8, 0));
    
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            file >> data.boardState[i][j] 
                 >> data.pieceColors[i][j] 
                 >> data.pieceAlive[i][j] 
                 >> data.pieceMoved[i][j];
        }
    }
    
    file >> data.isWhiteTurn;
    file >> data.lastMoveRow >> data.lastMoveCol;
    file >> data.turnCount;
    file >> data.energyWhite >> data.energyBlack;
    file >> data.massacreMode;
    file >> data.whiteQueenCaptured >> data.blackQueenCaptured;
    file >> data.movesUsed;
    int seasonInt;
    file >> seasonInt;
    data.currentSeason = static_cast<Season>(seasonInt);
    
    file.close();
    
    if (!validateGameData(data)) {
        return nullptr;
    }
    
    Game* game = new Game(data.gameMode, true);
    
    game->setIsWhiteTurn(data.isWhiteTurn);
    game->setLastMoveRow(data.lastMoveRow);
    game->setLastMoveCol(data.lastMoveCol);
    game->setTurnCount(data.turnCount);
    game->setMassacreMode(data.massacreMode);
    game->setWhiteQueenCaptured(data.whiteQueenCaptured);
    game->setBlackQueenCaptured(data.blackQueenCaptured);
    game->getModeManager().setEnergy(true, data.energyWhite);
    game->getModeManager().setEnergy(false, data.energyBlack);
    
    deserializeBoardState(game, data);
    
    return game;
}

bool GameStateSerializer::saveGameToSlot(const Game* game, int slot) {
    if (slot < 1 || slot > MAX_SAVE_SLOTS) {
        return false;
    }
    
    std::string filename = getSaveFilename(slot);
    return saveGame(game, filename);
}

Game* GameStateSerializer::loadGameFromSlot(int slot) {
    if (slot < 1 || slot > MAX_SAVE_SLOTS) {
        return nullptr;
    }
    
    std::string filename = getSaveFilename(slot);
    return loadGame(filename);
}

std::vector<std::string> GameStateSerializer::getSaveSlots() {
    std::vector<std::string> slots;
    for (int i = 1; i <= MAX_SAVE_SLOTS; i++) {
        std::string filename = getSaveFilename(i);
        struct stat buffer;
        if (stat(filename.c_str(), &buffer) == 0) {
            slots.push_back("Slot " + std::to_string(i) + " (Saved)");
        } else {
            slots.push_back("Slot " + std::to_string(i) + " (Empty)");
        }
    }
    return slots;
}

bool GameStateSerializer::deleteSaveSlot(int slot) {
    if (slot < 1 || slot > MAX_SAVE_SLOTS) {
        return false;
    }
    
    std::string filename = getSaveFilename(slot);
    return remove(filename.c_str()) == 0;
}

int GameStateSerializer::getPieceTypeCode(Piece* piece) {
    if (dynamic_cast<King*>(piece)) return 1;
    if (dynamic_cast<Queen*>(piece)) return 2;
    if (dynamic_cast<Rook*>(piece)) return 3;
    if (dynamic_cast<Bishop*>(piece)) return 4;
    if (dynamic_cast<Knight*>(piece)) return 5;
    if (dynamic_cast<Pawn*>(piece)) return 6;
    if (dynamic_cast<SuperPawn*>(piece)) return 7;
    if (dynamic_cast<ArmoredQueen*>(piece)) return 8;
    if (dynamic_cast<Spy*>(piece)) return 9;
    if (dynamic_cast<Joker*>(piece)) return 10;
    return 0;
}

Piece* GameStateSerializer::createPieceFromCode(int typeCode, bool isWhite) {
    switch (typeCode) {
        case 1: return new King(isWhite);
        case 2: return new Queen(isWhite);
        case 3: return new Rook(isWhite);
        case 4: return new Bishop(isWhite);
        case 5: return new Knight(isWhite);
        case 6: return new Pawn(isWhite);
        case 7: return new SuperPawn(isWhite);
        case 8: return new ArmoredQueen(isWhite);
        case 9: return new Spy(isWhite);
        case 10: return new Joker(isWhite);
        default: return nullptr;
    }
}

std::string GameStateSerializer::getSaveFilename(int slot) {
    return "save_slot_" + std::to_string(slot) + ".dat";
}

bool GameStateSerializer::validateGameData(const GameData& data) {
    
    if (data.boardState.size() != 8) return false;
    for (const auto& row : data.boardState) {
        if (row.size() != 8) return false;
    }
    
    
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (data.boardState[i][j] < 0 || data.boardState[i][j] > 10) return false;
        }
    }
    
    
    if (data.gameMode < GameMode::STANDARD || data.gameMode > GameMode::MISSION) return false;
    
    if (data.currentSeason < Season::NONE || data.currentSeason > Season::WINTER) return false;
    
    if (data.lastMoveRow < -1 || data.lastMoveRow > 7) return false;
    if (data.lastMoveCol < -1 || data.lastMoveCol > 7) return false;
    
    if (data.energyWhite < 0 || data.energyWhite > 100) return false;
    if (data.energyBlack < 0 || data.energyBlack > 100) return false;
    
    if (data.massacreMode < 0 || data.massacreMode > 1) return false;
    if (data.whiteQueenCaptured < 0 || data.whiteQueenCaptured > 1) return false;
    if (data.blackQueenCaptured < 0 || data.blackQueenCaptured > 1) return false;
    
    return true;
}

void GameStateSerializer::serializeBoardState(const Game* game, GameData& data) {
    data.boardState.resize(8, std::vector<int>(8, 0));
    data.pieceColors.resize(8, std::vector<int>(8, 0));
    data.pieceAlive.resize(8, std::vector<int>(8, 0));
    data.pieceMoved.resize(8, std::vector<int>(8, 0));
    
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            Piece* piece = game->getBoard()->getPiece(i, j);
            if (piece != nullptr) {
                data.boardState[i][j] = getPieceTypeCode(piece);
                data.pieceColors[i][j] = piece->getIsWhite() ? 1 : 0;
                data.pieceAlive[i][j] = piece->getIsAlive() ? 1 : 0;
                data.pieceMoved[i][j] = piece->getHasMoved() ? 1 : 0;
            } else {
                data.boardState[i][j] = 0;
                data.pieceColors[i][j] = 0;
                data.pieceAlive[i][j] = 0;
                data.pieceMoved[i][j] = 0;
            }
        }
    }
}

void GameStateSerializer::deserializeBoardState(Game* game, const GameData& data) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            Piece* existingPiece = game->getBoard()->getPiece(i, j);
            if (existingPiece != nullptr) {
                delete existingPiece;
                game->getBoard()->setPiece(i, j, nullptr);
            }
        }
    }
    
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (data.boardState[i][j] != 0) {
                Piece* piece = createPieceFromCode(data.boardState[i][j], data.pieceColors[i][j] == 1);
                if (piece != nullptr) {
                    piece->setIsAlive(data.pieceAlive[i][j] == 1);
                    piece->setHasMoved(data.pieceMoved[i][j] == 1);
                    game->getBoard()->setPiece(i, j, piece);
                }
            }
        }
    }
}