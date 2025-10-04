#include "World.h"
#include "Constants.h"
#include "CollisionDetection.h"
#include "../Graphics.h"
#include "Slingshot.h"
#include <iostream>

#include "Bird.h"
#include "BreakableWall.h"
#include "EntityFactory.h"
#include "Pig.h"

World::World(float gravity) {
    m_gravity = -gravity;
    std::cout << "World constructor called!" << std::endl;
}

World::~World() {
    for (auto body: bodies) {
        delete body;
    }
    std::cout << "World destructor called!" << std::endl;
}

void World::AddBody(Body* body) {
    bodies.push_back(body);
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
        if (body->applyGravity)
        {
            // Apply the weight force to all bodies
            Vec2 weight = Vec2(0.0, body->mass * m_gravity * PIXELS_PER_METER * iterationCount);
            body->AddForce(weight);
        }
        
        // Apply global forces (wind etc.) to all bodies
        for (auto force: forces) {
            body->AddForce(force);
        }

        // Apply global torque (wind etc.) to all bodies
        for (auto torque: torques) {
            std::cout << "TORQUE" << std::endl;
            body->AddTorque(torque);
        }
    }
    m_slingshot->Update(dt);
    Graphics::DrawText("Score: " + std::to_string(m_score), 20, 30, 0xFFFFFFFF);
    
    for (int i = 0; i < iterationCount; i++) {
        // Update all the bodies in the world (integrating and transforming vertices)
        for (auto body: bodies) {
            if (!body || body->m_bPendingDelete) continue;
            body->Update(dt / iterationCount);

            if (body->position.x < 0 || body->position.x > Graphics::Width() ||
                body->position.y < 0 || body->position.y > Graphics::Height()) {
                body->m_bPendingDelete = true;
                if (body == m_slingshot->m_bird) {
                    m_slingshot->m_bird = EntityFactory::CreateBird(Graphics::Width() / 2 - 840, Graphics::Height() / 2 + 150, 30, 0.2f, 30, "assets/angrybirds/bird-red.png");
                    AddBody(m_slingshot->m_bird);
                }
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
}

void World::CheckCollisions() {
    // Check all the bodies with all other bodies detecting collisions
    for (int i = 0; i <= bodies.size() - 1; i++) {
        bodies[i]->isColliding = false;
    }

    // Check all the bodies with all other bodies detecting collisions
    for (int i = 0; i <= bodies.size() - 1; i++) {
        for (int j = i + 1; j < bodies.size(); j++) {
            Body* a = bodies[i];
            Body* b = bodies[j];

            Contact contact;
            if (CollisionDetection::IsColliding(a, b, contact)) {
                // Resolve the collision
                contact.ResolveCollision();
                a->isColliding = true;
                b->isColliding = true;

                Vec2 relativeVelocity = contact.b->velocity - contact.a->velocity;
                float impactForce = fabs(relativeVelocity.Dot(contact.normal));

                if (impactForce > 5.0f) {
                    float damage = impactForce * 0.25f;

                    Pig* pigA = dynamic_cast<Pig*>(a);
                    Pig* pigB = dynamic_cast<Pig*>(b);

                    if (pigA) pigA->TakeDamage(damage);
                    if (pigB) pigB->TakeDamage(damage);
                }

                if (impactForce > 15.0f) {
                    float damage = impactForce * 0.15f;

                    BreakableWall* wallA = dynamic_cast<BreakableWall*>(a);
                    BreakableWall* wallB = dynamic_cast<BreakableWall*>(b);

                    if (wallA) wallA->TakeDamage(damage);
                    if (wallB) wallB->TakeDamage(damage);
                }
                
                Graphics::DrawFillCircle(contact.start.x, contact.start.y, 3, 0xFFFF00FF);
                Graphics::DrawFillCircle(contact.end.x, contact.end.y, 3, 0xFFFFFFFF);
                Graphics::DrawLine(contact.start.x, contact.start.y, contact.start.x + contact.normal.x * 15, contact.start.y + contact.normal.y * 15, 0xFFFFFFFF);
            }
        }
    }
}
