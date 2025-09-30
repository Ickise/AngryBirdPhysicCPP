#include "Bird.h"
#include "../Graphics.h"

Bird::Bird(const Shape& shape, float x, float y, float mass)
    : Body(shape, x, y, mass)
{
    SetTexture("assets/angrybirds/bird-red.png");
    restitution = 0.2f;
    detectsCollision = false;
}

void Bird::Launch(Vec2 force)
{
    ClearForces();
    m_isLaunched = true;
    detectsCollision = true;
    ApplyImpulse(force);
}

void Bird::Update(float deltaTime)
{
    if (!m_isLaunched) return;

    Body::Update(deltaTime);
}