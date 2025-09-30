#include "Pig.h"

Pig::Pig(const Shape& shape, float x, float y, float mass, float maxHp, float damageThreshold)
    : Body(shape, x, y, mass) 
{
    m_currentHp = maxHp;
    m_maxHp = maxHp;
}
