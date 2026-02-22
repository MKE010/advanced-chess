#include "Game.h"
#include "GameStateSerializer.h"
#include "../models/pieces.h"
#include "../models/utils.h"
#include "../models/game_modes.h"
#include <iostream>
#include <vector>
#include <algorithm>

Game::Game() {
    board = new Board();
    whitePlayer = new Player(true);
    blackPlayer = new Player(false);
    isWhiteTurn = true;
    lastMoveRow = -1;
    lastMoveCol = -1;
    massacreMode = false;
    whiteQueenCaptured = false;
    blackQueenCaptured = false;
    turnCount = 0;
    board->initialize();
    saveBoardState();
}

Game::Game(bool useSpecialPieces) {
    board = new Board();
    whitePlayer = new Player(true);
    blackPlayer = new Player(false);
    isWhiteTurn = true;
    lastMoveRow = -1;
    lastMoveCol = -1;
    massacreMode = false;
    whiteQueenCaptured = false;
    blackQueenCaptured = false;
    turnCount = 0;
    if (useSpecialPieces) {
        board->initializeWithSpecialPieces();
    } else {
        board->initialize();
    }
    saveBoardState();
}

Game::Game(GameMode mode, bool useSpecialPieces) {
    board = new Board();
    whitePlayer = new Player(true);
    blackPlayer = new Player(false);
    isWhiteTurn = true;
    lastMoveRow = -1;
    lastMoveCol = -1;
    massacreMode = false;
    whiteQueenCaptured = false;
    blackQueenCaptured = false;
    turnCount = 0;
    modeManager.setMode(mode);
    if (useSpecialPieces) {
        board->initializeWithSpecialPieces();
    } else {
        board->initialize();
    }
    
    if (mode == GameMode::MISSION) {
        std::vector<MissionObjective> objectives;
        MissionObjective obj1;
        obj1.type = MissionType::CAPTURE_PIECE;
        obj1.targetRow = 0;
        obj1.targetCol = 3;
        obj1.isCompleted = false;
        obj1.description = "Capture the enemy queen at position d8";
        objectives.push_back(obj1);
        
        MissionObjective obj2;
        obj2.type = MissionType::REACH_POSITION;
        obj2.targetRow = 3;
        obj2.targetCol = 3;
        obj2.isCompleted = false;
        obj2.description = "Move any piece to position d5";
        objectives.push_back(obj2);
        
        modeManager.setMissionObjectives(objectives);
        modeManager.setMaxMoves(30);
    }
    
    saveBoardState();
}

Game::~Game() {
    delete board;
    delete whitePlayer;
    delete blackPlayer;
}

void Game::startGame() {
    std::cout << "Chess Game Started!" << std::endl;
    displayGameMode();
    if (modeManager.getCurrentMode() == GameMode::ENERGY) {
        displayEnergy();
    } else if (modeManager.getCurrentMode() == GameMode::MISSION) {
        displayMissionStatus();
    }
    displaySeason();
    displayGame();
}

