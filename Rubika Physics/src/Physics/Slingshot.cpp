#include "Slingshot.h"
#include "Bird.h"
#include "../Graphics.h"
#include <cmath>

Slingshot::Slingshot(Bird* bird, float maxRange, float strength, Vec2 initialPosition, Vec2 anchorRight, Vec2 anchorLeft, float cableWidth)
{
    m_bird = bird;
    m_maxRange = maxRange;
    m_strength = strength;
    m_initialPosition = initialPosition;
    m_anchorRight = anchorRight;
    m_anchorLeft = anchorLeft;
    m_cableWidth = cableWidth;
}

Slingshot::~Slingshot()
{}

void Slingshot::Update(float deltaTime)
{
    DrawCables();
}

void Slingshot::StartDragging()
{
    m_bird->mass = 0.f;
    m_bird->m_isDragged = true;
    m_isDragging = true;
}

void Slingshot::Drag(int x, int y) {
    Vec2 newPosition = Vec2(x, y);
    Vec2 maxPosition = newPosition - m_initialPosition;

    if (maxPosition.Magnitude() > m_maxRange)
    {
        newPosition = m_initialPosition + maxPosition.Normalize() * m_maxRange;
    }

    m_bird->position = newPosition;
}

void Slingshot::LaunchBird()
{
    if (!m_bird || m_bird->m_isLaunched) return;

    m_bird->m_isLaunched = true;
    m_bird->mass = 30.f;
    
    Vec2 launchVector = m_initialPosition - m_bird->position;

    launchVector.x *= 0.8f;  
    launchVector.y *= 1.2f;

    Vec2 impulse = launchVector * m_strength;
    m_bird->ApplyImpulse(impulse);

    m_isDragging = false;
}

void Slingshot::DrawCables()
{
    if (m_bird->m_isLaunched) return;
    
    auto drawLine = [&](const Vec2& a, const Vec2& b, Uint32 col)
    {
        Vec2 dir = b - a;
        float length = std::sqrt(dir.x * dir.x + dir.y * dir.y);
        if (length == 0) return;

        dir.x /= length;
        dir.y /= length;

        for (float i = 0; i < length; i += 1.0f)
        {
            int px = static_cast<int>(a.x + dir.x * i);
            int py = static_cast<int>(a.y + dir.y * i);

            Graphics::DrawFillRect(px, py, static_cast<int>(m_cableWidth), static_cast<int>(m_cableWidth), col);
        }
    };

    drawLine(m_anchorLeft, m_bird->position, 0xFF000000);
    drawLine(m_anchorRight, m_bird->position, 0xFF000000);
    drawLine(m_initialPosition, m_bird->position, 0xFFFF0000);
}