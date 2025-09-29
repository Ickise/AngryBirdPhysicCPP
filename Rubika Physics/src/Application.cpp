#include "Application.h"

#include <iostream>

#include "./Physics/Constants.h"
#include "./Physics/Force.h"
#include "./Physics/Bird.h"
#include "./Graphics.h"
#include <SDL.h>
#include <SDL_image.h>

#include "Physics/Slingshot.h"

#define CIRCLE_RADIUS 30

bool Application::IsRunning() {
    return running;
}

///////////////////////////////////////////////////////////////////////////////
// Setup function (executed once in the beginning of the simulation)
///////////////////////////////////////////////////////////////////////////////
void Application::Setup() {
    running = Graphics::OpenWindow();

    SDL_Surface* surface = IMG_Load("assets/angrybirds/background.png");
    m_backgroundTexture = SDL_CreateTextureFromSurface(Graphics::renderer, surface);

    SDL_FreeSurface(surface);
    
    // Create a physics world with gravity of -9.8 m/s2
    world = new World(-9.8);

    Bird* bird = new Bird(CircleShape(CIRCLE_RADIUS), 335, 660, 30);
    world->AddBody(bird);

    world->m_slingshot = new Slingshot(bird, 150.f, 200.f, 5000.f, Vec2(335, 660), Vec2(300, 655), Vec2(365, 660), 10.f);
    world->m_slingshot->Init();
    
    // Add a floor and walls to contain objects
    Body* floor = new Body(BoxShape(Graphics::Width(), 200), Graphics::Width() / 2.0, Graphics::Height() - 180, 0.0);
    Body* leftWall = new Body(BoxShape(50, Graphics::Height()), 0, Graphics::Height() / 2.0 - 25, 0.0);
    Body* rightWall = new Body(BoxShape(50, Graphics::Height()), Graphics::Width(), Graphics::Height() / 2.0 - 25, 0.0);
    
    floor->restitution = 1.0;
    leftWall->restitution = 0.2;
    rightWall->restitution = 0.2;
    world->AddBody(floor);
    world->AddBody(leftWall);
    world->AddBody(rightWall);
}

///////////////////////////////////////////////////////////////////////////////
// Input processing
///////////////////////////////////////////////////////////////////////////////
void Application::Input() {
    SDL_Event event;
    
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_QUIT:
                running = false;
                break;
			case SDL_KEYDOWN:
                if (event.key.keysym.sym == SDLK_ESCAPE)
                    running = false;
                if (event.key.keysym.sym == SDLK_d)
                    debug = !debug;
                if (event.key.keysym.sym == SDLK_SPACE) 
                {
                world->m_slingshot->m_bird = new Bird(CircleShape(CIRCLE_RADIUS), 335, 660, 20);
                world->AddBody(world->m_slingshot->m_bird);
                world->m_slingshot->m_isLaunching = false;
                 }
                if (event.key.keysym.sym == SDLK_r)
                Reset();
                break;
            case SDL_MOUSEBUTTONDOWN:
                if (event.button.button == SDL_BUTTON_LEFT) {
                    int x, y;
                    SDL_GetMouseState(&x, &y);
                    float d = (Vec2(x, y) - world->m_slingshot->m_bird->position).Magnitude();
                    CircleShape* bird = (CircleShape*)world->m_slingshot->m_bird->shape;
                    if (d < bird->radius && !world->m_slingshot->m_bird->m_isLaunched) {
                        world->m_slingshot->StartDragging();
                    }

                }
            break;
        case SDL_MOUSEBUTTONUP:
            if (event.button.button == SDL_BUTTON_LEFT) {
                int x, y;
                SDL_GetMouseState(&x, &y);
                if (world->m_slingshot->m_isDragging && !world->m_slingshot->m_isLaunching) {
                    world->m_slingshot->LaunchBird();
                }

            }
            break;
        case SDL_MOUSEMOTION:
            int x, y;
            SDL_GetMouseState(&x, &y);
            if (world->m_slingshot->m_isDragging && !world->m_slingshot->m_isLaunching) {
                world->m_slingshot->Drag(x, y);
            }
            break;
        }
    }
}

