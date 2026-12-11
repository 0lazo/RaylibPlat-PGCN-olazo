#pragma once
#include "raylib.h"
#include "Tile.h"
#include <vector>

enum class EnemyState
{
    Chase,
    Climbing,
    Falling,
    TrappedInPit,
    EscapingPit
};

class Enemy
{
private:
    Vector2 position;
    Vector2 velocity = { 0.0f, 0.0f };
    float size = 25.0f;
    float moveSpeed = 2.2f;
    float climbSpeed = 2.0f;
    float gravity = 0.8f;

    EnemyState state = EnemyState::Falling;
    float trapTimer = 0.0f;
    float maxTrapTime = 2.5f;
    bool isAlive = true;

    bool CollidesWithSolid(Rectangle rect, const std::vector<Tile*>& map) const;
    const Tile* GetOverlappingStairs(Rectangle rect, const std::vector<Tile*>& map) const;
    bool HasSupportBelow(const std::vector<Tile*>& map) const;
    const Tile* GetOverlappingInactiveBrick(Rectangle rect, const std::vector<Tile*>& map) const;

public:
    Enemy(Vector2 pos, float s = 25.0f);
    ~Enemy();

    void Update(Vector2 playerPos, const std::vector<Tile*>& map, float dt);
    void Draw() const;

    Rectangle GetRect() const { return { position.x, position.y, size, size }; }
    Vector2 GetPosition() const { return position; }
    EnemyState GetState() const { return state; }
    bool IsAlive() const { return isAlive; }
    void Respawn(Vector2 spawnPos);
};