bool Game::makeMove(int startRow, int startCol, int endRow, int endCol) {
    Piece* piece = board->getPiece(startRow, startCol);
    
    if (piece == nullptr) {
        return false;
    }
    
    if (piece->getIsWhite() != isWhiteTurn) {
        return false;
    }
    
    if (modeManager.getCurrentMode() == GameMode::ENERGY && !canMakeMoveInEnergyMode(piece)) {
        return false;
    }
    
    if (modeManager.getCurrentMode() == GameMode::MISSION && !canMakeMoveInMissionMode()) {
        return false;
    }
    
    if (massacreMode) {
        Queen* queen = dynamic_cast<Queen*>(piece);
        if (!queen) {
            return false;
        }
    }
    
    if (dynamic_cast<King*>(piece)) {
        if (endCol - startCol == 2) {
            if (canCastleKingSide(isWhiteTurn)) {
                saveBoardState();
                board->setPiece(startRow, startCol, nullptr);
                board->setPiece(startRow, 6, piece);
                Piece* rook = board->getPiece(startRow, 7);
                board->setPiece(startRow, 7, nullptr);
                board->setPiece(startRow, 5, rook);
                piece->setHasMoved(true);
                rook->setHasMoved(true);
                isWhiteTurn = !isWhiteTurn;
                lastMoveRow = startRow;
                lastMoveCol = 6;
                
                moveHistory.push_back(Move(startRow, startCol, startRow, 6, false, true));
                turnCount++;
                seasonManager.nextTurn();
                modeManager.incrementMoves();
                triggerTimeBomb();
                return true;
            } else {
                return false;
            }
        } else if (startCol - endCol == 2) {
            if (canCastleQueenSide(isWhiteTurn)) {
                saveBoardState();
                board->setPiece(startRow, startCol, nullptr);
                board->setPiece(startRow, 2, piece);
                Piece* rook = board->getPiece(startRow, 0);
                board->setPiece(startRow, 0, nullptr);
                board->setPiece(startRow, 3, rook);
                piece->setHasMoved(true);
                rook->setHasMoved(true);
                isWhiteTurn = !isWhiteTurn;
                lastMoveRow = startRow;
                lastMoveCol = 2;
                
                moveHistory.push_back(Move(startRow, startCol, startRow, 2, false, true));
                turnCount++;
                seasonManager.nextTurn();
                modeManager.incrementMoves();
                triggerTimeBomb();
                return true;
            } else {
                return false;
            }
        }
    }
    
    if (dynamic_cast<Pawn*>(piece) || dynamic_cast<SuperPawn*>(piece)) {
        if (canEnPassant(startRow, startCol, endRow, endCol)) {
            saveBoardState();
            board->setPiece(startRow, startCol, nullptr);
            board->setPiece(endRow, endCol, piece);
            board->setPiece(startRow, endCol, nullptr);
            piece->setHasMoved(true);
            isWhiteTurn = !isWhiteTurn;
            lastMoveRow = endRow;
            lastMoveCol = endCol;
            
            moveHistory.push_back(Move(startRow, startCol, endRow, endCol, true, true));
            turnCount++;
            seasonManager.nextTurn();
            modeManager.incrementMoves();
            triggerTimeBomb();
            
            if (modeManager.getCurrentMode() == GameMode::ENERGY) {
                modeManager.restoreEnergy(piece->getIsWhite(), 15);
            }
            return true;
        }
    }
    
    if (piece->canMoveWithSeasonalEffects(board, startRow, startCol, endRow, endCol, &seasonManager)) {
        saveBoardState();
        Piece* targetPiece = board->getPiece(endRow, endCol);
        bool isCapture = (targetPiece != nullptr);
        
        if (targetPiece) {
            Queen* queen = dynamic_cast<Queen*>(targetPiece);
            if (queen) {
                if (queen->getIsWhite()) {
                    whiteQueenCaptured = true;
                } else {
                    blackQueenCaptured = true;
                }
                
                if (isMassacreModeTriggered()) {
                    activateMassacreMode();
                }
            }
            
            handleSpecialPieceCapture(targetPiece);
        }
        
        board->setPiece(endRow, endCol, piece);
        board->setPiece(startRow, startCol, nullptr);
        piece->setHasMoved(true);
        
        if (dynamic_cast<Joker*>(piece)) {
            handleJokerMove(piece, startRow, startCol, endRow, endCol);
        }
        
        if (dynamic_cast<Spy*>(piece)) {
            Spy* spy = dynamic_cast<Spy*>(piece);
            spy->setIdentityRevealed(true);
        }
        
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                Piece* p = board->getPiece(i, j);
                if (p != nullptr && (dynamic_cast<Pawn*>(p) || dynamic_cast<SuperPawn*>(p))) {
                    if (i != endRow || j != endCol) {
                        Pawn* pawn = dynamic_cast<Pawn*>(p);
                        if (pawn) {
                            pawn->setJustMovedTwoSquares(false);
                        }
                        SuperPawn* superPawn = dynamic_cast<SuperPawn*>(p);
                        if (superPawn) {
                            superPawn->setJustMovedTwoSquares(false);
                        }
                    }
                }
            }
        }
        
        if (dynamic_cast<Pawn*>(piece) || dynamic_cast<SuperPawn*>(piece)) {
            int rowDiff = abs(startRow - endRow);
            if (rowDiff == 2) {
                Pawn* pawn = dynamic_cast<Pawn*>(piece);
                if (pawn) {
                    pawn->setJustMovedTwoSquares(true);
                }
                SuperPawn* superPawn = dynamic_cast<SuperPawn*>(piece);
                if (superPawn) {
                    superPawn->setJustMovedTwoSquares(true);
                }
            }
        }
        
        isWhiteTurn = !isWhiteTurn;
        lastMoveRow = endRow;
        lastMoveCol = endCol;
        
        if (dynamic_cast<Pawn*>(piece) || dynamic_cast<SuperPawn*>(piece)) {
            if ((piece->getIsWhite() && endRow == 0) || (!piece->getIsWhite() && endRow == 7)) {
                promotePawn(endRow, endCol);
            }
        }
        
        moveHistory.push_back(Move(startRow, startCol, endRow, endCol, isCapture, false));
        turnCount++;
        seasonManager.nextTurn();
        modeManager.incrementMoves();
        
        if (modeManager.getCurrentMode() == GameMode::ENERGY) {
            int energyCost = modeManager.getMoveEnergyCost(piece);
            modeManager.consumeEnergy(!isWhiteTurn, energyCost);
            
            if (isCapture) {
                modeManager.restoreEnergy(!isWhiteTurn, 15);
            }
        }
        
        if (modeManager.getCurrentMode() == GameMode::MISSION) {
            modeManager.updateObjectives(this, startRow, startCol, endRow, endCol, isCapture);
        }
        
        triggerTimeBomb();
        return true;
    }
    
    return false;
}

