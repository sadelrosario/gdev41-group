#pragma once
#include "raylib.h"
#include "GameObject.h"

// Wall (AABB), position = bottom-left corner (world space, Y-up)
class Wall : public GameObject
{
public:
    Wall(Vector2 pos, float w, float h, Color c);

    int CollideBall(Ball& ball) override;
    void Draw() override;

    float width;
    float height;
    float restitution;
    Color color;
};

class DiagonalWall : public GameObject
{
public:
    DiagonalWall(Vector2 start, Vector2 end, float thickness, Color c);

    int CollideBall(Ball& ball) override;
    void Draw() override;

    Vector2 endPosition;
    float thickness;
    float restitution;
    Color color;
};
