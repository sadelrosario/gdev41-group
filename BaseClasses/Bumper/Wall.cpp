#include "Wall.h"
#include <raymath.h>
#include "Ball.h"
#include "Collision.h"
#include "Config.h"

Wall::Wall(Vector2 pos, float w, float h, Color c) : GameObject(pos), width(w), height(h), restitution(ELASTICITY_COEFFICIENT), color(c)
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
