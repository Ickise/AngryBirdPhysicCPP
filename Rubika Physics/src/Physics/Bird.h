// Bird.h
#pragma once
#include "Body.h"
#include "World.h"
#include "Vec2.h"
#include <vector>

class Bird {
public:
    Bird(float x, float y, float radius, World* world);
    ~Bird();

    void StartDrag();
    void DragTo(const Vec2& mousePos, const Vec2& slingshotOrigin, float maxDist);
    void Release(const Vec2& slingshotOrigin);
    void Update(float dt);
    void Render(bool debug);

    Body* GetBody() { return body; }

private:
    Body* body;
    bool dragging = false;
    bool launched = false;
    std::vector<Vec2> trail;
};