bool Game::isGameOver() const {
    if (modeManager.getCurrentMode() == GameMode::MISSION) {
        if (modeManager.areAllObjectivesCompleted()) {
            return true;
        }
        if (modeManager.isMissionFailed()) {
            return true;
        }
    }
    
    if (isWhiteTurn) {
        return isCheckmate(true);
    } else {
        return isCheckmate(false);
    }
}

void Game::displayGame() const {
    board->display();
}

bool Game::isInCheck(bool isWhite) const {
    Piece* king = board->findKing(isWhite);
    if (king == nullptr) return false;
    
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            Piece* piece = board->getPiece(i, j);
            if (piece != nullptr && piece->getIsAlive() && piece->getIsWhite() != isWhite) {
                for (int k = 0; k < 8; k++) {
                    for (int l = 0; l < 8; l++) {
                        Piece* kingPiece = board->getPiece(k, l);
                        if (kingPiece == king) {
                            if (piece->canMoveWithSeasonalEffects(board, i, j, k, l, const_cast<SeasonManager*>(&seasonManager))) {
                                return true;
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

bool Game::isCheckmate(bool isWhite) const {
    if (!isInCheck(isWhite)) {
        return false;
    }
    
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            Piece* piece = board->getPiece(i, j);
            if (piece != nullptr && piece->getIsAlive() && piece->getIsWhite() == isWhite) {
                for (int k = 0; k < 8; k++) {
                    for (int l = 0; l < 8; l++) {
                        if (piece->canMoveWithSeasonalEffects(board, i, j, k, l, const_cast<SeasonManager*>(&seasonManager))) {
                            if (!board->wouldMoveCauseCheck(i, j, k, l, isWhite)) {
                                return false;
                            }
                        }
                    }
                }
            }
        }
    }
    
    return true;
}

std::vector<Move> Game::getAllValidMoves() const {
    std::vector<Move> validMoves;
    
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            Piece* piece = board->getPiece(i, j);
            if (piece != nullptr && piece->getIsAlive() && piece->getIsWhite() == isWhiteTurn) {
                for (int k = 0; k < 8; k++) {
                    for (int l = 0; l < 8; l++) {
                        if (piece->canMoveWithSeasonalEffects(board, i, j, k, l, const_cast<SeasonManager*>(&seasonManager))) {
                            Piece* targetPiece = board->getPiece(k, l);
                            bool isCapture = (targetPiece != nullptr);
                            validMoves.push_back(Move(i, j, k, l, isCapture, false));
                        }
                    }
                }
            }
        }
    }
    
    return validMoves;
}

std::vector<Move> Game::getValidMovesForPiece(int row, int col) const {
    std::vector<Move> validMoves;
    Piece* piece = board->getPiece(row, col);
    
    if (piece == nullptr || !piece->getIsAlive() || piece->getIsWhite() != isWhiteTurn) {
        return validMoves;
    }
    
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (piece->canMoveWithSeasonalEffects(board, row, col, i, j, const_cast<SeasonManager*>(&seasonManager))) {
                Piece* targetPiece = board->getPiece(i, j);
                bool isCapture = (targetPiece != nullptr);
                validMoves.push_back(Move(row, col, i, j, isCapture, false));
            }
        }
    }
    
    return validMoves;
}

