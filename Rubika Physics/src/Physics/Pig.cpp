#include "Pig.h"
#include "../Graphics.h"

Pig::Pig(const Shape& shape, float x, float y, float mass, float restitution, float maxHp, World* world)
    : DamageableBody(shape, x, y, mass, restitution, maxHp, world) {
    SetTexture("assets/angrybirds/pig-1.png");
}

void Pig::UpdateTexture() {
    if (!texture) return;

    if (m_currentHp / m_maxHp <= 0.5f) {
        SetTexture("assets/angrybirds/pig-2.png");
    }
}