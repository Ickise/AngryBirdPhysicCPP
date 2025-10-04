#pragma once
#include "Body.h"

class Bird : public Body
{
public:
    Bird(const Shape& shape, float x, float y, float mass, float restitution);

    void Launch(const Vec2& force);

    void Update(float deltaTime) override;
    
    bool m_isLaunched = false;
    bool m_isDragged = false;
    
private:
    void SetLaunchedState(bool launched);
};
