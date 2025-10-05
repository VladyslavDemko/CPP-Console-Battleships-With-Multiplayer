#include "Gameplay.h"

void clearScreen(int lines)
{
	std::string str;
	for (int i = 0; i < lines; i++)str += "\n";
	std::cout << str;
}


void StartGame(Player& p1, Player& p2, bool vsAI)
{

	int x, y;
	bool currentlyPlayer1 = true;
	bool hit = false;
	//Ai specific vars
	int planCounter = 0;
	int lastHitShip[2] = { -1,-1 };
	std::string difficulty;
	if (vsAI)
	{
		difficulty = AIDifficultyMenu();
	}
	while (p1.health > 0 && p2.health > 0)//Game Loop
	{
		if (vsAI && !currentlyPlayer1)goto AISKIPKEY;
		std::cout << "Press any key to continue\n";
		_getch();
		AISKIPKEY:

		if (currentlyPlayer1)
		{
			p1.DisplayFields();
			std::cout << "Player 1's turn!\n";
		}
		else
		{
			if (!vsAI) p2.DisplayFields();
			std::cout << "Player 2's turn!\n";
			if (vsAI)
			{
				if (difficulty == "easy") AiEasy(x, y);
				if (difficulty == "hard") AiHard(x, y, planCounter, lastHitShip, p2);
			}

		}
		if (vsAI && !currentlyPlayer1)goto AISKIP;
		std::cout << "Input target coordinates in format (column row)\n";

		if (!(std::cin >> x && x >= 0 && x <= 9)) //If input for X is out of bounds
		{
			std::cout << "Invalid coordinates, try again\n";
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			continue;
		}
		if (!(std::cin >> y && y >= 0 && y <= 9)) //If input for Y is out of bounds
		{
			std::cout << "Invalid coordinates, try again\n";
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			continue;
		}
	AISKIP:
		//Coordinates are valid
		Player* currentPlayer;
		Player* enemyPlayer;
		if (currentlyPlayer1)
		{
			currentPlayer = &p1;
			enemyPlayer = &p2;
		}
		else
		{
			currentPlayer = &p2;
			enemyPlayer = &p1;
		}


		if (enemyPlayer->fieldShips[x][y] == '#')	//Hit?
		{
			enemyPlayer->health--;
			std::cout << "Hit enemy ship\n";//Debug
			currentPlayer->fieldEnemy[x][y] = '*';	//Mark hit on own enemy field
			enemyPlayer->fieldShips[x][y] = '*';	//Mark hit on enemy ships field
			hit = true;
		}
		else	//Miss
		{
			if (currentPlayer->fieldEnemy[x][y] == '*');	//If we target a sunk ship again, don't overwrite it
			else currentPlayer->fieldEnemy[x][y] = '.';	//Mark miss on own enemy field
			if (enemyPlayer->fieldShips[x][y] == '*');	//If we target a sunk ship again, don't overwrite it
			else enemyPlayer->fieldShips[x][y] = '.';
			hit = false;
		}


		//Turn switching
		if (!hit)
			currentlyPlayer1 = !currentlyPlayer1;
		clearScreen(40);
	}//Game Loop




	//GAME OVER
	clearScreen(8);
	std::cout << "\tGAME OVER\n";
	if (p1.health > p2.health) std::cout << "\tPlayer 1 wins!\n";
	else std::cout << "\tPlayer 2 wins!\n";
	std::cout << "\n\n\n\n";

}







