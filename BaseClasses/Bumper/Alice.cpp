#include "Alice.h"
#include "World.h"

const float ALICE_SIZE = 75.0f/2.0f;

Alice::Alice(Vector2 pos, Texture2D texture)
    : Ball("Alice", pos, ALICE_SIZE, 1.0f, 80.0f, 4.0f, 4, Color{120, 230, 140, 255}, texture)
{
}

void Alice::UseSkill(World& world)
{
    for (Ball* b : world.party) b->Heal(30.0f);
    effectRadius = radius + 20;
}
