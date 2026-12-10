#include "Gold.h"

Gold::Gold(float x, float y)
{
    position = { x, y };
    radius = 8;
    collected = false;
}

Gold::~Gold()
{
}

void Gold::Draw() const
{
    if (!collected)
    {
        DrawCircle(position.x, position.y, radius, GOLD);
        DrawCircleLines(position.x, position.y, radius, BROWN);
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
