#include "BreakableWall.h"
#include "../Graphics.h"

BreakableWall::BreakableWall(const Shape& shape, float x, float y, float mass, float restitution, float maxHp, World* world)
    : DamageableBody(shape, x, y, mass, restitution, maxHp, world) {
    SetTexture("assets/angrybirds/wood-plank-solid.png");
}

void BreakableWall::UpdateTexture() {
    if (!texture) return;

    if (m_currentHp / m_maxHp <= 0.5f) {
        SetTexture("assets/angrybirds/wood-plank-cracked.png");
    }
}