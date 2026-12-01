#pragma once
#include "raylib.h"

// Level size. The world is Y-UP; Utils::WorldToScreen() flips it for drawing.
const int WINDOW_WIDTH = 750;
const int WINDOW_HEIGHT = 1300;
const float FPS = 60;
const float TIMESTEP = 1.0f / 120.0f;       // fixed physics step
const Vector2 GRAVITY = {0, -900};          // negative because Y is up
const float ELASTICITY_COEFFICIENT = 1.0f;  // 1.0 = perfect elastic, 0.0 = perfect inelastic
const float RESTING_SPEED = 20.0f;          // approach speeds below this don't bounce (stops jitter)
const float MAX_SPEED = 1500.0f;

// Path of the bumper art, relative to the folder you run the game from
const char* const BUMPER_TEXTURE_PATH = "Textures/Boss.png";
const char* const ALICE_TEXTURE_PATH = "Textures/Alice.png";
const char* const BOB_TEXTURE_PATH = "Textures/Bob.png";
const char* const PINBALL_TEXTURE_PATH = "Textures/Pinball.png";
const char* const LOGO_TEXTURE_PATH = "Textures/Logo.png";

// Path of the sounds
const char* const MUSIC_PATH = "Sound/music.mp3";
const char* const HIT_SFX_PATH = "Sound/hit.wav";
const char* const DMG_SFX_PATH = "Sound/dmg.wav";
const char* const SKILL_SFX_PATH = "Sound/skill.wav";
const char* const HEAL_SFX_PATH = "Sound/heal.wav";
const char* const WIN_SFX_PATH = "Sound/win.wav";
const char* const LOSE_SFX_PATH = "Sound/lose.mp3";




