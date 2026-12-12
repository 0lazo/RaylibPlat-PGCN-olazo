#pragma once
#include "raylib.h"
#include "Tile.h"

class Character
{
private:
protected:
	Vector2 position;
	Vector2 spawnPosition;
	Vector2 velocity = { 0,0 };
	float gravity = 0.8f;
	const float moveSpeed = 5.0f;
	const float jumpForce = -2;
	float size;
	bool isGrounded = false;
	bool isAlive = true;
	bool onStairs = false;
public:
	Character(Vector2 pos, float s);
	~Character();

	void Update();
	void Draw();
	void Collision(Tile& t);

	Vector2 GetPosition() const { return position; }
	Rectangle GetRect() const { return { position.x, position.y, size, size }; }
	bool IsAlive() const { return isAlive; }
	void Kill() { isAlive = false; }
	void OffStairs();
	void Respawn(Vector2 pos)
	{
		position = pos;
		velocity = { 0.0f, 0.0f };
		isAlive = true;
	}
};