#include "Bubble.h"

Bubble::Bubble(float x, float y, float r, Vector2 speed, Color bubbleColor, int value) {
    position = { x, y };
    velocity = speed;
    radius = r;
    lifeTime = 8.0f;
    color = bubbleColor;
    scoreValue = value;
    alive = true;
}

void Bubble::Update(float deltaTime) {
    if (!alive) {
        return;
    }

    position.x += velocity.x * deltaTime;
    position.y += velocity.y * deltaTime;
    lifeTime -= deltaTime;

    if (lifeTime <= 0.0f || position.y + radius < 0.0f) {
        alive = false;
    }
}

void Bubble::Draw() const {
    if (alive) {
        DrawCircleV(position, radius, color);
        DrawCircleLinesV(position, radius, Fade(WHITE, 0.9f));
        DrawCircleV({ position.x - radius * 0.3f, position.y - radius * 0.3f }, radius * 0.22f, Fade(WHITE, 0.65f));
    }
}

bool Bubble::IsClicked(Vector2 mousePos) const {
    if (!alive) return false;

    float dx = mousePos.x - position.x;
    float dy = mousePos.y - position.y;
    return dx * dx + dy * dy <= radius * radius;
}

void Bubble::Pop() {
    alive = false;
}

bool Bubble::IsAlive() const {
    return alive;
}

int Bubble::GetScoreValue() const {
    return scoreValue;
}
