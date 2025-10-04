#pragma once

#include "Body.h"
#include <string>
#include "World.h"

class Bird;
class Pig;
class BreakableWall;

class EntityFactory {
public:
    static Body* CreateCircle(float radius, float x, float y, float mass, float restitution, const std::string& texturePath);
    static Body* CreateBox(float width, float height, float x, float y, float mass, float restitution, const std::string& texturePath);

    static Bird* CreateBird(float x, float y, float mass, float restitution, float radius, const std::string& texturePath);
    static Pig* CreatePig(float x, float y, float mass, float restitution, float radius, float maxHp, World* world);
    static BreakableWall* CreateBreakableWall(World* world, float x, float y, float width, float height, float mass, float restitution, float maxHp);
    
    static void CreateWoodBox(World* world, float x, float y, float width = 50, float height = 50, float mass = 30, float restitution = 0.1f);
    static void CreateRockBox(World* world, float x, float y, float width = 50, float height = 50, float mass = 50, float restitution = 0.2f);
    static void CreateWoodBridge(World* world, float x, float y, float width = 100, float height = 20, float mass = 20, float restitution = 0.1f);
    static void CreateRockBridge(World* world, float x, float y, float width = 100, float height = 20, float mass = 40, float restitution = 0.2f);
    static void CreateRockRound(World* world, float x, float y, float radius = 30, float mass = 40, float restitution = 0.2f);
};
