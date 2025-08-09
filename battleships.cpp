#include <string>
#include <iostream>
#include <fstream>
#include <sstream>

#include "ship.h"
#include "battleships.h"

void loadPlayerData(const std::string& filename, std::string shipInfo[5], char grid[10][10]) {
    std::ifstream file(filename.c_str());
    if (!file) {
        shipInfo[0] = "A,Carrier,G1,G2,G3,G4,G5";
        shipInfo[1] = "B,Battleship,A0,B0,C0,D0";
        shipInfo[2] = "C,Submarine,J4,J5,J6";
        shipInfo[3] = "D,Light Cruiser,D9,E9,F9";
        shipInfo[4] = "E,Destroyer,E5,E6";
    } else {
        for (int i = 0; i < 5 && std::getline(file, shipInfo[i]); i++) {}
        file.close();
    }

    for (int i = 0; i < 5; i++) {
        std::string coords[100];
        getCoordinates(shipInfo[i], coords);
        char id = extractShipID(shipInfo[i]);
        for (int j = 0; j < shipLength(shipInfo[i]); j++) {
            int row = coords[j][0] - 'A';
            int col = coords[j][1] - '0';
            grid[row][col] = id;
        }
    }
}

void loadGameInfo(BattleShipGame& game, std::string playerAFileName, std::string playerBFileName){
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            game.playerAGrid[i][j] = ' ';
            game.playerBGrid[i][j] = ' ';
        }
    }
    loadPlayerData(playerAFileName, game.playerAShipInfo, game.playerAGrid);
    loadPlayerData(playerBFileName, game.playerBShipInfo, game.playerBGrid);
}
bool playerShoots(BattleShipGame& game, char row, int column){
    if (row < 'A' || row > 'J' || column < 0 || column > 9) return false;
    
    int r = row - 'A';
    bool hit = false;
    char (*targetGrid)[10] = game.playerATurn ? game.playerBGrid : game.playerAGrid;
    
    if (targetGrid[r][column] != ' ') hit = true;
    targetGrid[r][column] = '#';
    
    game.playerATurn = !game.playerATurn;
    return hit;
}
bool isShipSunk(BattleShipGame& game, std::string line, bool playerA){
     char (*grid)[10] = playerA ? game.playerAGrid : game.playerBGrid;
    std::string coords[100];
    getCoordinates(line, coords);
    
    for (int i = 0; i < shipLength(line); i++) {
        int r = coords[i][0] - 'A';
        int c = coords[i][1] - '0';
        if (grid[r][c] != '#') return false;
    }
    return true;
}
int numberOfShipsLeft(BattleShipGame& game, bool playerA){
    std::string* info = playerA ? game.playerAShipInfo : game.playerBShipInfo;
    int count = 0;
    for (int i = 0; i < 5; i++) {
        if (!isShipSunk(game, info[i], playerA)) count++;
    }
    return count;
}
int numberOfShotsTaken(BattleShipGame& game, bool playerA){
  char (*grid)[10] = playerA ? game.playerBGrid : game.playerAGrid;
    int count = 0;
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (grid[i][j] == '#') count++;
        }
    }
    return count;   
}
double accuracy(BattleShipGame& game, bool playerA){
      char (*grid)[10] = playerA ? game.playerBGrid : game.playerAGrid;
    int shots = numberOfShotsTaken(game, playerA);
    if (shots == 0) return 0.0;
    
    int hits = 0;
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (grid[i][j] == '#' && grid[i][j] != ' ') hits++;
        }
    }
    return static_cast<double>(hits) / shots;
}
char determineWinner(BattleShipGame& game){
      bool aWon = (numberOfShipsLeft(game, false) == 0);
    bool bWon = (numberOfShipsLeft(game, true) == 0);
    
    if (aWon && bWon) return 'D';
    if (aWon) return 'A';
    if (bWon) return 'B';
    return 'U';
}
void saveGameState(BattleShipGame& game, std::string playerAFileName, std::string playerBFileName){
      std::ofstream aFile(playerAFileName.c_str());
    std::ofstream bFile(playerBFileName.c_str());
    
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            aFile << game.playerAGrid[i][j];
            bFile << game.playerBGrid[i][j];
            if (j < 9) {
                aFile << ',';
                bFile << ',';
            }
        }
        if (i < 9) {
            aFile << '\n';
            bFile << '\n';
        }
    }
    aFile.close();
    bFile.close();
}