void Game::displayValidMoves(int row, int col) const {
    std::vector<Move> moves = getValidMovesForPiece(row, col);
    
    if (moves.empty()) {
        std::cout << "No valid moves for the selected piece." << std::endl;
        return;
    }
    
    std::cout << "Valid moves for piece at " << (8 - row) << char('a' + col) << ":" << std::endl;
    for (const Move& move : moves) {
        std::cout << char('a' + move.getStartCol()) << (8 - move.getStartRow()) 
                  << " -> " << char('a' + move.getEndCol()) << (8 - move.getEndRow()) << std::endl;
    }
}

std::string Game::getMoveErrorMessage(int startRow, int startCol, int endRow, int endCol) const {
    Piece* piece = board->getPiece(startRow, startCol);
    
    if (piece == nullptr) {
        return "No piece at the starting position.";
    }
    
    if (piece->getIsWhite() != isWhiteTurn) {
        return "Cannot move opponent's piece.";
    }
    
    if (!board->isValidPosition(endRow, endCol)) {
        return "Invalid destination position.";
    }
    
    Piece* targetPiece = board->getPiece(endRow, endCol);
    if (targetPiece != nullptr && targetPiece->getIsWhite() == piece->getIsWhite()) {
        return "Cannot capture your own piece.";
    }
    
    if (modeManager.getCurrentMode() == GameMode::ENERGY && !canMakeMoveInEnergyMode(piece)) {
        int energyCost = modeManager.getMoveEnergyCost(piece);
        int currentEnergy = modeManager.getEnergy(piece->getIsWhite());
        return "Not enough energy to make this move. Cost: " + std::to_string(energyCost) + ", Available: " + std::to_string(currentEnergy);
    }
    
    if (modeManager.getCurrentMode() == GameMode::MISSION && !canMakeMoveInMissionMode()) {
        return "Mission failed: Maximum moves exceeded.";
    }
    
    if (!piece->canMoveWithSeasonalEffects(board, startRow, startCol, endRow, endCol, const_cast<SeasonManager*>(&seasonManager))) {
        Season currentSeason = seasonManager.getCurrentSeason();
        if (currentSeason != Season::NONE) {
            switch (currentSeason) {
                case Season::SPRING:
                    if (dynamic_cast<Pawn*>(piece) || dynamic_cast<SuperPawn*>(piece)) {
                        if (seasonManager.isPieceRestrictedThisTurn(piece)) {
                            return "Pawn movement restricted in Spring due to muddy ground.";
                        }
                    }
                    break;
                case Season::SUMMER:
                    if (dynamic_cast<Bishop*>(piece)) {
                        int distance = calculateDistance(startRow, startCol, endRow, endCol);
                        if (seasonManager.isMovementRangeLimited(piece, distance)) {
                            return "Bishop movement limited to 3 squares in Summer due to bright sunlight.";
                        }
                    }
                    break;
                case Season::AUTUMN:
                    if (dynamic_cast<Knight*>(piece)) {
                        if (seasonManager.isPieceRestrictedThisTurn(piece)) {
                            return "Knight movement restricted in Autumn due to hunger.";
                        }
                    }
                    break;
                case Season::WINTER:
                    if (dynamic_cast<Rook*>(piece)) {
                        int distance = calculateDistance(startRow, startCol, endRow, endCol);
                        if (seasonManager.isMovementRangeLimited(piece, distance)) {
                            return "Rook movement limited to 4 squares in Winter due to icy conditions.";
                        }
                    }
                    break;
                default:
                    break;
            }
        }
        return "Invalid move for this piece type.";
    }
    
    if (board->wouldMoveCauseCheck(startRow, startCol, endRow, endCol, isWhiteTurn)) {
        return "Move would put your king in check.";
    }
    
    return "Unknown error.";
}

