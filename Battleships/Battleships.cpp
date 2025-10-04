// Battleships.cpp : Definiert den Einstiegspunkt für die Konsolenanwendung.
//
#pragma once
#include "stdafx.h"
#include <iostream>
#include <string>
#include <random>
#include <ctime>
#include <conio.h>
#include <winsock2.h>
#pragma comment(lib, "ws2_32.lib")  // Link against Winsock library
using namespace std;
using namespace Multiplayer;
#undef max

class Player 
{     
  public:
	string name;
	int  health;
	char fieldShips[10][10];
    char fieldEnemy[10][10];


    Player() 
	{
		health=16;	//Count of ship cells
      for (int c=0;c<10;c++)
		for(int r=0;r<10;r++)
    {
		fieldShips[c][r]='!';
		fieldEnemy[c][r]='!';
    }

	}//Default Constructor


	void DisplayFields()
	{

	cout<<" 0123456789\t\t 0123456789\n";	//Header
		for (int c=0;c<10;c++)
		{
			//Field 1
			for (int r=-1;r<10;r++)
			{
				if (r<0) cout<<c;
				else cout<<fieldShips[c][r];
			}
			cout<<"\t\t";
			//Field 2
			for (int r=-1;r<10;r++)
			{
				if (r<0)cout<<c;
				else cout<<fieldEnemy[c][r];
			}
			cout<<"\n";
		}

	}//DisplayFields();


string placeShip(int x,int y,string direction,string shipType)
{
	//Inverted conditions are used here to avoid nesting
	if ((x>9 ||x<0) ||(y>9||y<0)) return "ERROR: Invalid coordinates\n"; //Check if x,y are within range of the field
	
	if (fieldShips[x][y]=='#')	//Check target cell, the other rule is disabled due to implementation difficulties
		{
			return "ERROR: Intersecting with a ship\n";
		}
	
	

	//Begin placing

	
	char editedCells[10][10];	//temp field, which is a copy of the player field
	for (int c=0;c<10;c++)
		for(int r=0;r<10;r++)
    {
		editedCells[c][r]=fieldShips[c][r];
    }

	int tilesLeft;
	int modifierX=0, modifierY=0;
	if (shipType=="b")tilesLeft=4;
	if (shipType=="c")tilesLeft=3;
	if (shipType=="d")tilesLeft=2;

	editedCells[x][y]='#';	//First tile of the ship
	tilesLeft--;
	
	//We adjust our position using following modifiers to move along cardinal directions
	if (direction=="up") modifierX=-1;
	if (direction=="right") modifierY=1;
	if (direction=="down") modifierX=1;
	if (direction=="left") modifierY=-1;

	while (tilesLeft>0)	//Placing ship tiles
	{
	x+=modifierX;y+=modifierY;//The movement itself
	if ((x>9 ||x<0) ||(y>9||y<0))
		{

			return "ERROR: Invalid coordinates\n";
		}
	if (fieldShips[x][y]=='#')
		{
			
			return "ERROR: Intersecting with a ship\n";
		}
	editedCells[x][y]='#';
	tilesLeft--;
	}

	//Write temp field to player field
	for (int c=0;c<10;c++)
		for(int r=0;r<10;r++)
    {
		fieldShips[c][r]=editedCells[c][r];
    }
	return "Ship placed!\n";
	
}//placeShip();

};//Player Class



void clearScreen(int lines)
{
	string str;
	for (int i=0;i<lines;i++)str+="\n";
	cout<<str;
}



