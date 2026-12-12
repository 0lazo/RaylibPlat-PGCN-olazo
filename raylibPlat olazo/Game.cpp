#include "Game.h"
#include "Character.h"
#include <cstdlib>
#include <ctime>

Game::Game()
{
	InitWindow(screenWidth, screenHeight, "Plat");
	SetTargetFPS(30);
}

Game::~Game()
{
	for (Enemy* enemy : enemies)
	{
		delete enemy;
	}
	enemies.clear();

	for (Tile* tile : map)
	{
		delete tile;
	}
	map.clear();
	
	for (Gold* gold : golds)
	{
		delete gold;
	}
	golds.clear();

	delete player;
}

void Game::InitGame()
{
	player = new Character({ 100.0f, 100.0f }, 25.0f);

	// 32 columnas x 24 filas de 25x25 px (800x600)
	// '#' = Wall, 'B' = Brick, 'S' = Stairs, 'E' = Enemy Spawn, '.' = Vacío
	const std::vector<std::string> levelMap = {
		"################################",
		"#..............................#",
		"#.................E............#",
		"#..BBBBBBBB..S..BBBBBBBBBB.....#",
		"#............S............E....#",
		"#............S.................#",
		"#....SBBBBBBBBBBBBBB.SBBBBBBBB.#",
		"#....S...............S.........#",
		"#....S...............S.........#",
		"#....S...BBBBBBSBBBBBBBBBBB....#",
		"#....S.........S...............#",
		"#....S.........S...............#",
		"#.BBBBBBBBBBBBBS..BBBBBBBSBB...#",
		"#..............S.........S.....#",
		"#..............S.........S.....#",
		"#..............S...BBBBBBBBBBBB#",
		"#..............S...............#",
		"#..............S...............#",
		"#..BBBBBBSBBBBBBBBB.BBBBBBBS...#",
		"#........S.................S...#",
		"#........S.................S...#",
		"#........S.................S...#",
		"#BBBBBBBBBBBBBBBBBBBBBBBBBBBBBB#",
		"################################"
	};

	const float tileSize = 25.0f;
	enemySpawns.clear();

	for (size_t row = 0; row < levelMap.size(); row++)
	{
		for (size_t col = 0; col < levelMap[row].size(); col++)
		{
			float x = static_cast<float>(col) * tileSize;
			float y = static_cast<float>(row) * tileSize;
			char cell = levelMap[row][col];

			if (cell == '#')
			{
				map.push_back(new Wall(x, y, tileSize));
			}
			else if (cell == 'B')
			{
				map.push_back(new Brick(x, y, tileSize));
			}
			else if (cell == 'S')
			{
				map.push_back(new Stairs(x, y, tileSize));
			}
			else if (cell == 'E')
			{
				enemySpawns.push_back({ x, y });
			}
		}
	}

	for (Vector2 spawn : enemySpawns)
	{
		enemies.push_back(new Enemy(spawn, tileSize));
	}

	// Esta cosa hace los oros
	srand(static_cast<unsigned int>(time(NULL)));

	while (golds.size() < totalGold)
	{
		float x = static_cast<float>(rand() % 720 + 40);

		bool validPosition = true;

		for (Gold* gold : golds)
		{
			if (abs(static_cast<int>(
				gold->GetCollider().x -
				(x - 8))) < 35)
			{
				validPosition = false;
				break;
			}
		}

		if (validPosition)
		{
			golds.push_back(new Gold(x, 562.5f-25));
		}
	}
}

void Game::Update()
{
	float posX = roundf(player->GetPosition().x / 25) * 25;
	float posY = roundf(player->GetPosition().y / 25) * 25;
	for (auto i : map)
	{
		i->Update(deltaTime);
	}
	if (IsKeyDown(KEY_Q))
	{
		//int r = rand() % map.size();//cambiar el random, esto hace para que desaparesca el los cuadros 
		for (auto i : map)
			if (i->GetType() == TileType::Brick && i->GetPosition().y == posY + 25 && i->GetPosition().x == posX - 25)
			{
				i->SetIsActive(false);
			}
	}
	if (IsKeyDown(KEY_E))
	{
		for (auto i : map)
			if (i->GetType() == TileType::Brick && i->GetPosition().y == posY + 25 && i->GetPosition().x == posX + 25)
			{
				i->SetIsActive(false);
			}
	}

	if (player->IsAlive())
	{
		player->Update();
		for (Tile* tile : map)
		{
			if (tile && tile->GetIsActive())
			{
				player->Collision(*tile);
			}
		}
	}

	Vector2 playerPos = player->GetPosition();
	Rectangle playerRect = player->GetRect();

	// Esto checa cuando el jugador toca el oro y lo registra
	if (player->IsAlive())
	{
		for (Gold* gold : golds)
		{
			if (!gold->IsCollected())
			{
				if (CheckCollisionRecs(
					playerRect,
					gold->GetCollider()))
				{
					gold->Collect();
					collectedGold++;
				}
			}
		}
	}

	for (size_t i = 0; i < enemies.size(); i++)
	{
		enemies[i]->Update(playerPos, map, deltaTime);

		if (!enemies[i]->IsAlive())
		{
			enemies[i]->Respawn(enemySpawns[i]);
			continue;
		}

		// Si el enemigo está activo (no atrapado en un hueco) y toca al jugador
		if (player->IsAlive() && enemies[i]->GetState() != EnemyState::TrappedInPit)
		{
			if (CheckCollisionRecs(playerRect, enemies[i]->GetRect()))
			{
				player->Kill();
			}
		}
	}

	// Reinicio rápido al morir (por ejemplo con R o automático)
	if (!player->IsAlive())
	{
		if (IsKeyPressed(KEY_R))
		{
			player->Respawn({ 50.0f, 75.0f });
			for (size_t i = 0; i < enemies.size(); i++)
			{
				enemies[i]->Respawn(enemySpawns[i]);
			}
		}
	}
}

void Game::Draw()
{
	BeginDrawing();
	ClearBackground(DARKBLUE);
	player->OffStairs();

	for (Tile* tile : map)
	{
		if (tile)
		{
			tile->Draw();
		}
	}

	for (Gold* gold : golds)
	{
		gold->Draw();
	}

	// El contador del oro 
	DrawText(
		TextFormat("GOLD: %d / %d", collectedGold, totalGold),
		40, 40, 25, GOLD
	);

	for (Enemy* enemy : enemies)
	{
		enemy->Draw();
	}

	player->Draw();
	
	if (!player->IsAlive())
	{
		DrawText("GAME OVER - Press R to Restart", 210, 280, 28, RED);
	}

	DrawText("Ball Moving", 10, 10, 25, BLACK);
	
	if (collectedGold == totalGold)
	{
		DrawText("YOU WIN!", 300, 280, 50, GOLD);
	
	}
	EndDrawing();
}