void Game::undoLastMove() {
    if (moveHistory.empty() || boardHistory.empty()) {
        return;
    }
    
    std::vector<std::pair<int, bool>> boardSnapshot = boardHistory.back();
    boardHistory.pop_back();
    

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            Piece* piece = board->getPiece(i, j);
            if (piece != nullptr) {
                delete piece;
            }
            board->setPiece(i, j, nullptr);
        }
    }
    
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            int typeCode = boardSnapshot[i * 8 + j].first;
            bool isWhite = boardSnapshot[i * 8 + j].second;
            
            if (typeCode != 0) {
                Piece* piece = GameStateSerializer::createPieceFromCode(typeCode, isWhite);
                if (piece != nullptr) {
                    board->setPiece(i, j, piece);
                }
            }
        }
    }
    
    moveHistory.pop_back();
    isWhiteTurn = !isWhiteTurn;
    turnCount--;
    
   
    if (massacreMode && moveHistory.size() < 2) {
        massacreMode = false;
        whiteQueenCaptured = false;
        blackQueenCaptured = false;
    }
}

bool Game::canUndo() const {
    return !moveHistory.empty();
}

bool Game::canCastleKingSide(bool isWhite) const {
    int row = isWhite ? 7 : 0;
    
    Piece* king = board->getPiece(row, 4);
    Piece* rook = board->getPiece(row, 7);
    
    if (king == nullptr || rook == nullptr) {
        return false;
    }
    
    if (king->getHasMoved() || rook->getHasMoved()) {
        return false;
    }
    
    if (board->getPiece(row, 5) != nullptr || board->getPiece(row, 6) != nullptr) {
        return false;
    }
    
    if (board->isSquareUnderAttack(row, 4, !isWhite) ||
        board->isSquareUnderAttack(row, 5, !isWhite) ||
        board->isSquareUnderAttack(row, 6, !isWhite)) {
        return false;
    }
    
    return true;
}

bool Game::canCastleQueenSide(bool isWhite) const {
    int row = isWhite ? 7 : 0;
    
    Piece* king = board->getPiece(row, 4);
    Piece* rook = board->getPiece(row, 0);
    
    if (king == nullptr || rook == nullptr) {
        return false;
    }
    
    if (king->getHasMoved() || rook->getHasMoved()) {
        return false;
    }
    
    if (board->getPiece(row, 1) != nullptr || 
        board->getPiece(row, 2) != nullptr || 
        board->getPiece(row, 3) != nullptr) {
        return false;
    }
    
    if (board->isSquareUnderAttack(row, 4, !isWhite) ||
        board->isSquareUnderAttack(row, 3, !isWhite) ||
        board->isSquareUnderAttack(row, 2, !isWhite)) {
        return false;
    }
    
    return true;
}

bool Game::canEnPassant(int startRow, int startCol, int endRow, int endCol) const {
    if (lastMoveRow == -1 || lastMoveCol == -1) {
        return false;
    }
    
    Piece* piece = board->getPiece(startRow, startCol);
    Piece* lastMovedPiece = board->getPiece(lastMoveRow, lastMoveCol);
    
    if (piece == nullptr || lastMovedPiece == nullptr) {
        return false;
    }
    
    Pawn* pawn = dynamic_cast<Pawn*>(piece);
    SuperPawn* superPawn = dynamic_cast<SuperPawn*>(piece);
    Pawn* lastMovedPawn = dynamic_cast<Pawn*>(lastMovedPiece);
    SuperPawn* lastMovedSuperPawn = dynamic_cast<SuperPawn*>(lastMovedPiece);
    
    if ((pawn == nullptr && superPawn == nullptr) || (lastMovedPawn == nullptr && lastMovedSuperPawn == nullptr)) {
        return false;
    }
    
    bool justMovedTwo = false;
    if (lastMovedPawn) {
        justMovedTwo = lastMovedPawn->getJustMovedTwoSquares();
    } else if (lastMovedSuperPawn) {
        justMovedTwo = lastMovedSuperPawn->getJustMovedTwoSquares();
    }
    
    if (!justMovedTwo) {
        return false;
    }
    
    int direction = piece->getIsWhite() ? -1 : 1;
    
    if (endRow != startRow + direction) {
        return false;
    }
    
    if (abs(endCol - startCol) != 1) {
        return false;
    }
    
    if (endCol != lastMoveCol) {
        return false;
    }
    
    if (endRow != lastMoveRow) {
        return false;
    }
    
    return true;
}

