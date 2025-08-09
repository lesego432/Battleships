#include <iostream>
#include <string>

#include "ship.h"
#include "battleships.h"

using namespace std;

int main()
{
    BattleShipGame bsp;
    bsp.playerATurn = true;
    loadGameInfo(bsp, "studentA.txt", "studentB.txt");
    cout << "Player A shoots: " << (playerShoots(bsp, 'E', 5) ? "hit" : "miss") << endl;
    cout << "Player B shoots: " << (playerShoots(bsp, 'A', 0) ? "hit" : "miss") << endl;
    cout << "Player A shoots: " << (playerShoots(bsp, 'I', 9) ? "hit" : "miss") << endl;
    cout << "Player B shoots: " << (playerShoots(bsp, 'A', 1) ? "hit" : "miss") << endl;
    cout << "Player A shoots: " << (playerShoots(bsp, 'C', 3) ? "hit" : "miss") << endl;
    cout << "Player B shoots: " << (playerShoots(bsp, 'B', 0) ? "hit" : "miss") << endl;
    cout << "Player A shoots: " << (playerShoots(bsp, 'A', 0) ? "hit" : "miss") << endl;
    cout << "Player B shoots: " << (playerShoots(bsp, 'C', 0) ? "hit" : "miss") << endl;
    cout << "Player A shoots: " << (playerShoots(bsp, 'B', 3) ? "hit" : "miss") << endl;
    cout << "Player B shoots: " << (playerShoots(bsp, 'D', 0) ? "hit" : "miss") << endl;
    saveGameState(bsp, "studentAboard.txt", "studentBboard.txt");
    cout << "Player A number of ships left: " << numberOfShipsLeft(bsp, true) << endl;
    cout << "Player B number of ships left: " << numberOfShipsLeft(bsp, false) << endl;
    cout << accuracy(bsp, true) << endl;
    cout << accuracy(bsp, false) << endl;

    return 0;
}

/*
Expected output:
Player A shoots: hit
Player B shoots: hit
Player A shoots: miss
Player B shoots: miss
Player A shoots: miss
Player B shoots: hit
Player A shoots: miss
Player B shoots: hit
Player A shoots: hit
Player B shoots: hit
Player A number of ships left: 4
Player B number of ships left: 5
Player A accuracy: 0.4
Player B accuracy: 0.8

studentAboard.txt:
#,#, , , , , , , , 
#, , , , , , , , , 
#, , , , , , , , , 
#, , , , , , , , ,D
 , , , , ,E,E, , ,D
 , , , , , , , , ,D
 ,A,A,A,A,A, , , , 
 , , , , , , , , , 
 , , , , , , , , , 
 , , , ,C,C,C, , , 


studentBboard.txt
#, , , , , , , , , 
 ,A,A,#,A,A, , , , 
 , ,E,#, , , , , , 
 , ,E, , , , , , , 
 , , , , ,#, , , , 
 , , , , ,D, , , , 
 , , , , ,D, , , , 
 , , , , , , , , , 
 ,B,B,B,B, , , , ,#
 , , , ,C,C,C, , , 

*/