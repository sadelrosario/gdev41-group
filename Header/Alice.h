#pragma once
#include "Ball.h"

// Support. Skill: heals the whole party.
class Alice : public Ball
{
public:
    Alice(Vector2 pos, Texture2D texture);
    void UseSkill(World& world) override;
};
