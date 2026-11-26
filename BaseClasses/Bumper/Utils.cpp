#include "Utils.h"
#include <raymath.h>
#include <cmath>
#include "Config.h"

Vector2 Utils::WorldToScreen(Vector2 world)
{
    return {world.x, WINDOW_HEIGHT - world.y};
}

Vector2 Utils::P(float fx, float fy)
{
    return {fx * WINDOW_WIDTH, fy * WINDOW_HEIGHT};
}

float Utils::MoveToward(float current, float target, float maxStep)
{
    if (fabsf(target - current) <= maxStep) return target;
    return current + ((target > current) ? maxStep : -maxStep);
}

Vector2 Utils::ClosestPointOnSegment(Vector2 p, Vector2 a, Vector2 b)
{
    Vector2 ab = b - a;
    float lenSq = Vector2DotProduct(ab, ab);
    if (lenSq == 0.0f) return a;
    float t = Clamp(Vector2DotProduct(p - a, ab) / lenSq, 0.0f, 1.0f);
    return a + ab * t;
}