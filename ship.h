#ifndef SHIP_H
#define SHIP_H

#include <string>
#include <sstream>

#include "battleships.h"

struct BattleShipGame;

//ID,Type,Coordinates
char extractShipID(std::string line);
std::string extractShipType(std::string line);
std::string extractShipCoordinates(std::string line);
int shipLength(std::string line);
void getCoordinates(std::string line, std::string array[]);
bool isShipHorizontal(std::string line);
bool isShipVertical(std::string line);
bool isValidShipPlacement(std::string line);
bool isHit(char row, int column, std::string line);

#endif /*SHIP_H*/