// Bird.h
#pragma once
#include "Body.h"

class Bird : public Body
{
public:
    bool m_isLaunched = false;
    bool m_isDragged = false;

    Bird(const Shape& shape, float x, float y, float mass);

    void Launch(Vec2 force);

    void Update(float deltaTime) override;
};
