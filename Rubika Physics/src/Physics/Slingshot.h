#pragma once

#include <vector>

#include "Vec2.h"

class Bird;
class World;

class Slingshot
{
public:
    Slingshot(Bird* bird, float maxRange, float strength, Vec2 initialPosition, Vec2 anchorRight, Vec2 anchorLeft, float cableWidth, World* world);
    ~Slingshot();
    
    void Update(float deltaTime);
    
    void StartDragging();
    void Drag(int x, int y);
    void LaunchBird();

    Bird* m_bird;
    World* m_world;
    
    bool m_isDragging = false;

private:
    void DrawCables();

	float m_maxRange;
    float m_strength;
    float m_cableWidth;

    Vec2 m_initialPosition;
    Vec2 m_anchorRight;
    Vec2 m_anchorLeft;

    std::vector<Vec2> m_previewPoints;
    int m_previewSteps = 60;
    float m_previewDt = 0.05f;

    void RecomputePreview();
};
