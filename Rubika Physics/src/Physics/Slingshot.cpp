#include "Slingshot.h"
#include "Bird.h"
#include "../Graphics.h"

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
    if (stretch.Magnitude() > m_strength)
    {
        stretch = stretch.Normalize() * m_strength;
    }
    Vec2 launchForce = stretch * m_strength;
    m_bird->Launch(launchForce);
    m_bird->mass = 1.0f; // Reset the mass to its original value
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
    // Right cable
    Graphics::DrawLine(m_anchorRight.x, m_anchorRight.y, m_bird->position.x + m_cableWidth / 2, m_bird->position.y, m_cableWidth);

    // Left cable
    Graphics::DrawLine(m_anchorLeft.x, m_anchorLeft.y, m_bird->position.x - m_cableWidth / 2, m_bird->position.y, m_cableWidth);
}