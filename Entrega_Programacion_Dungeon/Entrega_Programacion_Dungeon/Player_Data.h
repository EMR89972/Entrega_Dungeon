
#ifndef PLAYER_DATA_H
#define PLAYER_DATA_H

#include <string>

struct Player {
    std::string name;
    int row;
    int col;
    int lives;
    int gold;
    double attackBonus;
    bool alive;
};

struct SaveData {
    char name[32];
    int row;
    int col;
    int lives;
    int gold;
    double attackBonus;
};



#endif
