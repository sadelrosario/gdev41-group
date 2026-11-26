#include "Pinball.h"
#include <cmath>
#include "World.h"

const float PINBALL_SIZE = 75.0f/2.0f;

Pinball::Pinball(Vector2 pos, Texture2D texture)
    : Ball("Pinball", pos, PINBALL_SIZE, 1.5f, 120.0f, 20.0f, 5, Color{200, 200, 220, 255}, texture)
{
}

void Pinball::UseSkill(World& world)
{
    for (Ball* b : world.party)
    {
        if (b->isActive) b->invulnTimer = fmaxf(b->invulnTimer, 3.0f);
    }
    effectRadius = radius + 14;
}
