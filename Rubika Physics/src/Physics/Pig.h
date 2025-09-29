#pragma once

#include "Body.h"

class Shape;

class Pig : public Body {
public:
    float m_fMaxHp;
    float m_fCurrentHp;
    bool m_bDefeated = false;

    Pig(const Shape& shape, float x, float y, float mass, float maxHp, float damageThreshold);

    void ApplyAboveThresholdLogic(std::vector<Body*>& bodies) override;

};