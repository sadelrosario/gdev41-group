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
#include "Level.h"

// for debugging
#include <iostream>

// make sure to have raygui.h in your files
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

// scene manager setup
typedef enum GameScreen {TITLE, LEVEL_SELECT, LEVEL_1, LEVEL_2} GameScreen;
GameScreen currentScreen = TITLE;

// global vars
const int skillKeys[3] = {KEY_ONE, KEY_TWO, KEY_THREE};
Sound sfx[6];
bool gameOver;
bool gameClear;
bool gameEnd;

int LoadGame(int score, float accumulator, Level lvl, Chain &chain, Flipper* leftFlipper, Flipper* rightFlipper) {

    if (gameEnd) { return score; }

    float delta_time = fminf(GetFrameTime(), 0.25f);

    // Input: A / Left, D / Right for the flippers, 1 / 2 / 3 for skills
    leftFlipper->rotateUp = IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A);
    rightFlipper->rotateUp = IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D);

    for (int i = 0; i < 3; i++)
    {
        if (IsKeyPressed(skillKeys[i])) lvl.world.party[i]->TryUseSkill(lvl.world);
    }

    // Fixed-timestep physics
    accumulator += delta_time;

    // check for any active bumpers before we do physics
    // if there are no bumpers left, that mean the player wins
    // so no need for physics after that
    bool anyBumper = false;
    for (Bumper* b : lvl.world.bumpers)
        if (b->isActive) anyBumper = true;

    bool anyAlive = false;
    for (Ball* c : lvl.world.party)
        if (c->isActive) anyAlive = true;

    if (anyBumper) {
        gameOver = false;
        gameClear = false;
        gameEnd = false;
        while (accumulator >= TIMESTEP)
        {
            for (GameObject* obj : lvl.objects)
            {
                if (obj->isActive) obj->UpdatePhysics(TIMESTEP);
            }

            // Only the head collides with the stage
            for (GameObject* obj : lvl.objects)
            {
                if (!obj->isActive) continue;
                for (Ball* c : lvl.world.party)
                {
                    if (c->isActive && !c->isFollower) score += obj->CollideBall(*c);
                    if (c->hitBumper) {
                        PlaySound(sfx[0]);
                        c->hitBumper = false;
                    }
                    if (c-> useSkill) {
                        PlaySound(sfx[1]);
                        c->useSkill = false;
                    }
                    if (c-> getDamaged) {
                        PlaySound(sfx[2]);
                        c->getDamaged = false;
                    }
                    if (c->getHealed) {
                        PlaySound(sfx[3]);
                        c->getHealed = false;
                    }
                }
            }

            // Move the body along the head's path and replay the head's hits
            score += chain.Update(lvl.world, TIMESTEP);

            accumulator -= TIMESTEP;
        }
    } else {
        gameClear = true; // win
        gameEnd = true;
    }

    if (!anyAlive) {
        gameOver = true; // lose
        gameEnd = true;
    } 
    
    

    float alpha = accumulator / TIMESTEP;
    for (GameObject* obj : lvl.objects) obj->UpdateVisual(alpha);
    chain.UpdateVisual(alpha);

    // std::cout<<score<<std::endl;

    return score;
}

void EndGame() {
    if (gameOver) { PlaySound(sfx[5]); gameOver = false; }
    if (gameClear) { PlaySound(sfx[4]); gameClear = false; }
    // gameEnd = false;
}

