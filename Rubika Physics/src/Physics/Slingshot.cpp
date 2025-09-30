#include "Slingshot.h"
#include "Bird.h"
#include "../Graphics.h"
#include <cmath>

Slingshot::Slingshot(Bird* bird, float maxRange, float strength, float resistance, Vec2 initialPosition, Vec2 anchorRight, Vec2 anchorLeft, float cableWidth)
{
    m_bird = bird;
    m_maxRange = maxRange;
    m_strength = strength;
    m_resistance = resistance;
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

    if (maxPosition.Magnitude() > m_maxRange)
    {
        newPosition = m_initialPosition + maxPosition.Normalize() * m_maxRange;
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
    Vec2 springStrength = this->m_initialPosition - m_bird->position;
    Vec2 scaledTension = springStrength * m_resistance;
    Vec2 dampedV = m_bird->velocity * -1000;

    m_bird->AddForce(scaledTension + dampedV);

    if (!m_bird->m_isLaunched) {
        m_bird->position = m_bird->position;
    }
}

void Slingshot::DrawCables()
{
    if (!m_bird) return;
    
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