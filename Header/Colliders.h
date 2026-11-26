#pragma once
#include "raylib.h"

// Small collider shapes used by the Flipper

struct Circle
{
    Vector2 position;
    float radius;
};

struct Line
{
    Vector2 pos1;
    Vector2 pos2;
};

struct CircleCollider
{
    Circle circle;
    CircleCollider(Vector2 pos, float rad)
    {
        circle.position = pos;
        circle.radius = rad;
    }
};

struct LineCollider
{
    Line line;
    LineCollider(Vector2 p1, Vector2 p2)
    {
        line.pos1 = p1;
        line.pos2 = p2;
    }
    void UpdatePosition(Vector2 p1, Vector2 p2)
    {
        line.pos1 = p1;
        line.pos2 = p2;
    }
};
