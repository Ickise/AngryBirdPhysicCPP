#pragma once

#include "Vec2.h"

class Bird;

class Slingshot
{
public:
    Slingshot(Bird* bird, float maxRange, float strength, Vec2 initialPosition, Vec2 anchorRight, Vec2 anchorLeft, float cableWidth);
    ~Slingshot();
    
    void Update(float deltaTime);
    void StartDragging();
    void Drag(int x, int y);
    void LaunchBird();

    Bird* m_bird;

    bool m_isDragging = false;

private:
    void DrawCables();

	float m_maxRange;
    float m_strength;
    float m_cableWidth;

    Vec2 m_initialPosition;
    Vec2 m_anchorRight;
    Vec2 m_anchorLeft;
    
};