void Game::promotePawn(int row, int col) {
    Piece* pawn = board->getPiece(row, col);
    if (pawn == nullptr) return;
    
    bool isWhite = pawn->getIsWhite();
    board->setPiece(row, col, new Queen(isWhite));
}

void Game::handleSpecialPieceCapture(Piece* capturedPiece) {
    ArmoredQueen* armoredQueen = dynamic_cast<ArmoredQueen*>(capturedPiece);
    if (armoredQueen && armoredQueen->isArmored()) {
        armoredQueen->decrementShield();
        return;
    }
    
    capturedPiece->setIsAlive(false);
}

void Game::handleJokerMove(Piece* jokerPiece, int startRow, int startCol, int endRow, int endCol) {
    (void)startRow;
    (void)startCol;
    (void)endRow;
    (void)endCol;
    Joker* joker = dynamic_cast<Joker*>(jokerPiece);
    if (joker) {
        joker->incrementMimicCount();
    }
}

void Game::saveBoardState() {
    std::vector<std::pair<int, bool>> boardSnapshot;
    boardSnapshot.resize(64);
    
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            Piece* piece = board->getPiece(i, j);
            if (piece != nullptr) {
                int typeCode = GameStateSerializer::getPieceTypeCode(piece);
                bool isWhite = piece->getIsWhite();
                boardSnapshot[i * 8 + j] = std::make_pair(typeCode, isWhite);
            } else {
                boardSnapshot[i * 8 + j] = std::make_pair(0, false);
            }
        }
    }
    
    boardHistory.push_back(boardSnapshot);
}

bool Game::isMassacreModeTriggered() const {
    return (whiteQueenCaptured && !blackQueenCaptured) || 
           (!whiteQueenCaptured && blackQueenCaptured);
}

void Game::activateMassacreMode() {
    massacreMode = true;
    std::cout << "MASSACRE MODE ACTIVATED!" << std::endl;
}

void Game::triggerTimeBomb() {
    for (size_t i = 0; i < timeBombTurns.size(); i++) {
        if (timeBombTurns[i] > 0) {
            timeBombTurns[i]--;
            if (timeBombTurns[i] == 0) {
                explodePiece(timeBombPieces[i].first, timeBombPieces[i].second);
            }
        }
    }
}

void Game::explodePiece(int row, int col) {
    board->setPiece(row, col, nullptr);
    
    for (int i = row - 1; i <= row + 1; i++) {
        for (int j = col - 1; j <= col + 1; j++) {
            if (board->isValidPosition(i, j) && !(i == row && j == col)) {
                Piece* piece = board->getPiece(i, j);
                if (piece != nullptr) {
                    piece->setIsAlive(false);
                    board->setPiece(i, j, nullptr);
                }
            }
        }
    }
}

Season Game::getCurrentSeason() const {
    return seasonManager.getCurrentSeason();
}

void Game::displaySeason() const {
    Season season = seasonManager.getCurrentSeason();
    std::string seasonName;
    switch (season) {
        case Season::SPRING:
            seasonName = "SPRING - Pawns move once per two turns due to muddy ground";
            break;
        case Season::SUMMER:
            seasonName = "SUMMER - Bishops limited to 3-square movement due to bright sunlight";
            break;
        case Season::AUTUMN:
            seasonName = "AUTUMN - Knights move once per two turns due to hunger";
            break;
        case Season::WINTER:
            seasonName = "WINTER - Rooks limited to 4-square movement due to icy conditions";
            break;
        default:
            seasonName = "NO SEASONAL EFFECTS";
            break;
    }
    std::cout << "Current Season: " << seasonName << std::endl;
}