void DrawGame(World world, int score, Chain &chain, Level lvl, Flipper* leftFlipper, Flipper* rightFlipper, float &timer) {
    
    // need this for the timer
    float delta_time = fminf(GetFrameTime(), 0.25f);
    
    chain.Draw(); // the small chain balls between characters

    for (GameObject* obj : lvl.objects)
    {
        if (obj->isActive) obj->Draw();
    }

    leftFlipper->Draw();
    rightFlipper->Draw();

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
    for (Ball* c : lvl.world.party)
        if (c->isActive) anyAlive = true;
    bool anyBumper = false;
    for (Bumper* b : lvl.world.bumpers)
        if (b->isActive) anyBumper = true;
    if (!anyAlive) { DrawText("GAME OVER", WINDOW_WIDTH / 2 - 100, WINDOW_HEIGHT / 2, 40, RED); }
    if (!anyBumper) { DrawText("STAGE CLEAR!", WINDOW_WIDTH / 2 - 120, WINDOW_HEIGHT / 2, 40, YELLOW); }

    if (!anyAlive || !anyBumper) {
        // if (gameClear) { PlaySound(sfx[4]); gameClear = false; }
        // if (gameOver) { PlaySound(sfx[5]); gameOver = false; }

        // if (!anyAlive) { PlaySound(sfx[5]); }
        // if (!anyBumper) { PlaySound(sfx[4]); }
        // std::cout << "timer: "<< timer << std::endl;
        float targetTime = 1.5f; // wait for 1.5 seconds before player is automatically directed to level select
        timer += delta_time;
        if (timer >= targetTime) {
            currentScreen = LEVEL_SELECT;
            timer = 0.0f;
        }

        // if (GuiButton({ WINDOW_WIDTH/2-150, WINDOW_HEIGHT/2+200, 300, 100 }, "H O M E")) {
        //     currentScreen = TITLE;
        // }
    }
    
}

