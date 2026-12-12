#include "Character.h"

Character::Character(Vector2 pos, float s)
	: position(pos), size(s)
{
}

Character::~Character()
{
}

void Character::OffStairs()
{
	!onStairs;
}

void Character::Draw()
{
	DrawRectangle(position.x, position.y, size, size, BLACK);
}

void Character::Collision(Tile& t)
{
	Rectangle player = { position.x, position.y, size, size };
	switch (t.GetType())
	{
	case TileType::Brick:
		if (t.GetIsActive())
		{
			if (CheckCollisionRecs(player, t.GetBoxCollider()))
			{
				if (velocity.y > 0)
				{
					position.y = t.GetPosition().y - 25;
					velocity.y = 0;
					isGrounded = true;
				}
				else
				{
					if (velocity.x < 0)
					{
						position.x = t.GetPosition().x + 25;
						velocity.x = 0;
					}
					if (velocity.x > 0)
					{
						position.x = t.GetPosition().x - 25;
						velocity.x = 0;
					}
				}
			}
		}
		break;
	case TileType::Wall:
		if (t.GetIsActive())
		{
			if (CheckCollisionRecs(player, t.GetBoxCollider()))
			{
				if (velocity.x > 0)
				{
					position.x = t.GetPosition().x - 25;
					velocity.x = 0;
				}
				if (velocity.x < 0)
				{
					position.x = t.GetPosition().x + 25;
					velocity.x = 0;
				}
			}
		}
		break;
	case TileType::Stairs:
		if (CheckCollisionRecs(player, t.GetBoxCollider()))
			onStairs = true;
		break;
	}
}