void shipPlacementPhase(Player* currentPlayer, bool random)
{
	int x, y;

	int battleshipsToPlace = 1;
	int cruisersToPlace = 2;
	int destroyersToPlace = 3;

	std::string direction, shipType;
	while (battleshipsToPlace > 0 || cruisersToPlace > 0 || destroyersToPlace > 0)
	{
		clearScreen(8);
		currentPlayer->DisplayFields();
		std::cout << currentPlayer->name << "\n";
		std::cout << "Place your ships one at a time using following structure: (x y direction first letter of ship type)\n";
		std::cout << "Directions: up,down,left,right\n";
		std::cout << "Ship types: (b)attleship(4 tiles), (c)ruiser(3 tiles), (d)estroyer(2 tiles)\n";

		//Ships left to place print
		std::cout << "Ships left to place: Battleship " << battleshipsToPlace << " " << "Cruisers " << cruisersToPlace << " " << "Destroyers " << destroyersToPlace << "\n";

		bool inputFailures[4];
		for (int i = 0; i < 4; i++)inputFailures[i] = false;
		//std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		//std::cin.clear();
		if (!random)	//normal and random placement
		{
			//Taking in and checking input
			std::cin >> x;
			if (!(x >= 0 && x <= 9))inputFailures[0] = true;
			std::cin >> y;
			if (!(y >= 0 && y <= 9))inputFailures[1] = true;
			std::cin >> direction;
			if (!(direction == "up" || direction == "down" || direction == "left" || direction == "right")) inputFailures[2] = true;
			std::cin >> shipType;
			if (!(shipType == "b" || shipType == "c" || shipType == "d")) inputFailures[3] = true;

			//Clear std::cin and display errors
			if (inputFailures[0] || inputFailures[1] || inputFailures[2] || inputFailures[3])
			{
				std::cout << "ERROR(S): ";
				if (inputFailures[0] == true)std::cout << "Invalid x; ";
				if (inputFailures[1] == true)std::cout << "Invalid y; ";
				if (inputFailures[2] == true)std::cout << "Invalid direction; ";
				if (inputFailures[3] == true)std::cout << "Invalid ship type; ";
				std::cout << "\n";

				for (int i = 0; i < 4; i++)inputFailures[i] = false;	//Reset flags


				std::cin.clear();
				std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
				continue;	//Force new input
			}

		}//player placement input
		else
		{
			x = rand() % 11;
			y = rand() % 11;
			int directionChoice = rand() % 3;
			if (directionChoice == 0)direction = "up";
			if (directionChoice == 1)direction = "down";
			if (directionChoice == 2)direction = "left";
			if (directionChoice == 3)direction = "right";
			shipType = 98 + rand() % 3;	//haha magic numbers

		}
		if (shipType == "b" && battleshipsToPlace <= 0) { std::cout << "ERROR: you have run out of this ship type\n"; continue; }
		if (shipType == "c" && cruisersToPlace <= 0) { std::cout << "ERROR: you have run out of this ship type\n"; continue; }
		if (shipType == "d" && destroyersToPlace <= 0) { std::cout << "ERROR: you have run out of this ship type\n"; continue; }



		std::string errorMessage = currentPlayer->placeShip(x, y, direction, shipType); //Run placement function and get its error message

		if (errorMessage == "Ship placed!\n") //Reduce number of used ship if there's no error
		{
			if (shipType == "b")battleshipsToPlace--;
			if (shipType == "c")cruisersToPlace--;
			if (shipType == "d")destroyersToPlace--;
		}

		std::cout << errorMessage;

	} //Ship placement loop 
	clearScreen(40);
}//Ship placement phase


