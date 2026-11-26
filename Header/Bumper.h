#pragma once
#include "raylib.h"
#include "GameObject.h"

// Bumper = enemy guard (health + texture)
//   Hit from ABOVE     -> only the bumper takes damage
//   Hit from UNDERSIDE -> bumper AND the character take damage
class Bumper : public GameObject
{
public:
    Bumper(Vector2 pos, float rad, float hp, Texture2D tex);

    void TakeDamage(float amount);

    void UpdatePhysics(float dt) override;
    int CollideBall(Ball& ball) override;
    void Draw() override;

    float radius;
    float health;
    float maxHealth;
    float contactDamage;  // damage dealt to a character that touches the underside
    float restitution;
    int points;
    Texture2D texture;    // shared, owned by Main (id == 0 -> fallback circle)
    float flashTimer;
};
