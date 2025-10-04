#include "BreakableWall.h"
#include "../Graphics.h"

BreakableWall::BreakableWall(const Shape& shape, float x, float y, float mass, float restitution, float maxHp, World* world)
    : Body(shape, x, y, mass), m_world(world) {
    this->restitution = restitution;
    detectsCollision = true;
    m_currentHp = maxHp;
    m_maxHp = maxHp;
    m_isDestroyed = false;
    SetTexture("assets/angrybirds/wood-plank-solid.png");
}

void BreakableWall::TakeDamage(float damage) {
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

void BreakableWall::UpdateTexture() {
    if (!texture) return;

    if (const float hpRatio = m_currentHp / m_maxHp; hpRatio <= 0.5f) {
        SetTexture("assets/angrybirds/wood-plank-cracked.png");
    }
}