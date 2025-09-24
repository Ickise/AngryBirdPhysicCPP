#include "Bird.h"
#include "../Graphics.h"

Bird::Bird(float x, float y, float radius, World* world) {
    body = new Body(CircleShape(radius), x, y, 0);
    body->SetTexture("assets/angrybirds/bird-red.png");
    body->restitution = 0.2f;
    body->friction = 0.5f;

    world->AddBody(body); 
}

Bird::~Bird() {
}

void Bird::StartDrag() {
    dragging = true;
    launched = false;
    body->velocity = Vec2(0, 0);
}

void Bird::DragTo(const Vec2& mousePos, const Vec2& slingshotOrigin, float maxDist) {
    if (!dragging) return;

    Vec2 dir = mousePos - slingshotOrigin;
    float dist = dir.Magnitude();
    if (dist > maxDist) dir = dir.Normalize() * maxDist;

    body->position = slingshotOrigin + dir;
}

void Bird::Release(const Vec2& slingshotOrigin) {
    if (!dragging) return;
    dragging = false;
    launched = true;

    Vec2 launchVector = slingshotOrigin - body->position;
    body->velocity = launchVector * 5.0f;
    body->mass = 1.0f;
}

void Bird::Update(float dt) {
    if (launched) {
        trail.push_back(body->position);
        if (trail.size() > 25) trail.erase(trail.begin());
    }
}

void Bird::Render(bool debug) {
    if (debug) {
    }

    for (auto& p : trail) {
        Graphics::DrawCircle(p.x, p.y, 2, 0 ,0xFFFFFF00);
    }
}
