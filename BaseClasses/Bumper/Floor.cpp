#include "Floor.h"
#include <raymath.h>
#include <cmath>
#include "Ball.h"
#include "Config.h"

Floor::Floor() : GameObject(Vector2{0.0f, 0.0f})
{
}

int Floor::CollideBall(Ball& ball)
{
    if (ball.position.y - ball.radius >= 0.0f) return 0;

    ball.position.y = ball.radius;
    ball.velocity.y = fmaxf(fabsf(ball.velocity.y), minBounceSpeed);
    // nudge towards the middle so the ball doesn't get stuck in a side gutter
    ball.velocity.x = Clamp(WINDOW_WIDTH / 2.0f - ball.position.x, -150.0f, 150.0f);

    ball.TakeDamage(damage);
    ball.hitLog.push_back(HitEvent{nullptr, false, HitType::Floor, damage});
    return 0;
}

void Floor::Draw()
{
    DrawRectangle(0, WINDOW_HEIGHT - 8, WINDOW_WIDTH, 8, RED);
}
