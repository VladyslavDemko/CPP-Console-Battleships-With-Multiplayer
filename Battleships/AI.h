#pragma once
#include <random>
#include "Player.h"
#include "stdafx.h"

void AiEasy(int& x, int& y);
void AiHard(int& x, int& y, int& planCounter, int* lastHitShip, Player& myself);
std::string AIDifficultyMenu();