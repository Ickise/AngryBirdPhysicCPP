#pragma once
#include "Body.h"

class Shape;
class World;

class Pig : public Body
{
public:
    float m_currentHp;
    float m_maxHp;
    bool m_isDefeated = false;

    World* m_world;
    
    Pig(const Shape& shape, float x, float y, float mass, float restitution, float maxHp, World* world);

    void TakeDamage(float damage);
    void UpdateTexture();
};
