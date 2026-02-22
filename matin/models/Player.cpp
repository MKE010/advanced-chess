#include "Player.h"

Player::Player(bool white) : isWhite(white) {}

bool Player::getIsWhite() const {
    return isWhite;
}