// Multiplayer game loop for Player 1 (Server) and Player 2 (Client)
void StartGameMultiplayer(Player& p1, Player& p2, bool host)
{
	int x, y;
	bool currentlyPlayer1 = true;  // This variable keeps track of whose turn it is
	bool hit = false;
	clearScreen(30);
	while (p1.health > 0 && p2.health > 0) { // Main game loop
		clearScreen(21);  // Clear the screen for the next round
		// Turn logic for Player 1 (server/host)
		if (currentlyPlayer1 && host) {
			p1.DisplayFields();  // Display Player 1's fields
			std::cout << "Player 1's turn!\n";

			// Player 1 (server) chooses attack coordinates
			std::cout << "Enter attack coordinates (x y): ";
			bool error = false;
			do
			{
				error = false;
				if (!(std::cin >> x && x >= 0 && x <= 9)) //Sanitize input
				{
					std::cout << "Invalid coordinates, try again\n";
					std::cin.clear();
					std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
					error = true;
				}
				if (!(std::cin >> y && y >= 0 && y <= 9)) //Sanitize input
				{
					std::cout << "Invalid coordinates, try again\n";
					std::cin.clear();
					std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
					error = true;
				}
			} while (error);

			// Send the chosen coordinates to Player 2 (client)
			sendCoordinates(x, y);

			// Process the result of Player 1's attack on Player 2
			if (p2.fieldShips[x][y] == '#') {
				p2.health--;
				std::cout << "Player 1 hits Player 2's ship!\n";
				p1.fieldEnemy[x][y] = '*';  // Mark hit on Player 1's enemy field
				p2.fieldShips[x][y] = '*';  // Mark hit on Player 2's ships
				hit = true;
			}
			else {
				p1.fieldEnemy[x][y] = '.';  // Mark miss on Player 1's enemy field
				p2.fieldShips[x][y] = '.';  // Mark miss on Player 2's ships
				hit = false;
			}

			// Turn logic for Player 2 (client)
		}
		else if (!currentlyPlayer1 && !host) {
			p2.DisplayFields();  // Display Player 2's fields
			std::cout << "Player 2's turn!\n";

			// Player 2 (client) chooses attack coordinates
			std::cout << "Enter attack coordinates (x y): ";
			bool error = false;
			do
			{
				error = false;
				if (!(std::cin >> x && x >= 0 && x <= 9)) //Sanitize input
				{
					std::cout << "Invalid coordinates, try again\n";
					std::cin.clear();
					std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
					error = true;
				}
				if (!(std::cin >> y && y >= 0 && y <= 9)) //Sanitize input
				{
					std::cout << "Invalid coordinates, try again\n";
					std::cin.clear();
					std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
					error = true;
				}
			} while (error);

			// Send the chosen coordinates to Player 1 (server)
			sendCoordinates(x, y);

			// Process the result of Player 2's attack on Player 1
			if (p1.fieldShips[x][y] == '#') {
				p1.health--;
				std::cout << "Player 2 hits Player 1's ship!\n";
				p2.fieldEnemy[x][y] = '*';  // Mark hit on Player 2's enemy field
				p1.fieldShips[x][y] = '*';  // Mark hit on Player 1's ships
				hit = true;
			}
			else {
				p2.fieldEnemy[x][y] = '.';  // Mark miss on Player 2's enemy field
				p1.fieldShips[x][y] = '.';  // Mark miss on Player 1's ships
				hit = false;
			}
		}

		// Now, the player who received the attack should process it
		// Player 1 receives the attack from Player 2
		if (!currentlyPlayer1 && host) {
			std::cout << "Player 2's turn, please wait\n";
			receiveCoordinates(x, y);

			// Process Player 2's attack on Player 1
			if (p1.fieldShips[x][y] == '#') {
				p1.health--;
				std::cout << "Player 2 hits Player 1's ship!\n";
				p2.fieldEnemy[x][y] = '*';  // Mark hit on Player 2's enemy field
				p1.fieldShips[x][y] = '*';  // Mark hit on Player 1's ships
				hit = true;
			}
			else {
				p2.fieldEnemy[x][y] = '.';  // Mark miss on Player 2's enemy field
				p1.fieldShips[x][y] = '.';  // Mark miss on Player 1's ships
				hit = false;
			}

			// Player 2 receives the attack from Player 1
		}
		else if (currentlyPlayer1 && !host) {
			std::cout << "Player 1's turn, please wait\n";
			receiveCoordinates(x, y);

			// Process Player 1's attack on Player 2
			if (p2.fieldShips[x][y] == '#') {
				p2.health--;
				std::cout << "Player 1 hits Player 2's ship!\n";
				p1.fieldEnemy[x][y] = '*';  // Mark hit on Player 1's enemy field
				p2.fieldShips[x][y] = '*';  // Mark hit on Player 2's ships
				hit = true;
			}
			else {
				p1.fieldEnemy[x][y] = '.';  // Mark miss on Player 1's enemy field
				p2.fieldShips[x][y] = '.';  // Mark miss on Player 2's ships
				hit = false;
			}
		}

		// Exchange updated game fields between players after each attack
		if (host) {
			sendPlayer(p1);  // Host sends Player 1's updated fields to Player 2
			p2 = receivePlayer();  // Host receives Player 2's updated fields
		}
		else {
			sendPlayer(p2);  // Client sends Player 2's updated fields to Player 1
			p1 = receivePlayer();  // Client receives Player 1's updated fields
		}

		// Switch turns only if there was no hit
		if (!hit) {
			currentlyPlayer1 = !currentlyPlayer1;
		}


	}

	// Game Over logic
	clearScreen(8);
	std::cout << "\tGAME OVER\n";
	if (p1.health > p2.health) {
		std::cout << "\tPlayer 1 wins!\n";
	}
	else {
		std::cout << "\tPlayer 2 wins!\n";
	}
	std::cout << "\n\n\n\n";
}