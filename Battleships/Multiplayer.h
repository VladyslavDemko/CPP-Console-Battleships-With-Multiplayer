#pragma once
#include <winsock2.h>
#pragma comment(lib, "ws2_32.lib")  // Link against Winsock library
#include <conio.h>
#include <vector>
#include "Player.h"

void serializePlayer(const Player& player, std::vector<char>& buffer);
Player deserializePlayer(const char* buffer, size_t size);

void sendCoordinates(int x, int y);
void receiveCoordinates(int& x, int& y);
void sendPlayer(const Player& player);
Player receivePlayer();
int startServer();
int connectServer(const char* ip);