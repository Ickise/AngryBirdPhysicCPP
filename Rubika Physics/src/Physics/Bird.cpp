#include "Bird.h"

#include <iostream>

Bird::Bird(const Shape& shape, float x, float y, float mass)
    :Body(shape, x, y, mass)
{
    SetTexture("assets/angrybirds/bird-red.png");
    restitution = 0.2f;
    detectsCollision = false;
}

void Bird::Launch(Vec2 force)
{
    sumForces = Vec2(0, 0);
    m_bLaunched = true;
    detectsCollision = true;
    ApplyImpulse(force);
}

void Bird::Update(float dt)
{
    if (!m_bLaunched) return;
		
    Body::Update(dt);
}
