#include "Player.h"
Player::Player(Vector2 pos, float s) :
	Character(pos, s)
{

}

Player::~Player()
{
}


void Character::Update()
{
	velocity.y += gravity;
	if (IsKeyDown(KEY_A))
	{
		velocity.x = -moveSpeed;
	}
	else if (IsKeyReleased(KEY_A))
	{
		velocity.x = 0;
	}
	if (IsKeyDown(KEY_D))
	{
		velocity.x = moveSpeed;
	}
	else if (IsKeyReleased(KEY_D))
	{
		velocity.x = 0;
	}
	if (onStairs)
	{

		if (onStairs && IsKeyDown(KEY_W))
		{
			velocity.y = -moveSpeed;
		}
		if (IsKeyReleased(KEY_W))
		{
			velocity.y = 0;
		}
		if (onStairs && IsKeyDown(KEY_S))
		{
			velocity.y = moveSpeed;
		}
		if (IsKeyReleased(KEY_S))
		{
			velocity.y = 0;
		}
	}
	position.y += velocity.y;
	position.x += velocity.x;
}

