#pragma once
#include <vector>
#include "raylib.h"
#include "GameObject.h"
#include "HitEvent.h"

struct World;
class Bumper;

// Ball = BASE CLASS of every character.
//
// To make a new character:
//   1. Copy Pinball.h / Pinball.cpp (e.g. to Archer.h / Archer.cpp)
//   2. Change the stats passed to the Ball constructor
//   3. Implement UseSkill() and (optionally) override OnBumperHit() for a passive
//   4. Add the .cpp to your build and push the new character into world.party in Main.cpp
//
// Only the HEAD of the party is simulated with physics.
// Followers (isFollower == true) are placed on the head's path by Chain.
class Ball : public GameObject
{
public:
    // Physics
    float radius;
    Color color;
    float mass;
    float inverse_mass;
    Vector2 acceleration;
    Vector2 velocity;
    Vector2 visualPosition;
    Vector2 prevPhysicalPosition; // position before the last physics step (for interpolation)
    Vector2 resetPosition;
    Texture2D texture;

    // Character stats
    const char* name;
    float health;
    float maxHealth;
    float attack;          // damage dealt to bumpers
    float invulnTimer;     // > 0 means the character can't be hurt

    // Skill
    int skillCharge;
    int skillCost;         // bumper hits needed to charge the skill
    float effectTimer;     // for drawing a skill ring
    float effectRadius;

    // Chain bookkeeping
    bool isFollower = false;
    float followDist = 0.0f;      // how far behind the head (along the path) this ball is
    int lastEventId = 0;          // last head-hit this follower already replayed
    std::vector<HitEvent> hitLog; // bumper/floor hits made this step (filled by Bumper / Floor)

    // For sound effects tracking
    bool hitBumper = false;
    bool useSkill = false;
    bool getDamaged = false;
    bool getHealed = false;

    Ball(const char* n, Vector2 pos, float rad, float m, float hp, float atk, int cost, Color c, Texture2D tex);

    // ---- hooks for characters ----
    virtual void UseSkill(World& world) = 0;
    virtual void OnBumperHit(Bumper& bumper, bool fromAbove); // default: every hit charges the skill

    bool IsSkillReady() const { return skillCharge >= skillCost; }
    void TryUseSkill(World& world);

    void TakeDamage(float amount);
    void Heal(float amount);
    void Reset();

    void UpdatePhysics(float dt) override;
    void UpdateVisual(float alpha) override;
    void Draw() override;
};
