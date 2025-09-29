#pragma once
#include "Body.h"
class Pouch : public Body
{
public:

    float m_fInitialMass;
    Pouch(const Shape& shape, float x, float y, float mass);

    bool m_bDragged = false;


    void Update(float dt) override;
};

