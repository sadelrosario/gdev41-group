#pragma once
#include "raylib.h"

class Ball;

// Impulse-based collision response (pool homework formula):
//   j = -(1 + e) * (v_rel . n) / (invMassBall + invMassOther)
// - Only applied while the ball is moving INTO the surface.
// - closest      = closest point of the other shape to the ball
// - shapeRadius  = radius of the other shape (0 for walls / lines)
// - pivot, angularVel = rotation of the other shape (Vector2Zero(), 0 if it doesn't move)
// - outNormal (optional) = direction from the surface towards the ball
// Returns true only when an impulse was actually applied.
bool ResolveBallContact(Ball& ball, Vector2 closest, float shapeRadius, Vector2 pivot, float angularVel, float otherInverseMass, float restitution, Vector2* outNormal = nullptr);
