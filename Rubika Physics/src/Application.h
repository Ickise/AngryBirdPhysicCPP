#ifndef APPLICATION_H
#define APPLICATION_H

#include "./Graphics.h"
#include "./Physics/World.h"
#include <vector>
#include "Physics/Pig.h"

class Application {
private:
    bool debug = false;
    bool running = false;
    World* world;
    SDL_Texture* backgroundTexture;

public:
    Application() = default;
    ~Application() = default;
    bool IsRunning();
    void Setup();
    void Input();
    void Update();
    void Render();
    void Destroy();
    void Reset();
         
private:
    void LevelDesign();

    Body* CreateCircle(float radius, float x, float y, float mass, float restitution, const char* textureName);
    Body* CreateBox(float width, float height, float x, float y, float mass, float restitution, const char* textureName);
    //Tnt* CreateTnt(float width, float height, float x, float y, float mass, float restitution, float radius, float strength, float threshold);
    Pig* CreatePig(float radius, float x, float y, float mass, float restitution, float threshold);

};

#endif
