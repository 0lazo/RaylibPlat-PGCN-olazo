#include "Gold.h"

Gold::Gold(float x, float y)
{
    position = { x, y };
    radius = 8.0f;
    collected = false;
}

void Gold::Draw()
{
    if (!collected)
    {
        DrawCircleV(position, radius, GOLD);
        DrawCircleLines(
            position.x,
            position.y,
            radius,
            BROWN
        );
    }
}

Rectangle Gold::GetCollider() const
{
    return {
        position.x - radius,
        position.y - radius,
        radius * 2,
        radius * 2
    };
}

bool Gold::IsCollected() const
{
    return collected;
}

void Gold::Collect()
{
    collected = true;
}