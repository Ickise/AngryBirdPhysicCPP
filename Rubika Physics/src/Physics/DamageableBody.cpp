#include "DamageableBody.h"
#include "World.h"

DamageableBody::DamageableBody(const Shape& shape, float x, float y, float mass, float restitution, float maxHp, World* world)
    : Body(shape, x, y, mass), m_world(world), m_maxHp(maxHp), m_currentHp(maxHp), m_isDestroyed(false) {
    this->restitution = restitution;
    detectsCollision = true;
}

void DamageableBody::TakeDamage(float damage) {
    if (m_isDestroyed) return;

    m_currentHp -= damage;
    if (m_currentHp <= 0) {
        m_currentHp = 0;
        m_world->m_score += 100;
        m_isDestroyed = true;
        m_bPendingDelete = true;
    }

    UpdateTexture();
}