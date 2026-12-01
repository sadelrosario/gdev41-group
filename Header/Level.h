#pragma once
#include "raylib.h"
#include "Flipper.h"
#include "Chain.h"
#include "Logo.h"
#include "World.h"

class Level
{
public:
    Level(std::vector<Texture2D> textures, int lvl, Chain chain, Flipper* leftFlipper, Flipper* rightFlipper);
    
    void Draw();
    void leftFlipperActivate(bool state);
    void rightFlipperActivate(bool state);
    void UnloadEverything();
    void resetAll(int lvl, Flipper* leftFlipper, Flipper* rightFlipper);
    void setSetting();
    void setParty();
    void setLvlOne();
    void setLvlTwo();

    std::vector<GameObject*> objects;
    Flipper* leftFlipper; 
    Flipper* rightFlipper; 
    // Chain chain;
    bool is_level;
    Logo logo;
    World world;
    std::vector<Texture2D> textures;
};