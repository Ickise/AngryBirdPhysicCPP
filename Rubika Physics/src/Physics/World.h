#ifndef WORLD_H
#define WORLD_H

#include "./Body.h"
#include <vector>

class Slingshot;

class World {
    private:
        float m_gravity = 9.8;
        std::vector<Body*> bodies;
        std::vector<Vec2> forces;
        std::vector<float> torques;


    public:
        Slingshot* m_slingshot;

        World(float gravity);
        ~World();

        void AddBody(Body* body);
        std::vector<Body*>& GetBodies();

        void AddForce(const Vec2& force);
        void AddTorque(float torque);

        void Update(float dt);

        void CheckCollisions();

        float GetGravity() const { return m_gravity; }
};

#endif
