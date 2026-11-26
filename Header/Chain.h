#pragma once
#include <deque>
#include <vector>
#include "raylib.h"
#include "HitEvent.h"

class Ball;
struct World;

struct PathSample
{
    Vector2 position;
    bool hasEvent;
    HitEvent hit;
    int id;          // increasing id of the event (0 if none)
};

// Chain: the party moves like a chain.
//  - The HEAD (first living character) is the only one with physics.
//  - Every step the head's position is recorded as a path.
//  - Each follower sits on that path, a fixed distance behind the head.
//  - When the head hits a bumper (or the floor), the hit is stored on the path.
//    Each follower replays it (with its OWN attack and skill) when it reaches
//    that spot, so the body and tail hit the same bumper too.
//  - If the head dies, the next character takes over as the head.
//  - Small chain balls are drawn between neighbouring characters.
class Chain
{
public:
    void Init(World& world);

    // Call once per physics step, after the head has moved and collided.
    // Returns the points scored by followers replaying hits.
    int Update(World& world, float dt);

    void UpdateVisual(float alpha); // interpolate chain balls for smooth drawing
    void Draw();                    // draws the chain balls

    const float spacing = 84.0f;       // distance between characters along the path
    const int chainLinks = 4;          // small balls between two characters
    const float linkRadius = 4.0f;
    const float catchUpSpeed = 200.0f; // how fast followers close a gap (e.g. when one dies)

    Ball* head = nullptr;

private:
    void PushSample(bool hasEvent, HitEvent hit);
    Vector2 PointAtDistance(float s);
    void UpdateLinks(World& world);
    void ResetTrail(World& world);
    void PromoteHead(World& world, Ball* newHead);
    int FollowerHit(Ball& f, HitEvent& hit);

    Vector2 headVelocity = {0.0f, 0.0f};
    int nextEventId = 1;
    std::deque<PathSample> samples;    // newest first
    std::vector<Vector2> linkPos;      // chain link positions (physics step)
    std::vector<Vector2> linkPrev;     // previous step, for smooth drawing
    std::vector<Vector2> linkVisual;
};
