#pragma once
#include "raylib.h"
enum class TileType
{
	Brick,	//0
	Wall,	//1
	Stairs,	//1
};

class Tile
{
private:

protected:
	TileType type;
	Vector2 position;
	float size;
	bool isActive = true;
	Rectangle boxCollider;
	float timer;
	void SetType(TileType t) { type = t; }

public:
	Tile(float x, float y, float size);
	~Tile();

	void Update(float DT);
	virtual void Draw() const = 0;

	TileType GetType() const { return type; }
	void SetIsActive(bool active) { isActive = active; }
	bool GetIsActive() const { return isActive; }
	Rectangle GetBoxCollider() const { return boxCollider; }
	Vector2 GetPosition() const { return position; }
};

