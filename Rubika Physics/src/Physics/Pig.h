#pragma once
#include "DamageableBody.h"

class Pig : public DamageableBody {
public:
    Pig(const Shape& shape, float x, float y, float mass, float restitution, float maxHp, World* world);

    void UpdateTexture() override;
};