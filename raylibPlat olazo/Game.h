#pragma once
#include <raylib.h>
<<<<<<< Updated upstream
=======
#include "Brick.h"
#include "Charactrer.h"
#include <vector>
#include "Wall.h"
#include "Stairs.h"
#include "Gold.h"
>>>>>>> Stashed changes
class Game
{
private:
	bool playing = true;
	const int screenWidth = 800;
	const int screenHeight = 600;
	Vector2 ballPos;
<<<<<<< Updated upstream
=======
	std::vector<Tile*> map;
	Character* player;
	std::vector<Gold*> golds;

	const int totalGold = 10;
	int collectedGold = 0;
	bool won = false;
>>>>>>> Stashed changes

public:
	Game();
	~Game();

	void InitGame();
	void Update();
	void Draw();
	bool IsPlaying() {return WindowShouldClose();}
};

