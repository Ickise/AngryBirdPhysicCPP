#ifndef ENTITYFACTORY_H
#define ENTITYFACTORY_H

#include "Body.h"
#include <string>

class Bird;
class Pig;

class EntityFactory {
public:
    static Body* CreateCircle(float radius, float x, float y, float mass, float restitution, const std::string& texturePath);
    static Body* CreateBox(float width, float height, float x, float y, float mass, float restitution, const std::string& texturePath);

    static Bird* CreateBird(float x, float y, float mass, float restitution, float radius, const std::string& texturePath);
    static Pig* CreatePig(float x, float y, float mass, float restitution, float radius, float maxHp, const std::string& texturePath);
};

#endif