void StartGame(Player &p1, Player &p2)
{
	
	int x,y;
	bool currentlyPlayer1=true;
	bool hit=false;
	while (p1.health>0 && p2.health>0)//Game Loop
	{
		cout<<"Press any key to continue\n";
		_getch();

		if (currentlyPlayer1)
		{
			p1.DisplayFields();
			cout << "Player 1's turn!\n";
		}
		else cout<<"Player 2's turn!\n";
		cout<<"Input target coordinates in format (column row)\n";
	
	if (!(cin>>x && x>=0 && x<=9)) //If input for X is out of bounds
				{
				cout<<"Invalid coordinates, try again\n";
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				continue;
				}
				if (!(cin>>y && y>=0 && y<=9)) //If input for Y is out of bounds
				{
				cout<<"Invalid coordinates, try again\n";
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				continue;
				}


		if (currentlyPlayer1)	//P1 turn
		{
			if (p2.fieldShips[x][y]=='#')	//Hit?
				{
					p2.health--;
					cout<<"Hit enemy ship\n";//Debug
					p1.fieldEnemy[x][y]='*';	//Mark hit on own enemy field
					p2.fieldShips[x][y]='*';	//Mark hit on enemy ships field
					hit=true;
				}
			else	//Miss
			{
				if (p1.fieldEnemy[x][y]=='*');	//If we target a sunk ship again, don't overwrite it
				else p1.fieldEnemy[x][y]='.';	//Mark miss on own enemy field
				if (p2.fieldShips[x][y]=='*');	//If we target a sunk ship again, don't overwrite it
				else p2.fieldShips[x][y]='.';
				hit =false;
			}
			
			

		}
		else	//P2 turn
		{
			if (p1.fieldShips[x][y]=='#')	//Hit?
				{
					p1.health--;
					cout<<"Hit enemy ship\n";//Debug
					p2.fieldEnemy[x][y]='*';	//Mark hit on enemy field
					p1.fieldShips[x][y]='*';	//Mark hit on own field
					hit =true;
				}
			else	//Miss
			{
				if (!p2.fieldEnemy[x][y]=='*');	//If we target a sunk ship again, don't overwrite it
				else p2.fieldEnemy[x][y]='.';	//Mark miss on enemy field
				if (p1.fieldShips[x][y]=='*');	//If we target a sunk ship again, don't overwrite it
				else p1.fieldShips[x][y]='.';
				hit =false;
			}
		}//P2 turn

		//Turn switching
		if (!hit) 
			if (currentlyPlayer1 ) currentlyPlayer1=false;
			else currentlyPlayer1=true;
		clearScreen(40);
	}//Game Loop
	
	
	
	
	//GAME OVER
	clearScreen(8);
	cout<<"\tGAME OVER\n";
	if (p1.health>p2.health) cout<<"\tPlayer 1 wins!\n";
	else cout<<"\tPlayer 2 wins!\n";
	cout<<"\n\n\n\n";

}


void AiEasy(int &x,int &y)
{
	x = rand()%11;
	y = rand()%11;
}

bool numWithinRange(int num, int limit) {
    if (num>0 && num<limit) return true;
	else return false;
}

