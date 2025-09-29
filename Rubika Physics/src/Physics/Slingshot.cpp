#include "Slingshot.h"
#include "Bird.h"
#include "../Graphics.h"
#include <cmath>

Slingshot::Slingshot(Bird* bird, float maxRange, float maxStretch, float strength, Vec2 initialPosition, Vec2 anchorRight, Vec2 anchorLeft, float cableWidth)
{
    m_bird = bird;
    m_strength = strength;
    m_initialPosition = initialPosition;
    m_anchorRight = anchorRight;
    m_anchorLeft = anchorLeft;
    m_cableWidth = cableWidth;
}

Slingshot::~Slingshot()
{}

void Slingshot::Init()
{
    
}

void Slingshot::Update(float deltaTime)
{
    HandleBird();
    DrawCables();
}

void Slingshot::StartDragging()
{
    m_bird->mass = 0;
    m_bird->m_isDragged = true;
    m_isDragging = true;
}

void Slingshot::Drag(int x, int y) {
    Vec2 newPosition = Vec2(x, y);
    Vec2 maxPosition = newPosition - m_initialPosition;

    if (maxPosition.Magnitude() > m_strength)
    {
        newPosition = m_initialPosition + maxPosition.Normalize() * m_strength;
    }

    m_bird->position = newPosition;
}

void Slingshot::LaunchBird()
{
    m_isDragging = false;
    m_bird->m_isDragged = false;
    m_bird->velocity = Vec2(0, 0);
    Vec2 stretch = m_initialPosition - m_bird->position;
    m_bird->Launch(stretch * m_strength);
    m_isLaunching = true;
}

void Slingshot::HandleBird()
{
    if (m_bird->m_isDragged)
    {
        m_bird->velocity = Vec2(0, 0);
    }
}

void Slingshot::DrawCables()
{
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

    drawLine(m_anchorLeft, m_initialPosition, 0xFF000000);
    drawLine(m_anchorRight, m_initialPosition, 0xFF000000);
    drawLine(m_initialPosition, m_initialPosition, 0xFFFF0000);
}