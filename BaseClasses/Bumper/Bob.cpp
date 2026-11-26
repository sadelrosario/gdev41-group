#include "Bob.h"
#include <raymath.h>
#include "Bumper.h"
#include "World.h"

const float BOB_SIZE = 75.0f/2.0f;

Bob::Bob(Vector2 pos, Texture2D texture)
    : Ball("Bob", pos, BOB_SIZE, 1.0f, 70.0f, 14.0f, 4, Color{180, 100, 255, 255}, texture)
{
}

void Bob::OnBumperHit(Bumper& bumper, bool fromAbove)
{
    Ball::OnBumperHit(bumper, fromAbove);   // keep the normal skill charging
    if (fromAbove) bumper.TakeDamage(5.0f); // passive
}

void Bob::UseSkill(World& world)
{
    const float blastRadius = 280.0f;
    effectRadius = blastRadius;
    for (Bumper* bumper : world.bumpers)
    {
        if (bumper->isActive && Vector2Distance(position, bumper->position) <= blastRadius)
        {
            bumper->TakeDamage(30.0f);
        }
    }
}
