#pragma once
#include "Shape.h"

class Bird;

class Slingshot
{
public:
    Bird* m_bird;

    bool m_isLaunching;
    bool m_isDragging;
    
    Slingshot(Bird* bird, float maxRange, float maxStretch, float strength, Vec2 initialPosition, Vec2 anchorRight, Vec2 anchorLeft, float cableWidth);
    ~Slingshot();

    void Init();
    void Update(float deltaTime);
    void StartDragging();
    void Drag(int x, int y);
    void LaunchBird();

private:
    float m_strength;
    float m_maxStrength;

    Vec2 m_initialPosition;
    Vec2 m_anchorRight;
    Vec2 m_anchorLeft;
    
    float m_cableWidth;

    void HandleBird();
    void DrawCables();
};
