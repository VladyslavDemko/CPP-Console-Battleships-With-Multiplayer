#include "AI.h"

void AiEasy(int& x, int& y)
{
	x = rand() % 11;
	y = rand() % 11;
}

bool numWithinRange(int num, int limit) {
	if (num > 0 && num < limit) return true;
	else return false;
}

std::string AIDifficultyMenu()
{
	std::string input;
	std::cout << "Choose difficulty level (easy,hard)\n";
	while (true)	//:)
	{
		std::cin >> input;
		if (input == "easy" || input == "hard")break;
		else
		{
			std::cout << "Invalid difficulty, try again\n";
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		}
	}
	return input;
}
void AiHard(int& x, int& y, int& planCounter, int* lastHitShip, Player& myself)
{

	x = lastHitShip[0];	//Take coordinates of last hit ship out of the array
	y = lastHitShip[1];


	if (lastHitShip[0] == -1)	//There's no hit ship, execute normal strategy
	{
		do
		{
			switch (planCounter)
			{
			case 0: { x = 0; y = 0; break; }
			case 1: { x = 9; y = 0; break; }
			case 2: { x = 0; y = 9; break; }
			case 3: { x = 9; y = 9; break; }//Check corners

			case 4: { x = 1; y = 1; break; }//Continue towards middle
			case 5: { x = 8; y = 1; break; }
			case 6: { x = 8; y = 8; break; }
			case 7: { x = 1; y = 8; break; }
				  //Check middle
			case 8: { x = 4; y = 4; break; }
			case 9: { x = 3; y = 3; break; }
			case 10: { x = 5; y = 3; break; }
			case 11: { x = 5; y = 5; break; }
			case 12: { x = 3; y = 5; break; }
			case 13: { x = 6; y = 4; break; }
			case 14: { x = 4; y = 6; break; }


			case 15: { x = 2; y = 2; break; }//Draw more of the X
			case 16: { x = 7; y = 2; break; }
			case 17: { x = 7; y = 7; break; }
			case 18: { x = 2; y = 7; break; }//Drawn an X
				   //Start connecting the X shape
			case 19: { x = 9; y = 7; break; }
			case 20: { x = 7; y = 9; break; }
				   //
			case 21: { x = 0; y = 7; break; }
			case 22: { x = 2; y = 9; break; }
				   //
			case 23: { x = 0; y = 2; break; }
			case 24: { x = 2; y = 0; break; }
				   //
			case 25: { x = 7; y = 0; break; }
			case 26: { x = 9; y = 2; break; }


			default: { x = rand() % 11; y = rand() % 11; }//We have no plan, spray and pray
			}
			planCounter++;
		} while (!(myself.fieldEnemy[x][y] != '.' && myself.fieldEnemy[x][y] != '*'));
	}
	else	//Engage shark behavior
	{
		//The AI circles around last hit ship tile to find the rest of it
		if (numWithinRange(y + 1, 10) && myself.fieldEnemy[x][y + 1] != '.' && myself.fieldEnemy[x][y + 1] != '*') {
			y += 1;
		}
		else if (numWithinRange(x - 1, 10) && myself.fieldEnemy[x - 1][y] != '.' && myself.fieldEnemy[x - 1][y] != '*') {
			x -= 1;
		}
		else if (numWithinRange(y - 1, 10) && myself.fieldEnemy[x][y - 1] != '.' && myself.fieldEnemy[x][y - 1] != '*') {
			y -= 1;
		}
		else if (numWithinRange(x + 1, 10) && myself.fieldEnemy[x + 1][y] != '.' && myself.fieldEnemy[x + 1][y] != '*') {
			x += 1;
		}
		else lastHitShip[0] = -1;	//Circled the whole tile, find new target	
		//	|x-1 y-1|x-1 y|x-1	y+1|
		//	|x	 y-1|x	 y|x	y+1|
		//	|x+1 y-1|x+1 y|x+1	y-1|
	}
}