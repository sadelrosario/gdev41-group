#pragma once

class Bumper;

enum class HitType { Bumper, Floor };

// A hit made by the head of the party. Followers replay it when they reach that spot.
struct HitEvent
{
    Bumper* bumper;
    bool fromAbove;
    HitType type = HitType::Bumper;
    float damage = 0.0f;   // used by floor hits
};
