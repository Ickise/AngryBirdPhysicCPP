#include "Pig.h"
#include "Shape.h"
#include <iostream>

Pig::Pig(const Shape& shape, float x, float y, float mass, float maxHp, float threshold)
    : Body(shape, x, y, mass, threshold) {
    m_fMaxHp = maxHp;
    m_fCurrentHp = maxHp;
}

void Pig::ApplyAboveThresholdLogic(std::vector<Body*>& bodies)
{
    if (m_bDefeated) return;

    m_fCurrentHp--;

    if (m_fCurrentHp <= m_fMaxHp * 0.5f) 
    {
        SetTexture("assets/angrybirds/pig-2.png");
    }

    if (m_fCurrentHp <= 0.0f) {
        m_fCurrentHp = 0.0f;
        m_bDefeated = true;
        m_bPendingDelete = true;
    }
}