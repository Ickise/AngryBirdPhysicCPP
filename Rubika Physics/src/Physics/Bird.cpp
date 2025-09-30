#include "Bird.h"
#include "../Graphics.h"

Bird::Bird(const Shape& shape, float x, float y, float mass, float restitution)
    : Body(shape, x, y, mass)
{
    this->restitution = restitution;
    detectsCollision = true;
}

void Bird::Launch(const Vec2& force) {
    if (m_isLaunched) return;

    ClearForces();
    detectsCollision = true;
    m_isLaunched = true;

    ApplyImpulse(force);
}


void Bird::Update(float deltaTime)
{
    if (!m_isLaunched) return;

    Body::Update(deltaTime);
}