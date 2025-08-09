#ifndef BATTLESHIPS_H
#define BATTLESHIPS_H

#include <string>
#include <iostream>
#include <fstream>
#include <sstream>

#include "ship.h"

struct BattleShipGame{
    char playerAGrid[10][10];
    char playerBGrid[10][10];
    std::string playerAShipInfo[5];
    std::string playerBShipInfo[5];
    bool playerATurn;
};

void loadGameInfo(BattleShipGame& game, std::string playerAFileName, std::string playerBFileName);
bool playerShoots(BattleShipGame& game, char row, int column);
bool isShipSunk(BattleShipGame& game, std::string line, bool playerA);
int numberOfShipsLeft(BattleShipGame& game, bool playerA);
int numberOfShotsTaken(BattleShipGame& game, bool playerA);
double accuracy(BattleShipGame& game, bool playerA);
char determineWinner(BattleShipGame& game);
void saveGameState(BattleShipGame& game, std::string playerAFileName, std::string playerBFileName);

#endif /*BATTLESHIPS_H*/