#include "Ball.h"
#include <raymath.h>
#include <cmath>
#include "Config.h"
#include "Utils.h"

Ball::Ball(const char* n, Vector2 pos, float rad, float m, float hp, float atk, int cost, Color c, Texture2D tex)
    : GameObject(pos), radius(rad), color(c), mass(m), inverse_mass(1.0f / m),
    acceleration(Vector2Zero()), velocity(Vector2Zero()),
    visualPosition(pos), prevPhysicalPosition(pos), resetPosition(pos),
    texture(tex), name(n), health(hp), maxHealth(hp), attack(atk), invulnTimer(0.0f),
    skillCharge(0), skillCost(cost), effectTimer(0.0f), effectRadius(0.0f)
{
}

void Ball::OnBumperHit(Bumper& bumper, bool fromAbove)
{
    if (skillCharge < skillCost) skillCharge++;
    hitBumper = true;
}

void Ball::TryUseSkill(World& world)
{
    if (!isActive || !IsSkillReady()) return;
    skillCharge = 0;
    effectTimer = 0.4f;
    UseSkill(world);
    useSkill = true;
}

void Ball::TakeDamage(float amount)
{
    if (invulnTimer > 0) return;
    health -= amount;
    invulnTimer = 0.5f; // short i-frames so one touch isn't counted many times
    if (health <= 0)
    {
        health = 0;
        isActive = false;
    }
    getDamaged = true;
}

void Ball::Heal(float amount)
{
    if (!isActive) return;
    health = fminf(health + amount, maxHealth);
    getHealed = true;
}

void Ball::Reset()
{
    position = resetPosition;
    prevPhysicalPosition = resetPosition;
    visualPosition = resetPosition;
    velocity = Vector2{(float)GetRandomValue(-150, 150), 0.0f};
}

void Ball::UpdatePhysics(float dt)
{
    prevPhysicalPosition = position;

    if (invulnTimer > 0) invulnTimer -= dt;
    if (effectTimer > 0) effectTimer -= dt;

    if (isFollower) return; // followers have no physics, Chain moves them

    acceleration = GRAVITY;

    // Semi-implicit Euler: v(t+dt) = v(t) + a*dt, then x(t+dt) = x(t) + v(t+dt)*dt
    velocity = velocity + acceleration * dt;
    float speed = Vector2Length(velocity);
    if (speed > MAX_SPEED) velocity = velocity * (MAX_SPEED / speed);
    position = position + velocity * dt;
}

void Ball::UpdateVisual(float alpha)
{
    visualPosition = Vector2Lerp(prevPhysicalPosition, position, alpha);
}

void Ball::Draw()
{
    Vector2 sp = Utils::WorldToScreen(visualPosition);
    if (texture.id != 0)
    {
        Rectangle src = {0, 0, (float)texture.width, (float)texture.height};
        Rectangle dest = {sp.x, sp.y, radius * 2, radius * 2};
        DrawTexturePro(texture, src, dest, Vector2{radius, radius}, 0.0f, WHITE);
    }
    else
    {
        DrawCircleV(sp, radius, color);
    }

    if (invulnTimer > 0) DrawCircleLines(sp.x, sp.y, radius + 4, WHITE);
    if (effectTimer > 0) DrawCircleLines(sp.x, sp.y, effectRadius, YELLOW);

    float ratio = health / maxHealth;
    DrawRectangle(sp.x - radius, sp.y - radius - 10, radius * 2, 4, DARKGRAY);
    DrawRectangle(sp.x - radius, sp.y - radius - 10, radius * 2 * ratio, 4, GREEN);
}
