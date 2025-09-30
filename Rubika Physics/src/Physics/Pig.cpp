#include "Pig.h"
#include "World.h"
#include "../Graphics.h"

Pig::Pig(const Shape& shape, float x, float y, float mass, float restitution, float maxHp, World* world)
    : Body(shape, x, y, mass), m_world(world) 
{
    this->restitution = restitution;
    detectsCollision = true;
    m_currentHp = maxHp;
    m_maxHp = maxHp;
    m_isDefeated = false;
}

void Pig::TakeDamage(float damage)
{
    if (m_isDefeated) return;

    m_currentHp -= damage;
    if (m_currentHp <= 0) {
        m_currentHp = 0;
        m_world->m_score += 100;
        m_isDefeated = true;
        m_bPendingDelete = true;
    }

    UpdateTexture();
}

void Pig::UpdateTexture()
{
    if (!texture) return;

    float hpRatio = m_currentHp / m_maxHp;

    if (hpRatio >= 0.5f) {
        SetTexture("assets/angrybirds/pig-1.png");
    }
    else{
        SetTexture("assets/angrybirds/pig-2.png");
    }
}