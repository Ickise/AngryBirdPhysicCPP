#include "../Graphics.h"
#include "Slingshot.h"
#include "Constants.h"
#include "World.h"
#include "Bird.h"
#include <cmath>

Slingshot::Slingshot(Bird* bird, float maxRange, float strength, Vec2 initialPosition, Vec2 anchorRight, Vec2 anchorLeft, float cableWidth, World* world)
    : m_world(world)
{
    m_bird = bird;
    m_maxRange = maxRange;
    m_strength = strength;
    m_initialPosition = initialPosition;
    m_anchorRight = anchorRight;
    m_anchorLeft = anchorLeft;
    m_cableWidth = cableWidth;
    m_world = world;
}

Slingshot::~Slingshot()
{}

void Slingshot::Update(float deltaTime)
{
    DrawCables();

    if (m_isDragging && !m_bird->m_isLaunched) {
        for (auto &p : m_previewPoints) {
            Graphics::DrawFillRect((int)p.x, (int)p.y, 4, 4, 0xAAFF6600);
        }
    }
}

void Slingshot::StartDragging()
{
    m_bird->applyGravity = false;
    m_bird->detectsCollision = false;
    m_bird->velocity = Vec2(0,0);
    m_bird->m_isDragged = true;
    m_isDragging = true;

    RecomputePreview();
}

void Slingshot::Drag(int x, int y) {
    if (!m_bird || !m_isDragging) return;
    
    Vec2 newPosition = Vec2(x, y);
    Vec2 maxPosition = newPosition - m_initialPosition;

    if (maxPosition.Magnitude() > m_maxRange)
    {
        newPosition = m_initialPosition + maxPosition.Normalize() * m_maxRange;
    }

    m_bird->position = newPosition;
    m_bird->velocity = Vec2(0,0);

    RecomputePreview();
}

void Slingshot::LaunchBird()
{
    if (!m_bird || m_bird->m_isLaunched) return;

    m_bird->applyGravity = true;
    m_bird->detectsCollision = true;
    m_bird->m_isDragged = false;
    
    Vec2 launchVector = m_initialPosition - m_bird->position;
    launchVector.x *= 0.8f;  
    launchVector.y *= 1.2f;

    Vec2 impulse = launchVector * m_strength;
    m_bird->Launch(impulse);
    
    m_previewPoints.clear();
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
}

void Slingshot::RecomputePreview()
{
    m_previewPoints.clear();
    if (!m_bird || !m_isDragging || !m_world) return;

    Vec2 launchVector = m_initialPosition - m_bird->position;
    launchVector.x *= 0.8f;
    launchVector.y *= 1.2f;

    Vec2 impulse = launchVector * m_strength;

    Vec2 initVel = m_bird->velocity + impulse * m_bird->invMass;
    
    float gravity_px = m_world->GetGravity() * PIXELS_PER_METER;

    Vec2 simPos = m_bird->position;
    Vec2 simVel = initVel;

    for (int i = 0; i < m_previewSteps; ++i) {
        simVel.y += gravity_px * m_previewDt;
        simPos += simVel * m_previewDt;
        m_previewPoints.push_back(simPos);
    }
}