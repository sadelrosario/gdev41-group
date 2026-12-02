#include <raylib.h>
#include <cmath>
#include <vector>

#include "Config.h"
#include "Utils.h"
#include "World.h"
#include "Chain.h"
#include "Ball.h"
#include "Wall.h"
#include "Floor.h"
#include "Bumper.h"
#include "Flipper.h"
#include "Pinball.h"
#include "Bob.h"
#include "Alice.h"

int main()
{
    // The level is 750 x 1300, taller than many monitors. So the game is drawn
    // into a 750 x 1300 canvas and the window is scaled down to fit the screen.
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2, "Pinball Prototype");
    int monitor = GetCurrentMonitor();
    float fit = fminf(1.0f, (GetMonitorHeight(monitor) - 120) / (float)WINDOW_HEIGHT);
    int winW = (int)(WINDOW_WIDTH * fit);
    int winH = (int)(WINDOW_HEIGHT * fit);
    SetWindowSize(winW, winH);
    SetWindowPosition((GetMonitorWidth(monitor) - winW) / 2, 30);
    SetTargetFPS(FPS);

    RenderTexture2D canvas = LoadRenderTexture(WINDOW_WIDTH, WINDOW_HEIGHT);
    SetTextureFilter(canvas.texture, TEXTURE_FILTER_BILINEAR);

    Texture2D bumperTexture = LoadTexture(BUMPER_TEXTURE_PATH); // if missing, bumpers draw as circles
    Texture2D aliceTexture = LoadTexture(ALICE_TEXTURE_PATH);
    Texture2D bobTexture = LoadTexture(BOB_TEXTURE_PATH);
    Texture2D pinballTexture = LoadTexture(PINBALL_TEXTURE_PATH);

    std::vector<GameObject*> objects;
    World world;

    // Floor (end of the level: damages and bounces characters back up)
    objects.push_back(new Floor());

    // Walls
    objects.push_back(new Wall({0, 0}, 20, WINDOW_HEIGHT, DARKGRAY));
    objects.push_back(new Wall({WINDOW_WIDTH - 20, 0}, 20, WINDOW_HEIGHT, DARKGRAY));
    objects.push_back(new Wall({0, WINDOW_HEIGHT - 20}, WINDOW_WIDTH, 20, DARKGRAY));

    // Bumpers
    Vector2 bumperPositions[] = {Utils::P(0.33f, 0.69f), Utils::P(0.67f, 0.69f), Utils::P(0.50f, 0.56f),
                                Utils::P(0.27f, 0.44f), Utils::P(0.73f, 0.44f)};
    for (Vector2 pos : bumperPositions)
    {
        Bumper* b = new Bumper(pos, 45.0f, 50.0f, bumperTexture);
        objects.push_back(b);
        world.bumpers.push_back(b);
    }

    // Flippers
    Flipper* leftFlipper = new Flipper(Utils::P(0.28f, 0.10f), 150.0f, SKYBLUE, 1);
    Flipper* rightFlipper = new Flipper(Utils::P(0.72f, 0.10f), 150.0f, SKYBLUE, -1);
    objects.push_back(leftFlipper);
    objects.push_back(rightFlipper);

    // The party (index 0 starts as the head)
    world.party.push_back(new Pinball(Utils::P(0.5f, 0.85f), pinballTexture));
    world.party.push_back(new Bob(Utils::P(0.5f, 0.85f), bobTexture));
    world.party.push_back(new Alice(Utils::P(0.5f, 0.85f), aliceTexture));
    for (Ball* c : world.party) objects.push_back(c);

    world.party[0]->Reset(); // random starting nudge for the head
    Chain chain;
    chain.Init(world);

    int score = 0;
    float accumulator = 0.0f;
    const int skillKeys[3] = {KEY_ONE, KEY_TWO, KEY_THREE};

    while (!WindowShouldClose())
    {
        float delta_time = fminf(GetFrameTime(), 0.25f);

        // Input: A / Left, D / Right for the flippers, 1 / 2 / 3 for skills
        leftFlipper->rotateUp = IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A);
        rightFlipper->rotateUp = IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D);
        for (int i = 0; i < 3; i++)
        {
            if (IsKeyPressed(skillKeys[i])) world.party[i]->TryUseSkill(world);
        }

        // Fixed-timestep physics
        accumulator += delta_time;
        while (accumulator >= TIMESTEP)
        {
            for (GameObject* obj : objects)
            {
                if (obj->isActive) obj->UpdatePhysics(TIMESTEP);
            }

            // Only the head collides with the stage
            for (GameObject* obj : objects)
            {
                if (!obj->isActive) continue;
                for (Ball* c : world.party)
                {
                    if (c->isActive && !c->isFollower) score += obj->CollideBall(*c);
                }
            }

            // Move the body along the head's path and replay the head's hits
            score += chain.Update(world, TIMESTEP);

            accumulator -= TIMESTEP;
        }

        float alpha = accumulator / TIMESTEP;
        for (GameObject* obj : objects) obj->UpdateVisual(alpha);
        chain.UpdateVisual(alpha);

        // ---- Draw into the canvas ----
        BeginTextureMode(canvas);
        ClearBackground(Color{20, 20, 40, 255});

        chain.Draw(); // the small chain balls between characters

        for (GameObject* obj : objects)
        {
            if (obj->isActive) obj->Draw();
        }

        // HUD
        DrawText(TextFormat("Score: %d", score), 30, 30, 24, WHITE);
        for (int i = 0; i < 3; i++)
        {
            Ball* c = world.party[i];
            int x = 30 + i * 180;
            DrawText(TextFormat("[%d] %s%s", i + 1, c->name, (c == chain.head) ? " (HEAD)" : ""),
                    x, 62, 16, c->isActive ? c->color : DARKGRAY);
            if (c->isActive)
            {
                DrawRectangle(x, 84, 150, 8, DARKGRAY);
                DrawRectangle(x, 84, (int)(150 * c->health / c->maxHealth), 8, GREEN);
                DrawRectangle(x, 96, 150, 6, DARKGRAY);
                DrawRectangle(x, 96, 150 * c->skillCharge / c->skillCost, 6, c->IsSkillReady() ? YELLOW : SKYBLUE);
            }
            else
            {
                DrawText("KO", x, 84, 18, RED);
            }
        }
        DrawText("A/D or Left/Right: flippers   1/2/3: skills", 30, WINDOW_HEIGHT - 30, 16, GRAY);

        bool anyAlive = false;
        for (Ball* c : world.party)
            if (c->isActive) anyAlive = true;
        bool anyBumper = false;
        for (Bumper* b : world.bumpers)
            if (b->isActive) anyBumper = true;
        if (!anyAlive) DrawText("GAME OVER", WINDOW_WIDTH / 2 - 100, WINDOW_HEIGHT / 2, 40, RED);
        if (!anyBumper) DrawText("STAGE CLEAR!", WINDOW_WIDTH / 2 - 120, WINDOW_HEIGHT / 2, 40, YELLOW);
        EndTextureMode();

        // Draw the canvas scaled to the window (keeps the 750:1300 shape)
        BeginDrawing();
        ClearBackground(BLACK);
        float sw = (float)GetScreenWidth();
        float sh = (float)GetScreenHeight();
        float scale = fminf(sw / WINDOW_WIDTH, sh / WINDOW_HEIGHT);
        Rectangle src = {0.0f, 0.0f, (float)WINDOW_WIDTH, -(float)WINDOW_HEIGHT}; // negative height flips the render texture
        Rectangle dst = {(sw - WINDOW_WIDTH * scale) / 2, (sh - WINDOW_HEIGHT * scale) / 2,
                         WINDOW_WIDTH * scale, WINDOW_HEIGHT * scale};
        DrawTexturePro(canvas.texture, src, dst, Vector2{0.0f, 0.0f}, 0.0f, WHITE);
        EndDrawing();
    }

    for (GameObject* obj : objects) delete obj;
    UnloadTexture(bumperTexture);
    if (aliceTexture.id != 0) UnloadTexture(aliceTexture);
    if (bobTexture.id != 0) UnloadTexture(bobTexture);
    if (pinballTexture.id != 0) UnloadTexture(pinballTexture);
    UnloadRenderTexture(canvas);
    CloseWindow();
    return 0;
}
