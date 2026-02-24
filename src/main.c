#include "raylib.h"

const int screenWidth = 800;
const int screenHeight = 600;
const Color sceneBackgroundColor = { 25, 25, 25, 255 };
const Color playerBackgroundColor = { 25, 25, 25, 20 };

typedef struct Player {
    Vector2 position;
    Vector2 velocity;
    Vector2 size;
} Player;

void updatePlayerPosition (Player *p, int screenW, int screenH) {
    float x = p->position.x + p->velocity.x;
    float y = p->position.y + p->velocity.y;

    // wrap player position on screen
    // if (x < 0 ) {x = x + (float)screenW;}
    // else if (x > screenW) {x = x - (float)screenW;}

    // if (y < 0 ) {y = y + (float)screenH;}
    // else if (y > screenH) {y = y - (float)screenH;}

    // bounce player off the walls
    if (x < 0 ) {
        x = 0;
        p->velocity.x = -p->velocity.x;
    }

    else if (x > screenW - p->size.x) {
        x = screenW - p->size.x;
        p->velocity.x = -p->velocity.x;
    }

    if (y < 0 ) {
        y = 0;
        p->velocity.y = -p->velocity.y;
    }

    else if (y > screenH - p->size.y) {
        y = screenH - p->size.y;
        p->velocity.y = -p->velocity.y;
    }

    p->position = (Vector2){x, y};
}

int main()
{
    // Tell the window to use vsync and work on high DPI displays
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI | FLAG_MSAA_4X_HINT);
    
    // Enable raylib debug logs
    //SetTraceLogLevel(LOG_DEBUG);
    
    InitWindow(screenWidth, screenHeight, "Trail Effect Example");
    SetTargetFPS(60);

    // Create render textures
    RenderTexture2D sceneTexture = LoadRenderTexture(screenWidth, screenHeight); // Scene texture
    RenderTexture2D playerTexture = LoadRenderTexture(screenWidth, screenHeight); // Player texture

    Player player = {
        .position = (Vector2){screenWidth / 2, screenHeight / 2},
        .velocity = (Vector2){(float) GetRandomValue(-3, 3), (float) GetRandomValue(-3, 3)},
        .size = (Vector2){20.0f, 20.0f}
    };
   
    while (!WindowShouldClose())
    {
        updatePlayerPosition(&player, screenWidth, screenHeight);
        // Render the scene to the scene texture
        // BeginTextureMode(sceneTexture);
        //     ClearBackground(sceneBackgroundColor);
        //     DrawFPS(10, 10); 
        // EndTextureMode();

        // Draw player on separae texture
        BeginTextureMode(playerTexture);
            DrawRectangle(0, 0, screenWidth, screenHeight, playerBackgroundColor);
            DrawRectangleV(player.position, player.size, RAYWHITE);
        EndTextureMode();
    
        // Draw the final result to the screen
        BeginDrawing();
            ClearBackground(BLACK); // Clear the screen with black
            // Draw elements below player
            DrawCircle(screenWidth /2, screenHeight /2, screenHeight / 4, RED);

            // Draw player texture
            DrawTexturePro(
                playerTexture.texture, 
                (Rectangle){ 0, 0, (float)playerTexture.texture.width, (float)-playerTexture.texture.height},
                (Rectangle){ 0, 0, (float)screenWidth, (float)screenHeight},
                (Vector2){ 0, 0 },
                0.0f,
                WHITE);
            
            // Draw objects above the player
            DrawFPS(10, 10);
            DrawCircle(screenWidth /2, screenHeight /2, screenHeight / 8, GREEN);
        EndDrawing();
    }

    // Unload resources
    UnloadRenderTexture(sceneTexture);
    UnloadRenderTexture(playerTexture);

    CloseWindow();

    return 0;
}