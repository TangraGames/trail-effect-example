# Trail Effect — raylib

A bouncing square that leaves a fading trail behind it, implemented in C using raylib.

---

## How It Works

A `RenderTexture2D` is used to accumulate the player's position over time. Instead of clearing the texture each frame, a semi-transparent rectangle is drawn over it, causing older frames to gradually fade out.

```text
Each frame:
  1. Draw a semi-transparent overlay on the player texture  →  fades previous content
  2. Draw the player on the player texture                  →  adds new position
  3. Blit the player texture to the screen                 →  composite result
```

---

## Trail Effect Approaches

### 1. Persistent Render Texture *(current)*

Draw a semi-transparent overlay each frame instead of clearing the texture. Previous frames fade exponentially.

```c
BeginTextureMode(playerTexture);
    // Instead of ClearBackground(), draw a fading overlay:
    DrawRectangle(0, 0, screenWidth, screenHeight, (Color){ 25, 25, 25, 10 });
    DrawRectangleV(player.position, player.size, RAYWHITE);
EndTextureMode();
```

| | |
|---|---|
| **Pros** | Simple, GPU-friendly, no extra memory |
| **Cons** | Fade is exponential — trail never fully disappears |

---

### 2. History Buffer (Circular Array)

Store the last N positions and draw each with decreasing alpha. Gives precise, linear control over trail length.

```c
#define TRAIL_LENGTH 30
Vector2 trail[TRAIL_LENGTH];
int trailHead = 0;

// Each frame — record position:
trail[trailHead % TRAIL_LENGTH] = player.position;
trailHead++;

// Draw trail (oldest = most transparent):
for (int i = 0; i < TRAIL_LENGTH; i++) {
    float alpha = (float)i / TRAIL_LENGTH;
    Color c = Fade(RAYWHITE, alpha);
    DrawRectangleV(trail[(trailHead - i - 1 + TRAIL_LENGTH) % TRAIL_LENGTH], player.size, c);
}
```

| | |
|---|---|
| **Pros** | Exact trail length, clean end, per-point color/size control |
| **Cons** | Segments can look disconnected at high speed |

---

### 3. Ping-Pong Render Textures

Two render textures alternate each frame. The previous frame is blitted into the current one at reduced alpha before drawing the player.

```c
RenderTexture2D texA = LoadRenderTexture(screenWidth, screenHeight);
RenderTexture2D texB = LoadRenderTexture(screenWidth, screenHeight);
RenderTexture2D *current = &texA, *previous = &texB;

// Each frame:
BeginTextureMode(*current);
    ClearBackground(BLANK);
    // Blit previous frame at reduced alpha to create fade:
    DrawTextureRec(
        previous->texture,
        (Rectangle){ 0, 0, screenWidth, -screenHeight },
        (Vector2){ 0, 0 },
        (Color){ 255, 255, 255, 200 }
    );
    DrawRectangleV(player.position, player.size, RAYWHITE);
EndTextureMode();

// Swap textures:
RenderTexture2D *tmp = current;
current = previous;
previous = tmp;
```

| | |
|---|---|
| **Pros** | Cleaner separation; easy to insert a shader on the blit step |
| **Cons** | Two textures in memory; swap logic adds complexity |

---

### 4. Shader-Based Feedback Loop *(best quality)*

Apply a blur or glow shader when blitting the previous frame into the current one (using ping-pong textures). Produces smooth, blurred trails rather than sharp ghost copies. The included `blur.fs` and `brightness_check.fs` shaders are the starting point for this approach.

```c
Shader blurShader = LoadShader(0, "resources/shaders/blur.fs");

// Each frame — blit previous texture through the blur shader:
BeginTextureMode(*current);
    ClearBackground(BLANK);
    BeginShaderMode(blurShader);
        DrawTextureRec(
            previous->texture,
            (Rectangle){ 0, 0, screenWidth, -screenHeight },
            (Vector2){ 0, 0 },
            (Color){ 255, 255, 255, 200 }
        );
    EndShaderMode();
    DrawRectangleV(player.position, player.size, RAYWHITE);
EndTextureMode();
```

| | |
|---|---|
| **Pros** | Highest quality; smooth/blurred trail; standard post-processing technique |
| **Cons** | Requires GLSL knowledge; most complex to set up |

---

## Comparison

| Method | Trail length control | Fade quality | Complexity | GPU cost |
|---|---|---|---|---|
| Persistent texture *(current)* | Indirect (alpha value) | Exponential decay | Low | Low |
| History buffer | Exact (N frames) | Linear, clean end | Medium | Low |
| Ping-pong textures | Indirect | Configurable per-frame | Medium | Medium |
| Shader feedback | Exact + blurred | Smooth / blurred | High | Medium |

**Recommendation:** For a glowing trail effect, combine ping-pong textures (method 3) with a blur shader (method 4). This is the standard technique used in game post-processing pipelines.

---

## Layering (Drawing Without the Trail Effect)

Only things drawn inside `BeginTextureMode(playerTexture)` accumulate the trail. Anything drawn directly in `BeginDrawing()` is redrawn fresh each frame. Draw order controls layering — earlier = further back.

```c
BeginDrawing();
    ClearBackground(BLACK);

    DrawCircle(400, 300, 40, RED);      // under player — no trail

    DrawTexturePro(playerTexture.texture, ...);  // player trail layer

    DrawFPS(10, 10);                    // on top of everything — no trail
EndDrawing();
```

---

## Build & Run

```bat
./run.bat
```
