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
    SetLaunchedState(true);
    ApplyImpulse(force);
}

void Bird::Update(float deltaTime)
{
    if (m_isLaunched) {
        Body::Update(deltaTime);
    }
}

void Bird::SetLaunchedState(bool launched) {
    m_isLaunched = launched;
    detectsCollision = launched;
}