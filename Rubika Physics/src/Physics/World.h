#ifndef WORLD_H
#define WORLD_H

#include "./Body.h"
#include <vector>
#include "Slingshot.h"

class World {
private:
    float G = 9.8;
    std::vector<Body*> bodies;
    std::vector<Vec2> forces;
    std::vector<float> torques;

    int m_iPigCount = 0;

public:
    Slingshot* m_pSlingshot;

    World(float gravity);
    ~World();

    void AddBody(Body* body);
    std::vector<Body*>& GetBodies();

    void AddForce(const Vec2& force);
    void AddTorque(float torque);

    void Update(float dt);

    void CheckCollisions();

    void UpdatePigCount();
    int GetPigCount() const { return m_iPigCount; }
};

#endif