int main()
{
    // The level is 750 x 1300, taller than many monitors. So the game is drawn
    // into a 750 x 1300 canvas and the window is scaled down to fit the screen.
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2, "JAILBREAK!");
    int monitor = GetCurrentMonitor();
    float fit = fminf(1.0f, (GetMonitorHeight(monitor) - 120) / (float)WINDOW_HEIGHT);
    int winW = (int)(WINDOW_WIDTH * fit);
    int winH = (int)(WINDOW_HEIGHT * fit);
    SetWindowSize(winW, winH);
    SetWindowPosition((GetMonitorWidth(monitor) - winW) / 2, 30);
    SetTargetFPS(FPS);

    // MUSIC
    InitAudioDevice(); 
    Music music = LoadMusicStream(MUSIC_PATH);
    SetMusicVolume(music, 0.30f);
    PlayMusicStream(music);
    Sound hitBumperSound = LoadSound(HIT_SFX_PATH);
    sfx[0] = hitBumperSound;
    Sound useSkillSound = LoadSound(SKILL_SFX_PATH);
    sfx[1] = useSkillSound;
    Sound getDamagedSound = LoadSound(DMG_SFX_PATH);
    sfx[2] = getDamagedSound;
    Sound getHealedSound = LoadSound(HEAL_SFX_PATH);
    sfx[3] = getHealedSound;
    Sound win = LoadSound(WIN_SFX_PATH);
    SetSoundVolume(win, 3.0f);
    sfx[4] = win;
    Sound gameover = LoadSound(LOSE_SFX_PATH);
    SetSoundVolume(gameover, 1.0f);
    sfx[5] = gameover;

    // Loading all textures
    RenderTexture2D canvas = LoadRenderTexture(WINDOW_WIDTH, WINDOW_HEIGHT);
    SetTextureFilter(canvas.texture, TEXTURE_FILTER_BILINEAR);

    Texture2D logoTexture = LoadTexture(LOGO_TEXTURE_PATH); 
    Texture2D bumperTexture = LoadTexture(BUMPER_TEXTURE_PATH); // if missing, bumpers draw as circles
    Texture2D aliceTexture = LoadTexture(ALICE_TEXTURE_PATH);
    Texture2D bobTexture = LoadTexture(BOB_TEXTURE_PATH);
    Texture2D pinballTexture = LoadTexture(PINBALL_TEXTURE_PATH);

    // load all textures into a vector, order matters !!
    std::vector<Texture2D> textures;
    textures.push_back(logoTexture);
    textures.push_back(pinballTexture);
    textures.push_back(bobTexture);
    textures.push_back(aliceTexture);
    textures.push_back(bumperTexture);

    Chain chain;
    Flipper* leftFlipper = new Flipper(Utils::P(0.25f, 0.10f), 150.0f, SKYBLUE, 1);
    Flipper* rightFlipper = new Flipper(Utils::P(0.75f, 0.10f), 150.0f, SKYBLUE, -1);

    // CREATE SCENES AND LEVELS
    Level lvl0 = Level(textures, 0, chain, leftFlipper, rightFlipper);
    Level lvl1 = Level(textures, 1, chain, leftFlipper, rightFlipper);
    Level lvl2 = Level(textures, 2, chain, leftFlipper, rightFlipper);

    // lvl1.objects.push_back(leftFlipper);
    // lvl1.objects.push_back(rightFlipper);

    int score = 0;
    int get_score;
    float accumulator = 0.0f;
    float timer = 0.0f;
    
    // Set the text size to 20
    GuiSetStyle(DEFAULT, TEXT_SIZE, 40);

    while (!WindowShouldClose())
    {
        // std::cout<< gameEnd <<std::endl;

        // update music
        UpdateMusicStream(music); 

        // manage scenes
        switch (currentScreen) {
            case TITLE:
            {
                // there is nothing to load here...
                
            } break;
            case LEVEL_SELECT:
            {
                // there is nothing to load here...
                score = 0;
                lvl1.resetAll(1, leftFlipper, rightFlipper);
                lvl2.resetAll(2, leftFlipper, rightFlipper);
                gameEnd = false;

            } break;
            case LEVEL_1:
            {
                // set up all the physics and logic stuff here
                score = LoadGame(score, accumulator, lvl1, chain, leftFlipper, rightFlipper);
                if (gameEnd) { EndGame(); }
                
            } break;
            case LEVEL_2:
            {
                // set up all the physics and logic stuff here
                score = LoadGame(score, accumulator, lvl2, chain, leftFlipper, rightFlipper);
                if (gameEnd) { EndGame(); }
            } break;
            default: break;
        }

        // if (gameClear) { PlaySound(sfx[4]); gameClear = false; }
        // if (gameOver) { PlaySound(sfx[5]); gameOver = false; }

        // ---- Draw into the canvas ----
        BeginTextureMode(canvas);
        ClearBackground(Color{20, 20, 40, 255});

        // draw based on your scene
         switch(currentScreen)
        {
            case TITLE:
            {
                // std::cout << "Drawing Title...\n";
                // TODO: Draw TITLE screen here!
                if (GuiButton({ WINDOW_WIDTH/2-150, WINDOW_HEIGHT/2, 300, 100 }, "P L A Y")) {
                    currentScreen = LEVEL_SELECT;
                }
                
                lvl0.Draw();

            } break;
            case LEVEL_SELECT:
            {
                // draw button for level 1... but it's just 1 level so far so
                DrawText("SELECT LEVEL", WINDOW_WIDTH/2-150, WINDOW_HEIGHT/2-100, 40, WHITE);
                if (GuiButton({ WINDOW_WIDTH/2-150, WINDOW_HEIGHT/2, 300, 100 }, "L E V E L   1")) {
                    currentScreen = LEVEL_1;
                }

                if (GuiButton({ WINDOW_WIDTH/2-150, WINDOW_HEIGHT/2+200, 300, 100 }, "L E V E L   2")) {
                    currentScreen = LEVEL_2;
                }

                 if (GuiButton({ WINDOW_WIDTH/2-150, WINDOW_HEIGHT/2-400, 300, 100 }, "H O M E")) {
                    currentScreen = TITLE;
                }

                

            } break;
            case LEVEL_1:
            {
                // TODO: Draw GAMEPLAY screen here!
                // DrawGame(world, objects, get_score, chain);
                DrawGame(lvl1.world, score, chain, lvl1, leftFlipper, rightFlipper, timer);
                lvl1.Draw();
            } break;
            case LEVEL_2:
            {
                // TODO: Draw GAMEPLAY screen here!
                // DrawGame(world, objects, get_score, chain);
                DrawGame(lvl2.world, score, chain, lvl2, leftFlipper, rightFlipper, timer);
                lvl2.Draw();
            } break;
            default: break;
        }

        // std::cout<<lvl0.is_level<<std::endl;
        // std::cout<<lvl1.is_level<<std::endl;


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

    // for (GameObject* obj : objects) delete obj;
    for (Texture2D tex : textures) UnloadTexture(tex);
    lvl0.UnloadEverything();
    lvl1.UnloadEverything();
    lvl2.UnloadEverything();
    // UnloadTexture(bumperTexture);
    // if (aliceTexture.id != 0) UnloadTexture(aliceTexture);
    // if (bobTexture.id != 0) UnloadTexture(bobTexture);
    // if (pinballTexture.id != 0) UnloadTexture(pinballTexture);
    UnloadRenderTexture(canvas);
    UnloadMusicStream(music);  
    for (Sound s : sfx) UnloadSound(s);
    CloseAudioDevice();        
    CloseWindow();
    return 0;
}
