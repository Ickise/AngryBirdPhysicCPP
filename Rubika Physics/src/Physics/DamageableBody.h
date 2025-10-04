#pragma once
#include "Body.h"

class World;

class DamageableBody : public Body {
public:
    DamageableBody(const Shape& shape, float x, float y, float mass, float restitution, float maxHp, World* world);
    
    void TakeDamage(float damage);
    
    virtual void UpdateTexture() = 0;

protected:
    float m_currentHp;
    float m_maxHp;
    
    bool m_isDestroyed;
    
    World* m_world;
};