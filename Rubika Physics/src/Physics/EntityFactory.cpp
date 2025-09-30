#include "EntityFactory.h"

#include "Bird.h"
#include "Pig.h"
#include "World.h"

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
Pig* EntityFactory::CreatePig(float x, float y, float mass, float restitution, float radius, float maxHp, World* world, const std::string& texturePath) {
    Pig* pig = new Pig(CircleShape(radius), x, y, mass, restitution, maxHp, world);
    if (!texturePath.empty()) pig->SetTexture(texturePath.c_str());
    return pig;
}