void AiHard(int&x,int&y,int& planCounter,int* lastHitShip,Player& myself)
{

	 x=lastHitShip[0];	//Take coordinates of last hit ship out of the array
	 y=lastHitShip[1];
	
	
	if (lastHitShip[0]==-1)	//There's no hit ship, execute normal strategy
	{
		do
		{
		switch (planCounter)
		{
		case 0:{x=0;y=0;break;}
		case 1:{x=9;y=0;break;}
		case 2:{x=0;y=9;break;}
		case 3:{x=9;y=9;break;}//Check corners

		case 4:{x=1;y=1;break;}//Continue towards middle
		case 5:{x=8;y=1;break;}
		case 6:{x=8;y=8;break;}
		case 7:{x=1;y=8;break;}
		//Check middle
		case 8:{x=4;y=4;break;}
		case 9:{x=3;y=3;break;}
		case 10:{x=5;y=3;break;}
		case 11:{x=5;y=5;break;}
		case 12:{x=3;y=5;break;}
		case 13:{x=6;y=4;break;}
		case 14:{x=4;y=6;break;}


		case 15:{x=2;y=2;break;}//Draw more of the X
		case 16:{x=7;y=2;break;}
		case 17:{x=7;y=7;break;}
		case 18:{x=2;y=7;break;}//Drawn an X
		//Start connecting the X shape
		case 19:{x=9;y=7;break;}
		case 20:{x=7;y=9;break;}
				//
		case 21:{x=0;y=7;break;}
		case 22:{x=2;y=9;break;}
				//
		case 23:{x=0;y=2;break;}
		case 24:{x=2;y=0;break;}
				//
		case 25:{x=7;y=0;break;}
		case 26:{x=9;y=2;break;}


		default:{x = rand()%11;y = rand()%11;}//We have no plan, spray and pray
		}
		planCounter++;
		} while (!(myself.fieldEnemy[x][y] != '.' && myself.fieldEnemy[x][y] != '*'));
	}
	else	//Engage shark behavior
	{
//The AI circles around last hit ship tile to find the rest of it
//Could be improved by determining the direction of ship using locations of 2 previously hit tiles
//Will probably require rewrite of this already complicated code, is it worth it?
if (numWithinRange(y+1, 10) && myself.fieldEnemy[x][y+1] != '.' && myself.fieldEnemy[x][y+1] != '*') {
    y += 1;
}
else if (numWithinRange(x-1, 10) && myself.fieldEnemy[x-1][y] != '.' && myself.fieldEnemy[x-1][y] != '*') {
    x -= 1;
}
else if (numWithinRange(y-1, 10) && myself.fieldEnemy[x][y-1] != '.' && myself.fieldEnemy[x][y-1] != '*') {
    y -= 1;
}
else if (numWithinRange(x+1, 10) && myself.fieldEnemy[x+1][y] != '.' && myself.fieldEnemy[x+1][y] != '*') {
    x += 1;
}
else lastHitShip[0]=-1;	//Circled the whole tile, find new target	
	//	|x-1 y-1|x-1 y|x-1	y+1|
	//	|x	 y-1|x	 y|x	y+1|
	//	|x+1 y-1|x+1 y|x+1	y-1|
	}
}

void StartGameVsAi(Player &p1, Player &p2)
{
	
	int x,y;
	bool currentlyPlayer1=true;
	bool hit=false;
	//Ai specific vars
	string input;
	int planCounter=0;
	int lastHitShip[2]={-1,-1};
	cout <<"Choose difficulty level (easy,hard)\n";
	while (true)	//:)
	{
	cin>>input;
	if (input == "easy" || input == "hard")break;
	else
	{
		cout<<"Invalid difficulty, try again\n";
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}
	}
	while (p1.health>0 && p2.health>0)//Game Loop
	{




		if (currentlyPlayer1)	p1.DisplayFields();
		else p2.DisplayFields();
		
		if (currentlyPlayer1)
			{
				cout<<"Player 1's turn!\n";
				cout<<"Input target coordinates in format (column row)\n";
				if (!(cin>>x && x>=0 && x<=9)) //Sanitize input
				{
				cout<<"Invalid coordinates, try again\n";
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				continue;
				}
				if (!(cin>>y && y>=0 && y<=9)) //Sanitize input
				{
				cout<<"Invalid coordinates, try again\n";
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				continue;
				}
				
			}
		else
		{
		cout<<"Player 2's turn!\n";
		if (input=="easy") AiEasy(x,y);
		if (input=="hard") AiHard(x,y,planCounter,lastHitShip,p2);
		

		//RUN AI SCRIPTS HERE
		}
		
	



		if (currentlyPlayer1)	//P1 turn
		{
			if (p2.fieldShips[x][y]=='#')	//Hit?
				{
					p2.health--;
					cout<<"Hit enemy ship\n";//Debug
					p1.fieldEnemy[x][y]='*';	//Mark hit on own enemy field
					p2.fieldShips[x][y]='*';	//Mark hit on enemy ships field
					hit=true;

				}
			else	//Miss
			{
				
				if (p1.fieldEnemy[x][y]=='*');
				else p1.fieldEnemy[x][y]='.';	//Mark miss on own enemy field
				if (p2.fieldShips[x][y]=='*');
				else p2.fieldShips[x][y]='.';
				hit =false;
			}
			
			

		}
		else	//P2 (Ai turn)
		{
			if (p1.fieldShips[x][y]=='#')	//Hit?
				{
					p1.health--;
					cout<<"Hit enemy ship\n";//Debug
					p2.fieldEnemy[x][y]='*';	//Mark hit on enemy field
					p1.fieldShips[x][y]='*';	//Mark hit on own field
					hit =true;
					lastHitShip[0]=x;
					lastHitShip[1]=y;
				}
			else	//Miss
			{
				if (p2.fieldEnemy[x][y]=='*');
				else p2.fieldEnemy[x][y]='.';	//Mark miss on enemy field
				if (p1.fieldShips[x][y]=='*');
				else p1.fieldShips[x][y]='.';
				hit =false;
			}
		}//P2 turn

		//Turn switching
		if (!hit) 
			if (currentlyPlayer1 ) currentlyPlayer1=false;
			else currentlyPlayer1=true;
		//Turn switching
		clearScreen(21);
	}//Game Loop
	
	
	
	
	//GAME OVER
	clearScreen(8);
	cout<<"\tGAME OVER\n";
	if (p1.health>p2.health) cout<<"\tPlayer 1 wins!\n";
	else cout<<"\tPlayer 2 wins!\n";
	cout<<"\n\n\n\n";

}


