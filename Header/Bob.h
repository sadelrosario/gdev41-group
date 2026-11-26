#pragma once
#include "Ball.h"

// Glass cannon. Skill: blast damages every bumper in range.
// Passive: hitting a bumper from above deals bonus damage.
class Bob : public Ball
{
public:
    Bob(Vector2 pos, Texture2D texture);
    void UseSkill(World& world) override;
    void OnBumperHit(Bumper& bumper, bool fromAbove) override;
};
