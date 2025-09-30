#pragma once
#include "Body.h"

class Shape;

class Pig : public Body
{
public:
    float m_currentHp;
    float m_maxHp;
    bool m_isDefeated = false;

    Pig(const Shape& shape, float x, float y, float mass, float restitution, float maxHp);

    void TakeDamage(float damage);
    void UpdateTexture();
};
