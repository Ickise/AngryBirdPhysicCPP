#include "LevelLoader.h"
#include "EntityFactory.h"
#include "../Graphics.h"
#include "Bird.h"
#include "Slingshot.h"

#define BREAKABLE_WALL_MASS 20
#define ROCK_BOX_MASS 50
#define CIRCLE_RADIUS 30
#define BIRD_MASS 25
#define PIG_MASS 50

void LevelLoader::LoadLevel(World* world) {
    world->AddBody(EntityFactory::CreateBox(Graphics::Width(), 200, Graphics::Width() / 2.0f, Graphics::Height() - 110,
                                            0.0f, 1.0f, ""));
    
    world->AddBody(EntityFactory::CreateBox(50, Graphics::Height(), 0, Graphics::Height() / 2.0f - 25, 
                                            0.0f, 0.2f, ""));
    world->AddBody(EntityFactory::CreateBox(50, Graphics::Height(), Graphics::Width(), Graphics::Height() / 2.0f - 25, 
                                            0.0f, 0.2f, ""));

    std::vector triangleVertices = {
        Vec2(-50, -50), // Bottom-left
        Vec2(50, -50),  // Bottom-right
        Vec2(0, 50)     // Top
    };

    PolygonShape* triangleShape = new PolygonShape(triangleVertices);
    Body* triangleBody = new Body(*triangleShape, Graphics::Width() / 2 - 500, Graphics::Height() - 200, 30);
    triangleBody->SetTexture("assets/angrybirds/wood-triangle.png");
    triangleBody->restitution = 0.7f;
    world->AddBody(triangleBody);
    
    Bird* bird = EntityFactory::CreateBird(Graphics::Width() / 2 - 840, Graphics::Height() / 2 + 150, BIRD_MASS, 0.2f, CIRCLE_RADIUS, "assets/angrybirds/bird-red.png");
    world->AddBody(bird);
    
    world->m_slingshot = new Slingshot(
        (Bird*)bird,
        150.f,
        200.f,
        Vec2(Graphics::Width()/ 2 - 850, Graphics::Height() / 2 + 150),
        Vec2(Graphics::Width() / 2 - 880, Graphics::Height() / 2 + 150),
        Vec2(Graphics::Width() / 2- 800, Graphics::Height() / 2 + 150),
        10.f,
        world
    );
    
    EntityFactory::CreateRockBox(world, Graphics::Width() / 2 - 200, Graphics::Height() - 237, 100, ROCK_BOX_MASS, 50, 0.2f); // Left
    EntityFactory::CreateRockBox(world, Graphics::Width() / 2, Graphics::Height() - 237, 100, 50, ROCK_BOX_MASS, 0.2f); // Middle
    EntityFactory::CreateRockBox(world, Graphics::Width() / 2 + 200, Graphics::Height() - 237, 100, 50, ROCK_BOX_MASS, 0.2f); // Right

    EntityFactory::CreateBreakableWall(world, Graphics::Width() / 2, Graphics::Height() - 280, 400, 20, BREAKABLE_WALL_MASS, 0.1f, 200);  // Bottom
    EntityFactory::CreateBreakableWall(world, Graphics::Width() / 2 - 50, Graphics::Height() - 330, 20, 100, BREAKABLE_WALL_MASS, 0.1f, 200); // Left
    EntityFactory::CreateBreakableWall(world,Graphics::Width() / 2 + 50, Graphics::Height() - 330, 20, 100, BREAKABLE_WALL_MASS, 0.1f, 200); // Right
    EntityFactory::CreateBreakableWall(world,Graphics::Width() / 2, Graphics::Height() - 390, 200, 20, BREAKABLE_WALL_MASS, 0.1f, 200); // Top
    
    EntityFactory::CreatePig(Graphics::Width() / 2, Graphics::Height() - 420, PIG_MASS, 0.1f, CIRCLE_RADIUS, 100, world); // Top
    EntityFactory::CreatePig(Graphics::Width() / 2, Graphics::Height() - 310, PIG_MASS, 0.1f, CIRCLE_RADIUS, 100, world); // Bottom
}
