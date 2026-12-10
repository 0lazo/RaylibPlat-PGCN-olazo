#include "Game.h"
<<<<<<< Updated upstream
=======
#include "Charactrer.h"
#include <cstdlib>
#include <ctime>
>>>>>>> Stashed changes

Game::Game()
{
	InitWindow(screenWidth, screenHeight, "Plat");
	SetTargetFPS(30);
}

Game::~Game()
{
}

void Game::InitGame()
{
<<<<<<< Updated upstream
    ballPos = { (float)screenWidth / 2, (float)screenHeight / 2 };
=======
	player = new Character({ 100, 100 }, 25);
	//Bottom Wall
	for (int i = 0; i < 35; i++)
	{
		map.push_back(new Wall(i * 25, 575, 25));
	}
	//Left Wall
	for (int i = 0; i < 25; i++)
	{
		map.push_back(new Wall(0, i * 25, 25));
	}
	//Right Wall
	for (int i = 0; i < 25; i++)
	{
		map.push_back(new Wall(775, i * 25, 25));
	}
	//Top Wall
	for (int i = 0; i < 35; i++)
	{
		map.push_back(new Wall(i * 25, 0, 25));
	}
	//Bricks
	for (int i = 1; i < 17; i++)
	{
		map.push_back(new Brick(i * 25, 450, 25));
	}
	for (int i = 18; i < 27; i++)
	{
		map.push_back(new Brick(i * 25, 450, 25));
	}
	for (int i = 15; i < 31; i++)
	{
		map.push_back(new Brick(i * 25, 350, 25));
	}
	for (int i = 1; i < 6; i++)
	{
		map.push_back(new Brick(i * 25, 250, 25));
	}
	for (int i = 7; i < 19; i++)
	{
		map.push_back(new Brick(i * 25, 250, 25));
	}
	for (int i = 1; i < 14; i++)
	{
		map.push_back(new Brick(i * 25, 150, 25));
	}
	for (int i = 15; i < 31; i++)
	{
		map.push_back(new Brick(i * 25, 150, 25));
	}
	//Stairs
	//for (int i = 0; i < 8; i++)
	//{
		//map.push_back(new Stairs(425,(i*25)+450, 25));
	//}

	// Generate Gold
	std::srand((unsigned int)std::time(nullptr));

	while (golds.size() < totalGold)
	{
		float x = (float)(40 + rand() % 721);

		bool validPosition = true;

		for (auto gold : golds)
		{
			if (abs(gold->GetCollider().x - x) < 35)
			{
				validPosition = false;
				break;
			}
		}

		if (validPosition)
		{
			golds.push_back(new Gold(x, 567));
		}
	}
>>>>>>> Stashed changes
}

void Game::Update()
{
	if (IsKeyDown(KEY_RIGHT)) ballPos.x += 2;
	if (IsKeyDown(KEY_LEFT)) ballPos.x -= 2;
	if (IsKeyDown(KEY_UP)) ballPos.y -= 2;
	if (IsKeyDown(KEY_DOWN)) ballPos.y += 2;
}


void Game::Draw()
{
	BeginDrawing();
	ClearBackground(DARKBLUE);
<<<<<<< Updated upstream
	DrawText("Ball Moving", 10, 10, 25, BLACK);
	DrawCircleV(ballPos, 50, RED);
=======

	player->Update();

	// Draw map and check collisions
	for (auto i : map)
	{
		player->Collision(*i);
		i->Draw();
	}

	// Check gold collection
	for (auto gold : golds)
	{
		if (!gold->IsCollected() &&
			CheckCollisionRecs(player->GetCollider(), gold->GetCollider()))
		{
			gold->Collect();
			collectedGold++;
		}
	}

	// Draw gold
	for (auto gold : golds)
	{
		gold->Draw();
	}

	// Draw player
	player->Draw();

	// Gold counter
	DrawText(TextFormat("Gold: %d / %d", collectedGold, totalGold),
		10, 10, 25, GOLD);

	// Victory message
	if (collectedGold >= totalGold)
	{
		DrawText("YOU WIN!", 300, 250, 50, GREEN);
	}

>>>>>>> Stashed changes
	EndDrawing();
}

