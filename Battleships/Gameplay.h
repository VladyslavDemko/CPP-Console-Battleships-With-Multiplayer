#pragma once
#include "stdafx.h"
#include "Player.h"
#include "AI.h"
#include "Multiplayer.h"
#undef max
void StartGame(Player& p1, Player& p2, bool vsAI);
void shipPlacementPhase(Player* currentPlayer, bool random = false);
void StartGameMultiplayer(Player& p1, Player& p2, bool host);