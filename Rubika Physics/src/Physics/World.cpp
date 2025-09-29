#include "World.h"
#include "Constants.h"
#include "CollisionDetection.h"
#include "../Graphics.h"
#include <iostream>
//#include "Tnt.h"
#include "Pouch.h"
#include "Pig.h"

World::World(float gravity) {
    G = -gravity;
    std::cout << "World constructor called!" << std::endl;
    UpdatePigCount();
}

World::~World() {
    for (auto body: bodies) {
        delete body;
    }
    std::cout << "World destructor called!" << std::endl;
}

void World::AddBody(Body* body) {
    bodies.push_back(body);
    UpdatePigCount();
}

std::vector<Body*>& World::GetBodies() {
    return bodies;
}

void World::AddForce(const Vec2& force) {
    forces.push_back(force);
}

void World::AddTorque(float torque) {
    torques.push_back(torque);
}

void World::Update(float dt) {

    const int iterationCount = 15;

	// Loop all bodies of the world applying forces
    for (auto body: bodies) {

        if (body->applyGravity) {
            // Apply the weight force to all bodies
            Vec2 weight = Vec2(0.0, body->mass * G * PIXELS_PER_METER * iterationCount);
            body->AddForce(weight);
        }

        // Apply global forces (wind etc.) to all bodies
        for (auto force: forces) {
            body->AddForce(force);
        }

        // Apply global torque (wind etc.) to all bodies
        for (auto torque: torques) {
            body->AddTorque(torque);
        }
    }
    m_pSlingshot->Update(dt);

    for (int i = 0; i < iterationCount; ++i) {
        // Update all the bodies in the world (integrating and transforming vertices)
        for (auto body : bodies) {
            if (!body || body->m_bPendingDelete) continue;
            body->Update(dt / iterationCount);

            if (body->position.x < 0 || body->position.x > Graphics::Width() ||
                body->position.y < 0 || body->position.y > Graphics::Height()) {
                body->m_bPendingDelete = true;
            }
        }
        CheckCollisions();
    }


    bodies.erase(
        std::remove_if(bodies.begin(), bodies.end(),
            [](Body* body) {
                if (body->m_bPendingDelete) {
                    delete body;
                    return true;
                }
                return false;
            }),
        bodies.end()
    );
    UpdatePigCount();

}

void World::CheckCollisions() {

    // Check all the bodies with all other bodies detecting collisions
    for (int i = 0; i <= bodies.size() - 1; i++) {
        for (int j = i + 1; j < bodies.size(); j++) {
            Body* a = bodies[i];
            Body* b = bodies[j];

            a->isColliding = false;
            b->isColliding = false;
        }
    }


    // Check all the bodies with all other bodies detecting collisions
    for (int i = 0; i <= bodies.size() - 1; i++) {
        for (int j = i + 1; j < bodies.size(); j++) {
            Body* a = bodies[i];
            Body* b = bodies[j];

            Contact contact;
            if (CollisionDetection::IsColliding(a, b, contact)) {

                contact.ResolveCollision();

                a->isColliding = true;
                b->isColliding = true;

                Graphics::DrawFillCircle(contact.start.x, contact.start.y, 3, 0xFFFF00FF);
                Graphics::DrawFillCircle(contact.end.x, contact.end.y, 3, 0xFFFFFFFF);
                Graphics::DrawLine(contact.start.x, contact.start.y, contact.start.x + contact.normal.x * 15, contact.start.y + contact.normal.y * 15, 0xFFFFFFFF);

                // Estimate collision "force" using relative velocity along normal
                Vec2 relVel = b->velocity - a->velocity;
                float impactStrength = fabs(relVel.Dot(contact.normal));
                if (impactStrength > a->m_fCollisionThreshold) {
                    a->ApplyAboveThresholdLogic(bodies);
                }
                if (impactStrength > b->m_fCollisionThreshold) {
                    b->ApplyAboveThresholdLogic(bodies);
                }
            }
        }
    }
}

void World::UpdatePigCount() {
    int previousPigCount = m_iPigCount;
    m_iPigCount = 0;
    for (auto body : bodies) {
        if (dynamic_cast<Pig*>(body)) {
            ++m_iPigCount;
        }
    }

    if (m_iPigCount != previousPigCount) {
        std::cout << "Current Pig Count : " << m_iPigCount << std::endl;

        if (m_iPigCount == 0) std::cout << "YOU WIN ! " << std::endl;
    }
}
