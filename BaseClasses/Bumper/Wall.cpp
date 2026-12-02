#include "Wall.h"
#include <raymath.h>
#include "Ball.h"
#include "Collision.h"
#include "Config.h"
#include "Utils.h"

Wall::Wall(Vector2 pos, float w, float h, Color c) : GameObject(pos), width(w), height(h), restitution(ELASTICITY_COEFFICIENT * 0.5f), color(c)
{
}

int Wall::CollideBall(Ball& ball)
{
    Vector2 minP = position;
    Vector2 maxP = {position.x + width, position.y + height};
    Vector2 closest = Vector2Clamp(ball.position, minP, maxP);
    ResolveBallContact(ball, closest, 0.0f, Vector2Zero(), 0.0f, 0.0f, restitution);
    return 0;
}

void Wall::Draw()
{
    DrawRectangle(position.x, WINDOW_HEIGHT - (position.y + height), width, height, color);
}

DiagonalWall::DiagonalWall(Vector2 start, Vector2 end, float wallThickness, Color c)
    : GameObject(start), endPosition(end), thickness(wallThickness), restitution(ELASTICITY_COEFFICIENT), color(c)
{
}

int DiagonalWall::CollideBall(Ball& ball)
{
    Vector2 closest = Utils::ClosestPointOnSegment(ball.position, position, endPosition);
    ResolveBallContact(ball, closest, thickness * 0.5f, Vector2Zero(), 0.0f, 0.0f, restitution);
    return 0;
}

void DiagonalWall::Draw()
{
    DrawLineEx(Utils::WorldToScreen(position), Utils::WorldToScreen(endPosition), thickness, color);
}
