#include "Body.h"
#include "World.h"

class BreakableWall : public Body {
public:
    BreakableWall(const Shape& shape, float x, float y, float mass, float restitution, float maxHp, World* world);
    void TakeDamage(float damage);
    void UpdateTexture();

private:
    float m_currentHp;
    float m_maxHp;
    
    bool m_isDestroyed;
    
    World* m_world;
};
