#include "Pig.h"

Pig::Pig(const Shape& shape, float x, float y, float mass, float restitution, float maxHp)
    : Body(shape, x, y, mass) 
{
    this->restitution = restitution;
    detectsCollision = true;
    m_currentHp = maxHp;
    m_maxHp = maxHp;
}