///////////////////////////////////////////////////////////////////////////////
// Update function (called several times per second to update objects)
///////////////////////////////////////////////////////////////////////////////
void Application::Update() {
    Graphics::ClearScreen(0xFF222222);

    
    // Wait some time until the reach the target frame time in milliseconds
    static int timePreviousFrame;
    int timeToWait = MILLISECS_PER_FRAME - (SDL_GetTicks() - timePreviousFrame);
    if (timeToWait > 0)
        SDL_Delay(timeToWait);

    // Calculate the deltatime in seconds
    float deltaTime = (SDL_GetTicks() - timePreviousFrame) / 1000.0f;
    if (deltaTime > 0.016)
        deltaTime = 0.016;

    // Set the time of the current frame to be used in the next one
    timePreviousFrame = SDL_GetTicks();

    // Update world bodies (integration, collision detection, etc.)
    world->Update(deltaTime);
}

///////////////////////////////////////////////////////////////////////////////
// Render function (called several times per second to draw objects)
///////////////////////////////////////////////////////////////////////////////
void Application::Render() {
    Graphics::ClearScreen(0xFF222222);

    Graphics::DrawTexture(Graphics::Width() / 2.0, Graphics::Height() / 2.0, Graphics::Width(), Graphics::Height(), 0, m_backgroundTexture);
    // Draw all bodies
    for (auto body: world->GetBodies()) {
        if (body->shape->GetType() == CIRCLE) {
            CircleShape* circleShape = (CircleShape*) body->shape;
            if (!debug && body->texture) {
                Graphics::DrawTexture(body->position.x, body->position.y, circleShape->radius * 2, circleShape->radius * 2, 0, body->texture);
            } else {
                Graphics::DrawCircle(body->position.x, body->position.y, circleShape->radius, 0, body->isColliding ? 0xFF0000FF : 0xFF00FF00);
            }
        }
        if (body->shape->GetType() == BOX) {
            BoxShape* boxShape = (BoxShape*) body->shape;
            if (!debug && body->texture) {
                Graphics::DrawTexture(body->position.x, body->position.y, boxShape->width, boxShape->height, body->rotation, body->texture);
            } else {
                if (body->isColliding)
                {
                    Graphics::DrawPolygon(body->position.x, body->position.y, boxShape->worldVertices, 0xFFFF0000);
                }
                else
                {
                    Graphics::DrawPolygon(body->position.x, body->position.y, boxShape->worldVertices, 0xFF00FF00);
                }
              
            }
        }
        if (body->shape->GetType() == POLYGON) {
            PolygonShape* polygonShape = (PolygonShape*) body->shape;
            if (!debug) {
                Graphics::DrawFillPolygon(body->position.x, body->position.y, polygonShape->worldVertices, 0xFF444444);
            } else {
                Graphics::DrawPolygon(body->position.x, body->position.y, polygonShape->worldVertices, 0xFF00FF00);
            }
        }
    }
    Graphics::RenderFrame();
}

///////////////////////////////////////////////////////////////////////////////
// Destroy function to delete objects and close the window
///////////////////////////////////////////////////////////////////////////////
void Application::Destroy() {
    delete world;
    Graphics::CloseWindow();
}

void Application::Reset() {
    delete world;

    world = new World(-9.8);

    Bird* bird = new Bird(CircleShape(CIRCLE_RADIUS), 335, 660, 30);
    world->AddBody(bird);

    world->m_slingshot = new Slingshot(bird, 150.f, 200.f, 5000.f, Vec2(335, 660), Vec2(300, 655), Vec2(365, 660), 10.f);
    world->m_slingshot->Init();
}
