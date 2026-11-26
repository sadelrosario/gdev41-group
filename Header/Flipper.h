#pragma once
#include "raylib.h"
#include "GameObject.h"
#include "Colliders.h"

// Flipper: rot circle + tip circle + upper line + lower line.
// physicalAngle is used for physics, visualAngle (interpolated) for drawing.
// direction: 1 = left flipper, -1 = right flipper
class Flipper : public GameObject
{
public:
    Flipper(Vector2 rotP, float len, Color c, int dir);

    void UpdateCircleTipPosition(CircleCollider& circle, float angle);
    void UpdateLineUpPosition(LineCollider& line, float angle);
    void UpdateLineDownPosition(LineCollider& line, float angle);

    void UpdatePhysics(float dtPhysics) override;
    void UpdateVisual(float alpha) override;
    int CollideBall(Ball& ball) override;
    void Draw() override;

    Vector2 rotPos; // rotation point
    float length;
    Vector2 tipPos;
    const float rotRadius = 10.0f;
    const float tipRadius = 8.0f;
    CircleCollider circleRot;
    CircleCollider circleTip;
    LineCollider lineUp;
    LineCollider lineDown;
    Color color;

    bool rotateUp = false;
    int rotDir = 1; // 1: up, -1: down
    const float angularSpeed = 20.0f; // rad per sec
    const float minAngle = -PI / 5.0f;
    const float maxAngle = PI / 6.0f;
    float physicalAngle = minAngle;
    float prevPhysicalAngle = minAngle;
    float visualAngle = minAngle;
    float angularVelocity = 0.0f; // rad/s of the surface (0 when resting at min/max angle)
    const int direction;
};