void shipPlacementPhase(Player *currentPlayer,bool random=false)
{
	int x,y;

	int battleshipsToPlace=1;
	int cruisersToPlace=2;
	int destroyersToPlace=3;

	string direction,shipType;
	while (battleshipsToPlace>0 || cruisersToPlace>0 || destroyersToPlace>0)
	{
	clearScreen(8);
	currentPlayer->DisplayFields();
	cout<<currentPlayer->name<<"\n";
	cout<<"Place your ships one at a time using following structure: (x y direction first letter of ship type)\n";
	cout<<"Directions: up,down,left,right\n";
	cout<<"Ship types: (b)attleship(4 tiles), (c)ruiser(3 tiles), (d)estroyer(2 tiles)\n";

	//Ships left to place print
	cout<<"Ships left to place: Battleship "<<battleshipsToPlace<<" "<<"Cruisers "<<cruisersToPlace<<" "<<"Destroyers "<<destroyersToPlace<<"\n";

	bool inputFailures[4];
	for (int i=0;i<4;i++)inputFailures[i]=false;
	//cin.ignore(numeric_limits<streamsize>::max(), '\n');
	//cin.clear();
	if (!random)	//normal and random placement
	{
	//Taking in and checking input
	cin>>x;
	if (!(x>=0 && x<=9))inputFailures[0]=true;
	cin>>y;
	if (!(y>=0 && y<=9))inputFailures[1]=true;
	cin>>direction;
	if (!(direction == "up" || direction =="down" || direction == "left" || direction == "right")) inputFailures[2]=true;
	cin>>shipType;
	if (!(shipType == "b" || shipType == "c" || shipType == "d")) inputFailures[3]=true;

	//Clear cin and display errors
	if (inputFailures[0]||inputFailures[1]||inputFailures[2]||inputFailures[3])
	{
	cout <<"ERROR(S): ";
	if (inputFailures[0]==true)cout<<"Invalid x; ";
	if (inputFailures[1]==true)cout<<"Invalid y; ";
	if (inputFailures[2]==true)cout<<"Invalid direction; ";
	if (inputFailures[3]==true)cout<<"Invalid ship type; ";
	cout<<"\n";

	for (int i=0;i<4;i++)inputFailures[i]=false;	//Reset flags


	cin.clear();
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	continue;	//Force new input
	}

	}//player placement input
	else
	{
	x = rand()%11;
	y = rand()%11;
	int directionChoice=rand()%3;
	if (directionChoice==0)direction="up";
	if (directionChoice==1)direction="down";
	if (directionChoice==2)direction="left";
	if (directionChoice==3)direction="right";
	shipType=98+rand()%3;	//haha magic numbers

	}
	if (shipType=="b"&&battleshipsToPlace<=0){cout<<"ERROR: you have run out of this ship type\n";continue;}
	if (shipType=="c"&&cruisersToPlace<=0){cout<<"ERROR: you have run out of this ship type\n";continue;}
	if (shipType=="d"&&destroyersToPlace<=0){cout<<"ERROR: you have run out of this ship type\n";continue;}


	
	string errorMessage=currentPlayer->placeShip(x,y,direction,shipType); //Run placement function and get its error message
	
	if (errorMessage=="Ship placed!\n") //Reduce number of used ship if there's no error
	{
	if (shipType=="b")battleshipsToPlace--;
	if (shipType=="c")cruisersToPlace--;
	if (shipType=="d")destroyersToPlace--;
	}
	
	cout<< errorMessage; 

	} //Ship placement loop 
}//Ship placement phase

