#ifndef WORLD_H
#define WORLD_H

#include "./Body.h"
#include <vector>

class Slingshot;

class World {
    public:
        World(float gravity);
        ~World();

        Slingshot* m_slingshot;

        void AddBody(Body* body);
        std::vector<Body*>& GetBodies();

        void AddForce(const Vec2& force);
        void AddTorque(float torque);

        void Update(float dt);

        void CheckCollisions();

        float GetGravity() const { return m_gravity; }

        int m_score = 0;

private:
    float m_gravity = 9.8;
    std::vector<Body*> bodies;
    std::vector<Vec2> forces;
    std::vector<float> torques;
};

#endif
