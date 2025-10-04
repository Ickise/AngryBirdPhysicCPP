#pragma once

#include "World.h"
#include <string>

class Body;
class Bird;
class Pig;
class BreakableWall;

class EntityFactory {
public:
    static Body* CreateElement(World* world, const Shape& shape, float x, float y, float mass, float restitution, const std::string& texturePath);

    static Bird* CreateBird(float x, float y, float mass, float restitution, float radius, const std::string& texturePath);
    static Pig* CreatePig(float x, float y, float mass, float restitution, float radius, float maxHp, World* world);
    
    static BreakableWall* CreateBreakableWall(World* world, float x, float y, float width, float height, float mass, float restitution, float maxHp);
};
