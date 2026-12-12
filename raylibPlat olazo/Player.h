#pragma once
#include "Character.h"
class Player :
    public Character
{
protected:
private:
public:
    Player(Vector2 pos, float s);
    ~Player();
    void Update();
};

