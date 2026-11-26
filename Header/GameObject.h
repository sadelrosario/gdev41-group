#pragma once
#include "raylib.h"

class Ball;

// Base class for everything on the stage
class GameObject
{
public:
    Vector2 position;
    bool isActive;

    GameObject(Vector2 pos) : position(pos), isActive(true) {}
    virtual ~GameObject() {}

    virtual void UpdatePhysics(float dtPhysics) {}
    virtual void UpdateVisual(float alpha) {}
    virtual int CollideBall(Ball& ball) { return 0; } // returns points scored
    virtual void Draw() = 0;
};
