#include "Bumper.h"
#include <raymath.h>
#include "Ball.h"
#include "Collision.h"
#include "Config.h"
#include "Utils.h"

Bumper::Bumper(Vector2 pos, float rad, float hp, Texture2D tex)
    : GameObject(pos), radius(rad), health(hp), maxHealth(hp), contactDamage(10.0f),
    restitution(ELASTICITY_COEFFICIENT), points(50), texture(tex), flashTimer(0.0f)
{
}

void Bumper::TakeDamage(float amount)
{
    health -= amount;
    flashTimer = 0.1f;
    if (health <= 0)
    {
        health = 0;
        isActive = false;
    }
}

void Bumper::UpdatePhysics(float dt)
{
    if (flashTimer > 0) flashTimer -= dt;
}

int Bumper::CollideBall(Ball& ball)
{
    Vector2 normal;
    // Bumper has infinite mass -> inverse mass 0
    if (ResolveBallContact(ball, position, radius, Vector2Zero(), 0.0f, 0.0f, restitution, &normal))
    {
        // Y is up, so normal.y >= 0 means the ball touched the top half of the bumper
        bool fromAbove = normal.y >= 0;

        TakeDamage(ball.attack);                        // the bumper is always hurt
        if (!fromAbove) ball.TakeDamage(contactDamage); // underside: the character is hurt too
        ball.OnBumperHit(*this, fromAbove);

        ball.hitLog.push_back(HitEvent{this, fromAbove}); // so the followers can replay it
        return points;
    }
    return 0;
}

void Bumper::Draw()
{
    Vector2 sp = Utils::WorldToScreen(position);
    Color tint = (flashTimer > 0) ? RED : WHITE;

    if (texture.id != 0)
    {
        Rectangle src = {0, 0, (float)texture.width, (float)texture.height};
        Rectangle dest = {sp.x, sp.y, radius * 2, radius * 2};
        DrawTexturePro(texture, src, dest, Vector2{radius, radius}, 0.0f, tint);
    }
    else
    {
        DrawCircleV(sp, radius, (flashTimer > 0) ? RED : ORANGE);
    }

    float ratio = health / maxHealth;
    DrawRectangle(sp.x - radius, sp.y - radius - 12, radius * 2, 6, DARKGRAY);
    DrawRectangle(sp.x - radius, sp.y - radius - 12, radius * 2 * ratio, 6, GREEN);
}
