// Battleships.cpp : Definiert den Einstiegspunkt für die Konsolenanwendung.
//
#pragma once

#include "stdafx.h"

#include <random>
#include <ctime>
//#include <vector>
//#include <conio.h>



//My libs
//#include "Multiplayer.h"
//#include "Player.h"
//#include "AI.h"
#include "Gameplay.h"



// Main function
int main()
{
    Player p1, p2;
    p1.name = "Player 1";
    p2.name = "Player 2";
    srand(time(0));
    int choice = 0;
    char ip[100];

    // Menu Loop
    while (choice != 9) {
        std::cout << "1: Start game\n";
        std::cout << "2: Quick match\n";
        std::cout << "3: Start game VS AI \n";
        std::cout << "4: Quick match VS AI \n";
        std::cout << "5: Host match\n";
        std::cout << "6: Join match\n";
		std::cout << "7: Host quick match\n";
        std::cout << "8: Join quick match\n";
        std::cout << "9: Exit\n";

		//Take input and limit it between 1-9
        if (!(std::cin >> choice && choice > 0 && choice < 9)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1:
                shipPlacementPhase(&p1);
                shipPlacementPhase(&p2);
                StartGame(p1, p2,false);
                break;
            case 2:
                shipPlacementPhase(&p1, true);
                shipPlacementPhase(&p2, true);
                StartGame(p1, p2,false);
                break;
            case 3:
                shipPlacementPhase(&p1, false);
                shipPlacementPhase(&p2, true);
				StartGame(p1, p2, true);
                break;
            case 4:
                shipPlacementPhase(&p1, true);
                shipPlacementPhase(&p2, true);
				StartGame(p1, p2, true);
                break;
            case 5:
                if (startServer() == 0) {
                    shipPlacementPhase(&p1,false);
                    p2 =receivePlayer();
                    StartGameMultiplayer(p1, p2,true);
                }
                break;
            case 6:
				
                std::cout << "Enter server IP address: ";
                std::cin >> ip;
                if (connectServer(ip) == 0) {
                    shipPlacementPhase(&p2,false);
					sendPlayer(p2);
					StartGameMultiplayer(p1,p2,false);
				}
				case 7:
                if (startServer() == 0) {
                    shipPlacementPhase(&p1,true);
                    p2 =receivePlayer();
                    StartGameMultiplayer(p1, p2,true);
                }
                break;
            case 8:
				
                std::cout << "Enter server IP address: ";
                std::cin >> ip;
                if (connectServer(ip) == 0) {
                    shipPlacementPhase(&p2,true);
					sendPlayer(p2);
					StartGameMultiplayer(p1,p2,false);
				}
		}
	}
}


