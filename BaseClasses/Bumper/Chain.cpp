#include "Chain.h"
#include <raymath.h>
#include "Ball.h"
#include "Bumper.h"
#include "World.h"
#include "Config.h"
#include "Utils.h"

static Ball* FirstActive(World& world)
{
    for (Ball* b : world.party)
        if (b->isActive) return b;
    return nullptr;
}

void Chain::Init(World& world)
{
    head = FirstActive(world);
    if (!head) return;
    head->isFollower = false;
    ResetTrail(world);
}

int Chain::Update(World& world, float dt)
{
    Ball* newHead = FirstActive(world);
    if (!newHead) return 0;
    if (newHead != head) PromoteHead(world, newHead);

    headVelocity = head->velocity;

    // Record the head's hits and movement on the path
    for (HitEvent& h : head->hitLog) PushSample(true, h);
    head->hitLog.clear();
    if (samples.empty() || Vector2Distance(samples.front().position, head->position) >= 1.0f)
    {
        PushSample(false, HitEvent{nullptr, false});
    }

    // Place followers on the path
    int k = 0;
    for (Ball* b : world.party)
    {
        if (!b->isActive || b == head) continue;
        k++;
        b->isFollower = true;
        b->followDist = Utils::MoveToward(b->followDist, spacing * k, catchUpSpeed * dt);
        b->position = PointAtDistance(b->followDist);
    }

    UpdateLinks(world);

    // Distance of every sample from the head (along the path)
    std::vector<float> accum(samples.size());
    Vector2 prev = head->position;
    float a = 0.0f;
    for (size_t i = 0; i < samples.size(); i++)
    {
        a += Vector2Distance(prev, samples[i].position);
        accum[i] = a;
        prev = samples[i].position;
    }

    // Replay head hits for followers that have reached them (oldest event first)
    int score = 0;
    for (int i = (int)samples.size() - 1; i >= 0; i--)
    {
        if (!samples[i].hasEvent) continue;
        for (Ball* f : world.party)
        {
            if (!f->isActive || f == head || !f->isFollower) continue;
            if (accum[i] >= f->followDist && samples[i].id > f->lastEventId)
            {
                f->lastEventId = samples[i].id;
                score += FollowerHit(*f, samples[i].hit);
            }
        }
    }

    // Forget path that no follower needs anymore
    float maxDist = spacing * world.party.size() + 60.0f;
    while (samples.size() > 1 && accum[samples.size() - 1] > maxDist) samples.pop_back();

    return score;
}

void Chain::UpdateVisual(float alpha)
{
    linkVisual.resize(linkPos.size());
    for (size_t i = 0; i < linkPos.size(); i++)
    {
        linkVisual[i] = Vector2Lerp(linkPrev[i], linkPos[i], alpha);
    }
}

void Chain::Draw()
{
    for (Vector2 p : linkVisual)
    {
        DrawCircleV(Utils::WorldToScreen(p), linkRadius, LIGHTGRAY);
    }
}

// Put the small chain balls evenly along the path between neighbouring characters
void Chain::UpdateLinks(World& world)
{
    linkPrev = linkPos;
    linkPos.clear();
    Ball* prevBall = nullptr;
    float prevDist = 0.0f;
    for (Ball* b : world.party)
    {
        if (!b->isActive) continue;
        float d = (b == head) ? 0.0f : b->followDist;
        if (prevBall)
        {
            for (int j = 1; j <= chainLinks; j++)
            {
                float s = prevDist + (d - prevDist) * j / (chainLinks + 1);
                linkPos.push_back(PointAtDistance(s));
            }
        }
        prevBall = b;
        prevDist = d;
    }
    if (linkPrev.size() != linkPos.size()) linkPrev = linkPos;
}

void Chain::PushSample(bool hasEvent, HitEvent hit)
{
    int id = hasEvent ? nextEventId++ : 0;
    samples.push_front(PathSample{head->position, hasEvent, hit, id});
}

Vector2 Chain::PointAtDistance(float s)
{
    Vector2 prev = head->position;
    float accum = 0.0f;
    for (size_t i = 0; i < samples.size(); i++)
    {
        float seg = Vector2Distance(prev, samples[i].position);
        if (seg > 0.0f && accum + seg >= s)
        {
            return Vector2Lerp(prev, samples[i].position, (s - accum) / seg);
        }
        accum += seg;
        prev = samples[i].position;
    }
    return prev; // not enough path yet: stay at the end
}

// Fake a straight trail behind the head so followers start lined up
void Chain::ResetTrail(World& world)
{
    samples.clear();
    float dirX = (head->position.x < WINDOW_WIDTH / 2.0f) ? 1.0f : -1.0f;
    float maxDist = spacing * world.party.size() + 60.0f;
    for (float d = 2.0f; d <= maxDist; d += 2.0f)
    {
        samples.push_back(PathSample{Vector2{head->position.x + dirX * d, head->position.y}, false, HitEvent{nullptr, false}, 0});
    }
    int k = 0;
    for (Ball* b : world.party)
    {
        if (!b->isActive || b == head) continue;
        k++;
        b->isFollower = true;
        b->followDist = spacing * k;
        b->lastEventId = nextEventId - 1;
        b->position = PointAtDistance(b->followDist);
        b->prevPhysicalPosition = b->position;
        b->visualPosition = b->position;
    }
    UpdateLinks(world);
    linkPrev = linkPos;
    linkVisual = linkPos;
}

// The old head died: the next living character takes over its role
void Chain::PromoteHead(World& world, Ball* newHead)
{
    if (head)
    {
        // Drop the part of the path between the old head and the new head
        float s = newHead->followDist;
        Vector2 prev = head->position;
        float accum = 0.0f;
        size_t idx = 0;
        while (idx < samples.size())
        {
            float seg = Vector2Distance(prev, samples[idx].position);
            if (accum + seg >= s) break;
            accum += seg;
            prev = samples[idx].position;
            idx++;
        }
        samples.erase(samples.begin(), samples.begin() + idx);

        // Everyone behind the new head is now closer to the head
        for (Ball* b : world.party)
        {
            if (b->isActive && b != newHead && b->isFollower && b->followDist > s)
            {
                b->followDist -= s;
            }
        }
        newHead->velocity = headVelocity; // keep the momentum
    }
    newHead->isFollower = false;
    head = newHead;
}

// A follower reaches the spot where the head hit something
int Chain::FollowerHit(Ball& f, HitEvent& hit)
{
    if (hit.type == HitType::Floor) // the head hit the floor here: followers get hurt too
    {
        f.TakeDamage(hit.damage);
        return 0;
    }
    if (!hit.bumper || !hit.bumper->isActive) return 0;

    hit.bumper->TakeDamage(f.attack);
    if (!hit.fromAbove) f.TakeDamage(hit.bumper->contactDamage);
    f.OnBumperHit(*hit.bumper, hit.fromAbove);
    return hit.bumper->points;
}
