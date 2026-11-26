#pragma once
#include "GameObject.h"

// Floor = the end of the level. Instead of resetting, the character takes
// damage and is bounced back up into the stage. Followers take the same
// damage when they reach that spot on the head's path.
class Floor : public GameObject
{
public:
    Floor();

    int CollideBall(Ball& ball) override;
    void Draw() override;

    float damage = 15.0f;
    float minBounceSpeed = 1000.0f; // how hard it throws the character back up
};
