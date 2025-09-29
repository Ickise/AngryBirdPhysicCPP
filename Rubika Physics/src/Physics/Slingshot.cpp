#include "Slingshot.h"
#include "Pouch.h"
#include "Bird.h"
#include "../Graphics.h"
#include <cmath>
#include <iostream>

Slingshot::Slingshot(Pouch* pouch, Bird* bird, float maxStretch, float strength, float resistance, Vec2 initialPos, Vec2 anchorRight, Vec2 anchorLeft, float cableWidth)
{
	m_pPouch = pouch;
	m_pBird = bird;
	m_fMaxStretch = maxStretch;
	m_fStrength = strength;
	m_fResistance = resistance;
	m_vInitialPosition = initialPos;
	m_vAnchorRight = anchorRight;
	m_vAnchorLeft = anchorLeft;
    m_fCableWidth = cableWidth;
}

Slingshot::~Slingshot()
{}

void Slingshot::Init() 
{
    m_pPouch->mass += m_pBird->mass;
}

void Slingshot::Update(float dt)
{
    HandlePouch();
    HandleBird();
    DrawCables();
}

void Slingshot::StartDragging()
{
    m_pPouch->mass = 0;
    m_pPouch->m_bDragged = true;
    m_pPouch->detectsCollision = false;
    m_bDragging = true;
}

void Slingshot::Drag(int x, int y) {
    Vec2 newPosition = Vec2(x, y);
    Vec2 maxPosition = newPosition - m_vInitialPosition;

    if (maxPosition.Magnitude() > m_fMaxStretch)
    {
        newPosition = m_vInitialPosition + maxPosition.Normalize() * m_fMaxStretch;
    }

    m_pPouch->position = newPosition;
}

void Slingshot::LaunchBird()
{
    m_bDragging = false;
    m_pPouch->m_bDragged = false;
    m_pPouch->velocity = Vec2(0, 0);
    Vec2 forceDirection = m_vInitialPosition - m_pBird->position;
    m_pBird->Launch(forceDirection * m_fStrength);
    m_pPouch->mass = m_pPouch->m_fInitialMass;
    m_bLaunched = true;
}

void Slingshot::HandlePouch()
{
    Vec2 springStrength = this->m_vInitialPosition - m_pPouch->position;
	Vec2 scaledTension = springStrength * m_fResistance;
    Vec2 dampedV = m_pPouch->velocity * -1000;

	m_pPouch->AddForce(scaledTension + dampedV);
}

void Slingshot::HandleBird() {
    if (!m_pBird->m_bLaunched) {
        m_pBird->position = m_pPouch->position;
    }
}

void Slingshot::DrawCables()
{
    if (!m_pPouch) return;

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

            Graphics::DrawFillRect(px, py, static_cast<int>(m_fCableWidth), static_cast<int>(m_fCableWidth), col);
        }
    };

    drawLine(m_vAnchorLeft, m_pPouch->position, 0xFF000000);
    drawLine(m_vAnchorRight, m_pPouch->position, 0xFF000000);
    drawLine(m_vInitialPosition, m_pPouch->position, 0xFFFF0000);
}
