#pragma once
#include "raylib.h"

class Gold
{
private:
    Vector2 position;
    float radius;
    bool collected;

public:
    Gold(float x, float y);
    ~Gold();

    void Draw() const;
    Rectangle GetCollider() const;
    bool IsCollected() const;
    void Collect();
};
