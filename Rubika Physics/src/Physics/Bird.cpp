#include "Bird.h"
#include "../Graphics.h"

Bird::Bird(const Shape& shape, float x, float y, float mass, float restitution)
    : Body(shape, x, y, mass)
{
    SetTexture("assets/angrybirds/bird-red.png");
    this->restitution = restitution;
    detectsCollision = true;
}

void Bird::Launch(Vec2 force)
{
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