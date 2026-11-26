#pragma once
#include "Ball.h"

// Tanky. Skill: the whole party is invulnerable for 3 seconds.
class Pinball : public Ball
{
public:
    Pinball(Vector2 pos, Texture2D texture);
    void UseSkill(World& world) override;
};
