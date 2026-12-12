#pragma once
#include <iostream>
#include <raylib.h>
#include <vector>
#include "Brick.h"
#include "Tile.h"
#include "Character.h"
#include "Wall.h"
#include "Stairs.h"
#include "Enemy.h"
#include "Gold.h"

class Game
{
private:
	bool playing = true;
	float deltaTime;
	const int screenWidth = 800;
	const int screenHeight = 600;
	Vector2 ballPos;
	std::vector<Tile*> map;
	Character* player;
	std::vector<Enemy*> enemies;
	std::vector<Vector2> enemySpawns;
	std::vector<Gold*> golds;
	const int totalGold = 10;
	int collectedGold = 0;

public:
	Game();
	~Game();

	void InitGame();
	void Update();
	void Draw();
	bool IsPlaying() const { return WindowShouldClose(); }
};