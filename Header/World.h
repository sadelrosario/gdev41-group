#pragma once
#include <vector>

class Ball;
class Bumper;

// What a character skill is allowed to touch
struct World
{
    std::vector<Ball*> party;   // party[0] starts as the head
    std::vector<Bumper*> bumpers;
};
