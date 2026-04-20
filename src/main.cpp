#include "raylib.h"
#include "Bubble.h"

#include <algorithm>
#include <vector>

static Color GetRandomBubbleColor() {
    switch (GetRandomValue(0, 4)) {
    case 0:
        return SKYBLUE;
    case 1:
        return PINK;
    case 2:
        return LIME;
    case 3:
        return ORANGE;
    default:
        return VIOLET;
    }
}

static Bubble CreateRandomBubble(int screenWidth, int screenHeight) {
    const float radius = static_cast<float>(GetRandomValue(18, 48));
    const int minY = static_cast<int>(80 + radius);
    const int maxY = screenHeight - static_cast<int>(radius);

    const float x = static_cast<float>(GetRandomValue(static_cast<int>(radius), screenWidth - static_cast<int>(radius)));
    const float y = static_cast<float>(GetRandomValue(minY, maxY));
    const Vector2 speed = {
        static_cast<float>(GetRandomValue(-25, 25)),
        static_cast<float>(GetRandomValue(-45, -10))
    };

    const int value = 10 + static_cast<int>((50.0f - radius) * 0.8f);
    return Bubble(x, y, radius, speed, GetRandomBubbleColor(), value);
}

int main() {
    const int screenWidth = 800;
    const int screenHeight = 450;
    const float gameDuration = 45.0f;
    const float spawnInterval = 0.65f;
    const int maxBubbles = 12;

    InitWindow(screenWidth, screenHeight, "EX06 - Click the Bubble");
    SetTargetFPS(60);

    int score = 0;
    float timeLeft = gameDuration;
    float spawnTimer = 0.0f;
    bool gameOver = false;
    std::vector<Bubble> bubbles;

    while (!WindowShouldClose()) {
        const float deltaTime = GetFrameTime();
        Vector2 mouse = GetMousePosition();

        if (!gameOver) {
            timeLeft -= deltaTime;
            if (timeLeft <= 0.0f) {
                timeLeft = 0.0f;
                gameOver = true;
            }

            spawnTimer -= deltaTime;
            if (spawnTimer <= 0.0f) {
                if (static_cast<int>(bubbles.size()) < maxBubbles) {
                    bubbles.push_back(CreateRandomBubble(screenWidth, screenHeight));
                }
                spawnTimer = spawnInterval;
            }

            for (Bubble& bubble : bubbles) {
                bubble.Update(deltaTime);
            }

            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                for (int i = static_cast<int>(bubbles.size()) - 1; i >= 0; --i) {
                    if (bubbles[i].IsClicked(mouse)) {
                        score += bubbles[i].GetScoreValue();
                        bubbles[i].Pop();
                        break;
                    }
                }
            }

            bubbles.erase(
                std::remove_if(bubbles.begin(), bubbles.end(), [](const Bubble& bubble) {
                    return !bubble.IsAlive();
                }),
                bubbles.end()
            );
        } else if (IsKeyPressed(KEY_R)) {
            score = 0;
            timeLeft = gameDuration;
            spawnTimer = 0.0f;
            gameOver = false;
            bubbles.clear();
        }

        BeginDrawing();
        ClearBackground(Color{ 18, 24, 31, 255 });
        DrawRectangleGradientV(0, 0, screenWidth, screenHeight, Color{ 24, 39, 54, 255 }, Color{ 5, 12, 22, 255 });

        DrawText("Click the Bubble", 24, 20, 30, RAYWHITE);
        DrawText(TextFormat("Score: %d", score), 24, 60, 24, GOLD);
        DrawText(TextFormat("Time: %.1f", timeLeft), 190, 60, 24, RAYWHITE);
        DrawText(TextFormat("Bubbles: %d/%d", static_cast<int>(bubbles.size()), maxBubbles), 345, 60, 24, RAYWHITE);
        DrawText("Pop bubbles before the timer reaches zero.", 24, screenHeight - 34, 20, Fade(RAYWHITE, 0.75f));

        for (const Bubble& bubble : bubbles) {
            bubble.Draw();
        }

        if (gameOver) {
            DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.55f));
            DrawText("GAME OVER", 265, 150, 48, RAYWHITE);
            DrawText(TextFormat("Final Score: %d", score), 296, 210, 28, GOLD);
            DrawText("Press R to restart", 292, 255, 24, RAYWHITE);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
