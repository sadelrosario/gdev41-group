#include "Flipper.h"
#include <raymath.h>
#include <cmath>
#include "Ball.h"
#include "Collision.h"
#include "Config.h"
#include "Utils.h"

Flipper::Flipper(Vector2 rotP, float len, Color c, int dir)
    : GameObject(rotP), rotPos(rotP), length(len), tipPos(rotP),
    circleRot(rotP, rotRadius),
    circleTip({0.0f, 0.0f}, tipRadius),
    lineUp({0.0f, 0.0f}, {0.0f, 0.0f}),
    lineDown({0.0f, 0.0f}, {0.0f, 0.0f}),
    color(c), direction(dir)
{
    UpdateCircleTipPosition(circleTip, physicalAngle);
    UpdateLineUpPosition(lineUp, physicalAngle);
    UpdateLineDownPosition(lineDown, physicalAngle);
}

void Flipper::UpdateCircleTipPosition(CircleCollider& circleCollider, float angle)
{
    Vector2 lineDir = {direction * cosf(angle), sinf(angle)};
    tipPos = rotPos + lineDir * length;
    circleCollider.circle.position = tipPos;
}

void Flipper::UpdateLineUpPosition(LineCollider& line, float angle)
{
    Vector2 lineDir = {direction * cosf(angle), sinf(angle)};
    Vector2 normal = {-direction * lineDir.y, direction * lineDir.x};
    if (direction == 1)
        line.UpdatePosition(rotPos + normal * rotRadius, tipPos + normal * tipRadius);
    else
        line.UpdatePosition(tipPos + normal * tipRadius, rotPos + normal * rotRadius);
}

void Flipper::UpdateLineDownPosition(LineCollider& line, float angle)
{
    Vector2 lineDir = {direction * cosf(angle), sinf(angle)};
    Vector2 normal = {-direction * lineDir.y, direction * lineDir.x};
    if (direction == 1)
        line.UpdatePosition(tipPos - normal * tipRadius, rotPos - normal * rotRadius);
    else
        line.UpdatePosition(rotPos - normal * rotRadius, tipPos - normal * tipRadius);
}

void Flipper::UpdatePhysics(float dtPhysics)
{
    prevPhysicalAngle = physicalAngle;
    rotDir = rotateUp ? 1 : -1;
    physicalAngle = Clamp(physicalAngle + angularSpeed * rotDir * dtPhysics, minAngle, maxAngle);

    // Real angular velocity: 0 when resting against min/max angle
    angularVelocity = direction * (physicalAngle - prevPhysicalAngle) / dtPhysics;

    UpdateCircleTipPosition(circleTip, physicalAngle);
    UpdateLineUpPosition(lineUp, physicalAngle);
    UpdateLineDownPosition(lineDown, physicalAngle);
}

void Flipper::UpdateVisual(float alpha)
{
    visualAngle = Lerp(prevPhysicalAngle, physicalAngle, alpha);
}

int Flipper::CollideBall(Ball& ball)
{
    const float restitution = 0.3f; // flipper material
    // Infinite Mass si Flipper
    ResolveBallContact(ball, circleRot.circle.position, rotRadius, rotPos, angularVelocity, 0.0f, restitution);
    ResolveBallContact(ball, circleTip.circle.position, tipRadius, rotPos, angularVelocity, 0.0f, restitution);

    Vector2 cu = Utils::ClosestPointOnSegment(ball.position, lineUp.line.pos1, lineUp.line.pos2);
    ResolveBallContact(ball, cu, 0.0f, rotPos, angularVelocity, 0.0f, restitution);

    Vector2 cd = Utils::ClosestPointOnSegment(ball.position, lineDown.line.pos1, lineDown.line.pos2);
    ResolveBallContact(ball, cd, 0.0f, rotPos, angularVelocity, 0.0f, restitution);
    return 0;
}

void Flipper::Draw()
{
    Vector2 lineDir = {direction * cosf(visualAngle), sinf(visualAngle)};
    Vector2 normal = {-direction * lineDir.y, direction * lineDir.x};
    Vector2 visualTip = rotPos + lineDir * length;

    DrawCircleV(Utils::WorldToScreen(rotPos), rotRadius, color);
    DrawCircleV(Utils::WorldToScreen(visualTip), tipRadius, color);

    Vector2 a = Utils::WorldToScreen(rotPos + normal * rotRadius);
    Vector2 b = Utils::WorldToScreen(visualTip + normal * tipRadius);
    Vector2 c = Utils::WorldToScreen(visualTip - normal * tipRadius);
    Vector2 d = Utils::WorldToScreen(rotPos - normal * rotRadius);

    // DrawTriangleFan needs counter-clockwise order, so flip if needed
    float area = (b.x - a.x) * (c.y - a.y) - (c.x - a.x) * (b.y - a.y);
    Vector2 points[4] = {a, b, c, d};
    if (area > 0)
    {
        points[1] = d;
        points[3] = b;
    }
    DrawTriangleFan(points, 4, color);
}
