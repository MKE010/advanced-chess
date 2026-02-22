#ifndef PLAYER_H
#define PLAYER_H

class Player {
private:
    bool isWhite;

public:
    Player(bool white);
    bool getIsWhite() const;
};

#endif