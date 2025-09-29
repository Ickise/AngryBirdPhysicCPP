#include "Pouch.h"

Pouch::Pouch(const Shape& shape, float x, float y, float mass)
    :Body(shape, x, y, mass) 
{
    SetTexture("assets/angrybirds/rock-round.png");
    restitution = 0;
    m_fInitialMass = mass;
}

void Pouch::Update(float dt)
{
    if (m_bDragged) return;
		
    Body::Update(dt);
}