namespace Multiplayer
{
void serializePlayer(const Player& player, std::vector<char>& buffer);
Player deserializePlayer(const char* buffer, size_t size);
SOCKET server_socket, client_socket;

// Function to start the server (Player 1 acts as the server)
int startServer() {
    WSADATA wsa;
    struct sockaddr_in server, client;

    // Initialize Winsock
    std::cout << "Initializing Winsock..." << std::endl;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        std::cerr << "Failed to initialize. Error Code: " << WSAGetLastError() << std::endl;
        return 1;
    }

    // Create a socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == INVALID_SOCKET) {
        std::cerr << "Could not create socket. Error Code: " << WSAGetLastError() << std::endl;
        return 1;
    }

    // Prepare the sockaddr_in structure
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8888);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server, sizeof(server)) == SOCKET_ERROR) {
        std::cerr << "Bind failed. Error Code: " << WSAGetLastError() << std::endl;
        return 1;
    }

    // Listen for incoming connections
    listen(server_socket, 1); // We only need one connection (Player 2)
    
    std::cout << "Waiting for Player 2 to connect..." << std::endl;

    // Accept the incoming connection from Player 2
    int client_size = sizeof(struct sockaddr_in);
    client_socket = accept(server_socket, (struct sockaddr *)&client, &client_size);
    if (client_socket == INVALID_SOCKET) {
        std::cerr << "Accept failed. Error Code: " << WSAGetLastError() << std::endl;
        return 1;
    }

    std::cout << "Player 2 connected!" << std::endl;

    return 0;
}

// Function to connect to the server (Player 2 connects to Player 1)
int connectServer(const char* ip = "127.0.0.1")
{
    WSADATA wsa;
    struct sockaddr_in server;

    // Initialize Winsock
    std::cout << "Initializing Winsock..." << std::endl;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        std::cerr << "Failed to initialize. Error Code: " << WSAGetLastError() << std::endl;
        return 1;
    }

    // Create a socket
    if ((client_socket = socket(AF_INET, SOCK_STREAM, 0)) == INVALID_SOCKET) {
        std::cerr << "Could not create socket. Error Code: " << WSAGetLastError() << std::endl;
        return 1;
    }

    // Specify the server address and port
    server.sin_addr.s_addr = inet_addr(ip);  // Server's IP address
    server.sin_family = AF_INET;
    server.sin_port = htons(8888);

    // Connect to the server
    if (connect(client_socket, (struct sockaddr *)&server, sizeof(server)) < 0) {
        std::cerr << "Connection failed. Error Code: " << WSAGetLastError() << std::endl;
        return 1;
    }

    std::cout << "Connected to Player 1!" << std::endl;

    return 0;
}
void sendPlayer(const Player& player) {
    // Create a buffer to hold serialized data
    std::vector<char> buffer;

    // Serialize the player object into the buffer
    serializePlayer(player, buffer);

    // Send the serialized data over the socket
    send(client_socket, buffer.data(), buffer.size(), 0);
}