void Game::setGameMode(GameMode mode) {
    modeManager.setMode(mode);
}

GameMode Game::getCurrentMode() const {
    return modeManager.getCurrentMode();
}

void Game::displayGameMode() const {
    GameMode mode = modeManager.getCurrentMode();
    std::string modeName;
    switch (mode) {
        case GameMode::STANDARD:
            modeName = "STANDARD MODE - Classic chess rules";
            break;
        case GameMode::ENERGY:
            modeName = "ENERGY MODE - Moves cost energy, capturing restores energy";
            break;
        case GameMode::MISSION:
            modeName = "MISSION MODE - Complete objectives in limited moves";
            break;
    }
    std::cout << "Game Mode: " << modeName << std::endl;
}

void Game::displayEnergy() const {
    if (modeManager.getCurrentMode() == GameMode::ENERGY) {
        std::cout << "Energy - White: " << modeManager.getEnergy(true) 
                  << ", Black: " << modeManager.getEnergy(false) << std::endl;
    }
}

void Game::displayMissionStatus() const {
    if (modeManager.getCurrentMode() == GameMode::MISSION) {
        std::cout << "Mission Status - Moves remaining: " << modeManager.getMovesRemaining() << std::endl;
        const std::vector<MissionObjective>& objectives = modeManager.getObjectives();
        for (size_t i = 0; i < objectives.size(); i++) {
            std::cout << "Objective " << (i + 1) << ": " << objectives[i].description 
                      << " [" << (objectives[i].isCompleted ? "COMPLETED" : "PENDING") << "]" << std::endl;
        }
    }
}

bool Game::canMakeMoveInEnergyMode(Piece* piece) const {
    if (modeManager.getCurrentMode() != GameMode::ENERGY) {
        return true;
    }
    
    int energyCost = modeManager.getMoveEnergyCost(piece);
    int currentEnergy = modeManager.getEnergy(piece->getIsWhite());
    return currentEnergy >= energyCost;
}

bool Game::canMakeMoveInMissionMode() const {
    if (modeManager.getCurrentMode() != GameMode::MISSION) {
        return true;
    }
    
    return !modeManager.isMissionFailed();
}

bool Game::getIsWhiteTurn() const {
    return isWhiteTurn;
}

Board* Game::getBoard() const {
    return board;
}

ModeManager& Game::getModeManager() {
    return modeManager;
}

const ModeManager& Game::getModeManager() const {
    return modeManager;
}

int Game::getLastMoveRow() const {
    return lastMoveRow;
}

int Game::getLastMoveCol() const {
    return lastMoveCol;
}

int Game::getTurnCount() const {
    return turnCount;
}

bool Game::getMassacreMode() const {
    return massacreMode;
}

bool Game::getWhiteQueenCaptured() const {
    return whiteQueenCaptured;
}

bool Game::getBlackQueenCaptured() const {
    return blackQueenCaptured;
}

const std::vector<Move>& Game::getMoveHistory() const {
    return moveHistory;
}

const std::vector<std::pair<int, int>>& Game::getTimeBombPieces() const {
    return timeBombPieces;
}

const std::vector<int>& Game::getTimeBombTurns() const {
    return timeBombTurns;
}

void Game::setIsWhiteTurn(bool isWhiteTurn) {
    this->isWhiteTurn = isWhiteTurn;
}

void Game::setLastMoveRow(int row) {
    lastMoveRow = row;
}

void Game::setLastMoveCol(int col) {
    lastMoveCol = col;
}

void Game::setTurnCount(int count) {
    turnCount = count;
}

void Game::setMassacreMode(bool enabled) {
    massacreMode = enabled;
}

void Game::setWhiteQueenCaptured(bool captured) {
    whiteQueenCaptured = captured;
}

void Game::setBlackQueenCaptured(bool captured) {
    blackQueenCaptured = captured;
}

int Game::calculateDistance(int startRow, int startCol, int endRow, int endCol) const {
    return std::max(abs(startRow - endRow), abs(startCol - endCol));
}