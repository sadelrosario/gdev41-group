#pragma once
#include "raylib.h"

class Logo
{
public:
    // Logo(Vector2 pos, Texture2D tex);
    void Draw();
    void setLogo(Vector2 pos, Texture2D tex);
    Texture2D texture; 
    Vector2 position;
};