Player receivePlayer() {
    // Assume we know the size of the incoming buffer
    char buffer[2048]; // You may need to adjust this based on actual size

    // Receive data from the socket
    int recv_size = recv(client_socket, buffer, sizeof(buffer), 0);
    if (recv_size == SOCKET_ERROR) {
        std::cerr << "Receive failed. Error: " << WSAGetLastError() << std::endl;
        return Player(); // Return empty player on error
    }

    // Deserialize the data back into a Player object
    Player player = deserializePlayer(buffer, recv_size);
    return player;
}
void sendCoordinates(int x, int y) {
    // Create a buffer to hold the two integers

    int coordinates[2] = {x, y};

    // Send the integers as a byte array
    send(client_socket, (char*)coordinates, sizeof(coordinates), 0);
}
// Serialize function to convert Player object to a byte buffer
void serializePlayer(const Player& player, std::vector<char>& buffer) {
    // Serialize the player's name (length + characters)
    int nameLength = player.name.size();
    buffer.insert(buffer.end(), (char*)&nameLength, (char*)&nameLength + sizeof(int)); // Add the length of the name
    buffer.insert(buffer.end(), player.name.begin(), player.name.end()); // Add the characters of the name

    // Serialize health
    buffer.insert(buffer.end(), (char*)&player.health, (char*)&player.health + sizeof(int)); // Add health

    // Serialize fieldShips
    buffer.insert(buffer.end(), &player.fieldShips[0][0], &player.fieldShips[0][0] + sizeof(player.fieldShips));

    // Serialize fieldEnemy
    buffer.insert(buffer.end(), &player.fieldEnemy[0][0], &player.fieldEnemy[0][0] + sizeof(player.fieldEnemy));
}

