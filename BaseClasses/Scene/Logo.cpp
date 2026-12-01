#include "raylib.h"
#include "Logo.h"

// Logo::Logo() 
// {
// }

void Logo::setLogo(Vector2 pos, Texture2D tex) {
    position = pos;
    texture = tex;
}

void Logo::Draw() {
    // if (texture.id != 0)
    // {
    //     Rectangle sourceRec = { 0.0f, 0.0f, (float)texture.width, (float)texture.height };
    //     Rectangle logo = { position.x, position.y, 700.0f, 350.0f };
    //     Vector2 origin = { 0.0f, 0.0f };
    //     DrawTexturePro(texture, sourceRec, logo, origin, 0.0f, WHITE);
    // }
    Rectangle sourceRec = { 0.0f, 0.0f, (float)texture.width, (float)texture.height };
    Rectangle logo = { position.x, position.y, 700.0f, 350.0f };
    Vector2 origin = { 0.0f, 0.0f };
    DrawTexturePro(texture, sourceRec, logo, origin, 0.0f, WHITE);
    // DrawRectangle(position.x, position.y, 700.0f, 350.0f, WHITE);

    
}