#include "LevelLoader.h"
#include "EntityFactory.h"
#include "../Graphics.h"
#include "Bird.h"
#include "Slingshot.h"
#include "Pig.h"

#define BOX_SIZE 50
#define BOX_MASS 30
#define CIRCLE_RADIUS 30
#define BIRD_MASS 30
#define PIG_MASS 50
#define PIG_PATH "assets/angrybirds/pig-1.png"
#define WOODBOX_PATH "assets/angrybirds/wood-box.png"

void LevelLoader::LoadLevel(World* world) {

    std::vector hexagonVertices = {
        Vec2(-50, 0),
        Vec2(-25, -43),
        Vec2(25, -43),
        Vec2(50, 0),
        Vec2(25, 43),
        Vec2(-25, 43)
    };

    PolygonShape* hexagon = new PolygonShape(hexagonVertices);

    Body* hexagonBody = new Body(*hexagon, Graphics::Width() / 2, Graphics::Height() / 2, 20.0f);
    hexagonBody->restitution = 0.4f;
    hexagonBody->SetTexture(WOODBOX_PATH);
    world->AddBody(hexagonBody);
    
    world->AddBody(EntityFactory::CreateBox(Graphics::Width(), 200, Graphics::Width() / 2.0f, Graphics::Height() - 110, 
                                            0.0f, 1.0f, ""));
    world->AddBody(EntityFactory::CreateBox(50, Graphics::Height(), 0, Graphics::Height() / 2.0f - 25, 
                                            0.0f, 0.2f, ""));
    world->AddBody(EntityFactory::CreateBox(50, Graphics::Height(), Graphics::Width(), Graphics::Height() / 2.0f - 25, 
                                            0.0f, 0.2f, ""));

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

    world->AddBody(EntityFactory::CreatePig(Graphics::Width() - 900, Graphics::Height() - 310, PIG_MASS, 0.1f, CIRCLE_RADIUS, 100, world,PIG_PATH));
    world->AddBody(EntityFactory::CreatePig(Graphics::Width() - 960, Graphics::Height() - 310, PIG_MASS, 0.1f, CIRCLE_RADIUS,100, world,PIG_PATH));

    world->AddBody(EntityFactory::CreateBox(BOX_SIZE, BOX_SIZE, Graphics::Width() -900, Graphics::Height() - 250, BOX_MASS, 0.1f, WOODBOX_PATH));
    world->AddBody(EntityFactory::CreateBox(BOX_SIZE, BOX_SIZE, Graphics::Width()- 960, Graphics::Height() - 250, BOX_MASS, 0.1f, WOODBOX_PATH));
}
