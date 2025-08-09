#include <string>
#include <sstream>
#include "ship.h"

struct BattleShipGame;

char extractShipID(std::string line){
 return line[0];
}

std::string extractShipType(std::string line){
size_t firstComma = line.find(',');
size_t secondComma = line.find(',',firstComma+1);

return line.substr(firstComma + 1,secondComma - firstComma-1);

}

std::string extractShipCoordinates(std::string line){

 size_t secondComma = line.find(',',line.find(',')+1);
 return line.substr(secondComma+1);

}

int shipLength(std::string line){
 std::string coords = extractShipCoordinates(line);
 if(coords.empty()){
   return 0;
 }
 int count = 1;
 for(size_t i = 0; i < coords.size(); i++){
    if(coords[i] == ','){
    count++;
    }
 }
 return count;

}

void getCoordinates(std::string line, std::string array[]){
std::string coords = extractShipCoordinates(line);
    std::stringstream ss(coords);
    std::string coord;
    int i = 0;
    
    while (std::getline(ss, coord, ',')) {
        array[i++] = coord;
    }

}

bool isShipHorizontal(std::string line){
  std::string coords[100];
    getCoordinates(line, coords);
    char firstRow = coords[0][0];
    
    for (int i = 1; i < shipLength(line); i++) {
        if (coords[i][0] != firstRow) {
            return false;
        }
    }
    return true;
}

bool isShipVertical(std::string line){
  std::string coords[100];
    getCoordinates(line, coords);
    char firstCol = coords[0][1];
    
    for (int i = 1; i < shipLength(line); i++) {
        if (coords[i][1] != firstCol) {
            return false;
        }
    }
    return true;
}

bool isValidShipPlacement(std::string line){

return isShipHorizontal(line) || isShipVertical(line);

}

bool isHit(char row, int column, std::string line){
 std::string coords[100];
    getCoordinates(line, coords);
    int length = shipLength(line);
    
    for (int i = 0; i < length; i++) {
        char coordRow = coords[i][0];
        char coordColChar = coords[i][1];
        int coordCol = coordColChar - '0';
        
        if (coordRow == row && coordCol == column) {
            return true;
        }
    }
    return false;
}

