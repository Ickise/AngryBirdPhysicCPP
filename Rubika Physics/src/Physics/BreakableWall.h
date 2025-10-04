#include "DamageableBody.h"

class BreakableWall : public DamageableBody {
public:
    BreakableWall(const Shape& shape, float x, float y, float mass, float restitution, float maxHp, World* world);

    void UpdateTexture() override;
};