// Deserialize function to convert a byte buffer back to a Player object
Player deserializePlayer(const char* buffer, size_t size) {
    Player player;
    size_t offset = 0;

    // Deserialize the player's name length
    int nameLength;
    memcpy(&nameLength, buffer + offset, sizeof(int));
    offset += sizeof(int);

    // Deserialize the player's name
    player.name = std::string(buffer + offset, nameLength);
    offset += nameLength;

    // Deserialize health
    memcpy(&player.health, buffer + offset, sizeof(int));
    offset += sizeof(int);

    // Deserialize fieldShips
    memcpy(&player.fieldShips, buffer + offset, sizeof(player.fieldShips));
    offset += sizeof(player.fieldShips);

    // Deserialize fieldEnemy
    memcpy(&player.fieldEnemy, buffer + offset, sizeof(player.fieldEnemy));

    return player;
}
void receiveCoordinates(int &x, int &y) {
    // Create a buffer to receive the two integers
    int coordinates[2];

    // Receive the data from the client
    int recv_size = recv(client_socket, (char*)coordinates, sizeof(coordinates), 0);
    if (recv_size == SOCKET_ERROR) {
        std::cerr << "Receive failed. Error: " << WSAGetLastError() << std::endl;
        return;
    }

    // Unpack the received coordinates into x and y
    x = coordinates[0];
    y = coordinates[1];

    std::cout << "Received coordinates: x = " << x << ", y = " << y << std::endl;
}
// Multiplayer game loop for Player 1 (Server) and Player 2 (Client)
void StartGameMultiplayer(Player &p1, Player &p2,bool host)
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
            cout << "Player 1's turn!\n";

            // Player 1 (server) chooses attack coordinates
            cout << "Enter attack coordinates (x y): ";
			bool error=false;
			do
			{
				error=false;
            if (!(cin>>x && x>=0 && x<=9)) //Sanitize input
				{
				cout<<"Invalid coordinates, try again\n";
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				error=true;
				}
				if (!(cin>>y && y>=0 && y<=9)) //Sanitize input
				{
				cout<<"Invalid coordinates, try again\n";
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				error=true;
				}
			}while(error);

            // Send the chosen coordinates to Player 2 (client)
            sendCoordinates(x, y);

            // Process the result of Player 1's attack on Player 2
            if (p2.fieldShips[x][y] == '#') {
                p2.health--;
                cout << "Player 1 hits Player 2's ship!\n";
                p1.fieldEnemy[x][y] = '*';  // Mark hit on Player 1's enemy field
                p2.fieldShips[x][y] = '*';  // Mark hit on Player 2's ships
                hit = true;
            } else {
                p1.fieldEnemy[x][y] = '.';  // Mark miss on Player 1's enemy field
                p2.fieldShips[x][y] = '.';  // Mark miss on Player 2's ships
                hit = false;
            }

        // Turn logic for Player 2 (client)
        } else if (!currentlyPlayer1 && !host) {
            p2.DisplayFields();  // Display Player 2's fields
            cout << "Player 2's turn!\n";

            // Player 2 (client) chooses attack coordinates
            cout << "Enter attack coordinates (x y): ";
            			bool error=false;
			do
			{
				error=false;
            if (!(cin>>x && x>=0 && x<=9)) //Sanitize input
				{
				cout<<"Invalid coordinates, try again\n";
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				error=true;
				}
				if (!(cin>>y && y>=0 && y<=9)) //Sanitize input
				{
				cout<<"Invalid coordinates, try again\n";
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				error=true;
				}
			}while(error);

            // Send the chosen coordinates to Player 1 (server)
            sendCoordinates(x, y);

            // Process the result of Player 2's attack on Player 1
            if (p1.fieldShips[x][y] == '#') {
                p1.health--;
                cout << "Player 2 hits Player 1's ship!\n";
                p2.fieldEnemy[x][y] = '*';  // Mark hit on Player 2's enemy field
                p1.fieldShips[x][y] = '*';  // Mark hit on Player 1's ships
                hit = true;
            } else {
                p2.fieldEnemy[x][y] = '.';  // Mark miss on Player 2's enemy field
                p1.fieldShips[x][y] = '.';  // Mark miss on Player 1's ships
                hit = false;
            }
        }

        // Now, the player who received the attack should process it
        // Player 1 receives the attack from Player 2
        if (!currentlyPlayer1 && host) {
			cout<<"Player 2's turn, please wait\n";
            receiveCoordinates(x, y);

            // Process Player 2's attack on Player 1
            if (p1.fieldShips[x][y] == '#') {
                p1.health--;
                cout << "Player 2 hits Player 1's ship!\n";
                p2.fieldEnemy[x][y] = '*';  // Mark hit on Player 2's enemy field
                p1.fieldShips[x][y] = '*';  // Mark hit on Player 1's ships
                hit = true;
            } else {
                p2.fieldEnemy[x][y] = '.';  // Mark miss on Player 2's enemy field
                p1.fieldShips[x][y] = '.';  // Mark miss on Player 1's ships
                hit = false;
            }

        // Player 2 receives the attack from Player 1
        } else if (currentlyPlayer1 && !host) {
			cout<<"Player 1's turn, please wait\n";
            receiveCoordinates(x, y);

            // Process Player 1's attack on Player 2
            if (p2.fieldShips[x][y] == '#') {
                p2.health--;
                cout << "Player 1 hits Player 2's ship!\n";
                p1.fieldEnemy[x][y] = '*';  // Mark hit on Player 1's enemy field
                p2.fieldShips[x][y] = '*';  // Mark hit on Player 2's ships
                hit = true;
            } else {
                p1.fieldEnemy[x][y] = '.';  // Mark miss on Player 1's enemy field
                p2.fieldShips[x][y] = '.';  // Mark miss on Player 2's ships
                hit = false;
            }
        }

        // Exchange updated game fields between players after each attack
        if (host) {
            sendPlayer(p1);  // Host sends Player 1's updated fields to Player 2
            p2 = receivePlayer();  // Host receives Player 2's updated fields
        } else {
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
    cout << "\tGAME OVER\n";
    if (p1.health > p2.health) {
        cout << "\tPlayer 1 wins!\n";
    } else {
        cout << "\tPlayer 2 wins!\n";
    }
    cout << "\n\n\n\n";
}

} // namespace Multiplayer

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
                StartGame(p1, p2);
                break;
            case 2:
                shipPlacementPhase(&p1, true);
                shipPlacementPhase(&p2, true);
                StartGame(p1, p2);
                break;
            case 3:
                shipPlacementPhase(&p1, false);
                shipPlacementPhase(&p2, true);
                StartGameVsAi(p1, p2);
                break;
            case 4:
                shipPlacementPhase(&p1, true);
                shipPlacementPhase(&p2, true);
                StartGameVsAi(p1, p2);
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


