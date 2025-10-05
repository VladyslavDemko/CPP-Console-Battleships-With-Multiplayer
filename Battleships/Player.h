#pragma once
#include <iostream>
#include <string>
class Player
{
public:
	std::string name;
	int  health;
	char fieldShips[10][10];
	char fieldEnemy[10][10];


	Player()
	{
		health = 16;	//Count of ship cells
		for (int c = 0; c < 10; c++)
			for (int r = 0; r < 10; r++)
			{
				fieldShips[c][r] = '!';
				fieldEnemy[c][r] = '!';
			}

	}//Default Constructor


	void DisplayFields()
	{

		std::cout << " 0123456789\t\t 0123456789\n";	//Header
		for (int c = 0; c < 10; c++)
		{
			//Field 1
			for (int r = -1; r < 10; r++)
			{
				if (r < 0) std::cout << c;
				else std::cout << fieldShips[c][r];
			}
			std::cout << "\t\t";
			//Field 2
			for (int r = -1; r < 10; r++)
			{
				if (r < 0)std::cout << c;
				else std::cout << fieldEnemy[c][r];
			}
			std::cout << "\n";
		}

	}//DisplayFields();

	std::string placeShip(int x, int y, std::string direction, std::string shipType)
	{
		//Inverted conditions are used here to avoid nesting
		if ((x > 9 || x < 0) || (y > 9 || y < 0)) return "ERROR: Invalid coordinates\n"; //Check if x,y are within range of the field

		if (fieldShips[x][y] == '#')	//Check target cell, the other rule is disabled due to implementation difficulties
		{
			return "ERROR: Intersecting with a ship\n";
		}



		//Begin placing


		char editedCells[10][10];	//temp field, which is a copy of the player field
		for (int c = 0; c < 10; c++)
			for (int r = 0; r < 10; r++)
			{
				editedCells[c][r] = fieldShips[c][r];
			}

		int tilesLeft;
		int modifierX = 0, modifierY = 0;
		if (shipType == "b")tilesLeft = 4;
		if (shipType == "c")tilesLeft = 3;
		if (shipType == "d")tilesLeft = 2;

		editedCells[x][y] = '#';	//First tile of the ship
		tilesLeft--;

		//We adjust our position using following modifiers to move along cardinal directions
		if (direction == "up") modifierX = -1;
		if (direction == "right") modifierY = 1;
		if (direction == "down") modifierX = 1;
		if (direction == "left") modifierY = -1;

		while (tilesLeft > 0)	//Placing ship tiles
		{
			x += modifierX; y += modifierY;//The movement itself
			if ((x > 9 || x < 0) || (y > 9 || y < 0))
			{

				return "ERROR: Invalid coordinates\n";
			}
			if (fieldShips[x][y] == '#')
			{

				return "ERROR: Intersecting with a ship\n";
			}
			editedCells[x][y] = '#';
			tilesLeft--;
		}

		//Write temp field to player field
		for (int c = 0; c < 10; c++)
			for (int r = 0; r < 10; r++)
			{
				fieldShips[c][r] = editedCells[c][r];
			}
		return "Ship placed!\n";

	}//placeShip();

};//Player Class
