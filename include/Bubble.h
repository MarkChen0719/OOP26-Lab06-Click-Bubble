#ifndef BUBBLE_H
#define BUBBLE_H

#include "raylib.h"

class Bubble {
private:
    Vector2 position;
    Vector2 velocity;
    float radius;
    float lifeTime;
    Color color;
    int scoreValue;
    bool alive;

public:
    Bubble(float x, float y, float r, Vector2 speed, Color bubbleColor, int value);
    void Update(float deltaTime);
    void Draw() const;
    bool IsClicked(Vector2 mousePos) const;
    void Pop();
    bool IsAlive() const;
    int GetScoreValue() const;
};

#endif
