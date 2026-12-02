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
#include "Logo.h"

Level::Level (std::vector<Texture2D> texturesList, int lvl, Chain chain, Flipper* leftFlipper, Flipper* rightFlipper)
    : leftFlipper(leftFlipper), rightFlipper(rightFlipper) {
    textures = texturesList;

    if (lvl == 0) {
        is_level = false;
        // load title screen
        logo.setLogo(Vector2{WINDOW_WIDTH/+20, WINDOW_HEIGHT/2-400}, textures[0]);
    }
    else if (lvl > 0) {
        is_level = true;

        setSetting();
        setParty();
        chain.Init(world);

        objects.push_back(leftFlipper);
        objects.push_back(rightFlipper);
        

        // change bumber positions depending on level
        switch (lvl) {
            case 1:
                setLvlOne();
                break;

            case 2:
                setLvlTwo();
                break;

        }
    }

}


void Level::leftFlipperActivate(bool state) {
    leftFlipper->rotateUp = state;
}

void Level::rightFlipperActivate(bool state) {
    rightFlipper->rotateUp = state;
}

void Level::Draw() {
    for (GameObject* obj : objects)
    {
        if (obj->isActive) obj->Draw();
    }

    if (!is_level) {
        logo.Draw();
    }
}

void Level::UnloadEverything() {
    for (GameObject* obj : objects) delete obj;
    textures.clear();
    world.bumpers.clear();
    world.party.clear();

}


void Level::resetAll(int lvl, Flipper* leftFlipper, Flipper* rightFlipper) {
    objects.clear();
    world.party.clear();
    world.bumpers.clear();
    this->leftFlipper = leftFlipper;
    this->rightFlipper = rightFlipper;

    setSetting();
    setParty();

    objects.push_back(leftFlipper);
    objects.push_back(rightFlipper);

    switch (lvl) {
        case 1:
            setLvlOne();
            break;

        case 2:
            setLvlTwo();
            break;
    }

}

void Level::setSetting() {
    // Floor (end of the level: damages and bounces characters back up)
    objects.push_back(new Floor());

    // Walls
    objects.push_back(new Wall({0, 0}, 20, WINDOW_HEIGHT, DARKGRAY));
    objects.push_back(new Wall({WINDOW_WIDTH - 20, 0}, 20, WINDOW_HEIGHT, DARKGRAY));
    objects.push_back(new Wall({0, WINDOW_HEIGHT - 20}, WINDOW_WIDTH, 20, DARKGRAY));
    objects.push_back(new DiagonalWall({20, leftFlipper->rotPos.y + 130}, leftFlipper->rotPos, 12.0f, DARKGRAY));
    objects.push_back(new DiagonalWall({WINDOW_WIDTH - 20, rightFlipper->rotPos.y + 130}, rightFlipper->rotPos, 12.0f, DARKGRAY));
}

void Level::setParty() {
    // The party (index 0 starts as the head)
    const Vector2 partyStart = Utils::P(0.85f, 0.17f);
    world.party.push_back(new Pinball(partyStart, textures[1]));
    world.party.push_back(new Bob(partyStart, textures[2]));
    world.party.push_back(new Alice(partyStart, textures[3]));
    for (Ball* c : world.party) objects.push_back(c);

    world.party[0]->Reset(); // random starting nudge for the head
}


void Level::setLvlOne() {
    Vector2 bumperPositions[] = {Utils::P(0.70f, 0.65f), Utils::P(0.50f, 0.45f), Utils::P(0.30f, 0.25f)};
    for (Vector2 pos : bumperPositions)
    {
        Bumper* b = new Bumper(pos, 45.0f, 50.0f, textures[4]);
        objects.push_back(b);
        world.bumpers.push_back(b);
    }
}

void Level::setLvlTwo() {
    Vector2 bumperPositions[] = {Utils::P(0.33f, 0.69f), Utils::P(0.67f, 0.69f), Utils::P(0.50f, 0.56f),
                                        Utils::P(0.27f, 0.44f), Utils::P(0.73f, 0.44f)};
    for (Vector2 pos : bumperPositions)
    {
        Bumper* b = new Bumper(pos, 45.0f, 50.0f, textures[4]);
        objects.push_back(b);
        world.bumpers.push_back(b);
    }
}