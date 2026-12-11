#pragma once
#include <iostream>
#include <raylib.h>
#include <vector>
#include "Brick.h"
#include "Character.h"
#include "Wall.h"
#include "Stairs.h"
#include "Enemy.h"

class Game
{
private:
	bool playing = true;
	const int screenWidth = 800;
	const int screenHeight = 600;
	Vector2 ballPos;
	std::vector<Tile*> map;
	Character* player;
	std::vector<Enemy*> enemies;
	std::vector<Vector2> enemySpawns;

public:
	Game();
	~Game();

	void InitGame();
	void Update();
	void Draw();
	bool IsPlaying() const { return WindowShouldClose(); }
};