#include "Collision.h"
#include <raymath.h>
#include "Ball.h"
#include "Config.h"

bool ResolveBallContact(Ball& ball, Vector2 closest, float shapeRadius, Vector2 pivot, float angularVel, float otherInverseMass, float restitution, Vector2* outNormal)
{
    Vector2 diff = ball.position - closest;
    float dist = Vector2Length(diff);
    float minDist = ball.radius + shapeRadius;
    if (dist >= minDist || dist == 0.0f) return false;

    Vector2 normal = diff * (1.0f / dist);
    ball.position = closest + normal * minDist; // push out

    // Velocity of the surface at the contact point (rotation about pivot)
    Vector2 contact = closest + normal * shapeRadius;
    Vector2 r = contact - pivot;
    Vector2 surfaceVel = {-r.y * angularVel, r.x * angularVel};

    Vector2 relVel = ball.velocity - surfaceVel;
    float velAlongNormal = Vector2DotProduct(relVel, normal);
    if (velAlongNormal >= 0) return false; // separating

    float e = (-velAlongNormal < RESTING_SPEED) ? 0.0f : restitution;
    float impulse = -((1.0f + e) * velAlongNormal) / (ball.inverse_mass + otherInverseMass);
    ball.velocity = ball.velocity + normal * (impulse * ball.inverse_mass);

    if (outNormal) *outNormal = normal;
    return true;
}
