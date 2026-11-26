#pragma once
#include "raylib.h"

namespace Utils
{
    // World (Y-up) -> screen (Y-down)
    Vector2 WorldToScreen(Vector2 world);

    // Position as a fraction of the level: P(0.5, 0.5) is the centre (world coordinates)
    Vector2 P(float fx, float fy);

    // Move a value towards a target by at most maxStep
    float MoveToward(float current, float target, float maxStep);

    // Closest point to p on the segment a-b
    Vector2 ClosestPointOnSegment(Vector2 p, Vector2 a, Vector2 b);
}