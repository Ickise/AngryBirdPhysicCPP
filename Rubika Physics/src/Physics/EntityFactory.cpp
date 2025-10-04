#include "EntityFactory.h"

#include "Body.h"
#include "World.h"
#include "Bird.h"
#include "BreakableWall.h"
#include "Pig.h"

Body* EntityFactory::CreateCircle(float radius, float x, float y, float mass, float restitution, const std::string& texturePath) {
    Body* body = new Body(CircleShape(radius), x, y, mass);
    body->restitution = restitution;
    if (!texturePath.empty()) body->SetTexture(texturePath.c_str());
    return body;
}

Body* EntityFactory::CreateBox(float width, float height, float x, float y, float mass, float restitution, const std::string& texturePath) {
    Body* body = new Body(BoxShape(width, height), x, y, mass);
    body->restitution = restitution;
    if (!texturePath.empty()) body->SetTexture(texturePath.c_str());
    return body;
}

Bird* EntityFactory::CreateBird(float x, float y, float mass, float restitution, float radius, const std::string& texturePath) {
    Bird* bird = new Bird(CircleShape(radius), x, y, mass, restitution);
    if (!texturePath.empty()) bird->SetTexture(texturePath.c_str());
    return bird;
}
Pig* EntityFactory::CreatePig(float x, float y, float mass, float restitution, float radius, float maxHp, World* world) {
    Pig* pig = new Pig(CircleShape(radius), x, y, mass, restitution, maxHp, world);
    world->AddBody(pig);
    return pig;
}

BreakableWall* EntityFactory::CreateBreakableWall(World* world, float x, float y, float width, float height, float mass, float restitution, float maxHp) {
    BreakableWall* wall = new BreakableWall(BoxShape(width, height), x, y, mass, restitution, maxHp, world);
    world->AddBody(wall);
    return wall;
}

void EntityFactory::CreateWoodBox(World* world, float x, float y, float width, float height, float mass, float restitution) {
    world->AddBody(CreateBox(width, height, x, y, mass, restitution, "assets/angrybirds/wood-box.png"));
}

void EntityFactory::CreateRockBox(World* world, float x, float y, float width, float height, float mass, float restitution) {
    world->AddBody(CreateBox(width, height, x, y, mass, restitution, "assets/angrybirds/rock-box.png"));
}

void EntityFactory::CreateWoodBridge(World* world, float x, float y, float width, float height, float mass, float restitution) {
    world->AddBody(CreateBox(width, height, x, y, mass, restitution, "assets/angrybirds/wood-bridge-step.png"));
}

void EntityFactory::CreateRockBridge(World* world, float x, float y, float width, float height, float mass, float restitution) {
    world->AddBody(CreateBox(width, height, x, y, mass, restitution, "assets/angrybirds/rock-bridge-anchor.png"));
}

void EntityFactory::CreateRockRound(World* world, float x, float y, float radius, float mass, float restitution) {
    world->AddBody(CreateCircle(radius, x, y, mass, restitution, "assets/angrybirds/rock-round.png"));
}
