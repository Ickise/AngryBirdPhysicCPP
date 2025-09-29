#include "Application.h"

#include <iostream>

#include "./Physics/Constants.h"
#include "./Physics/Force.h"
#include "./Physics/Bird.h"
#include "./Graphics.h"
#include <SDL.h>
#include <SDL_image.h>

SDL_Texture* m_BackgroundTexture = nullptr;

static Bird* mp_Bird = nullptr;
static Vec2 m_SlingshotOrigin;

bool Application::IsRunning() {
    return running;
}

///////////////////////////////////////////////////////////////////////////////
// Setup function (executed once in the beginning of the simulation)
///////////////////////////////////////////////////////////////////////////////
void Application::Setup() {
    running = Graphics::OpenWindow();

    m_SlingshotOrigin = Vec2(Graphics::Width() / 2.0 - 600, Graphics::Height() / 2 + 100);
    // I create a surface to load the image with IMG_Load
    SDL_Surface* surface = IMG_Load("assets/angrybirds/background.png");

    // I convert it into a texture to be used by the renderer
    m_BackgroundTexture = SDL_CreateTextureFromSurface(Graphics::renderer, surface);

    // I free the surface as it is no longer needed
    SDL_FreeSurface(surface); 
    
    // Create a physics world with gravity of -9.8 m/s2
    world = new World(-9.8);
    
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

    mp_Bird = new Bird(m_SlingshotOrigin.x, m_SlingshotOrigin.y, 25, world);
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
                break;
            case SDL_MOUSEBUTTONDOWN:
                if (event.button.button == SDL_BUTTON_LEFT) {
                    mp_Bird->StartDrag();
                }
                if (event.button.button == SDL_BUTTON_RIGHT) {
                    int x, y;
                    SDL_GetMouseState(&x, &y);
                    Body* box = new Body(BoxShape(60, 60), x, y, 1.0);
                    box->SetTexture("assets/angrybirds/wood-box.png");
                    box->restitution = 0.05;
                    world->AddBody(box);
                }
                break;
	        case SDL_MOUSEMOTION:
                if(mp_Bird)
                {
                    int x, y;
                    SDL_GetMouseState(&x, &y);
                    mp_Bird->DragTo(Vec2(x, y), m_SlingshotOrigin, 100.0f);
                }
        case SDL_MOUSEBUTTONUP:
            if(event.button.button == SDL_BUTTON_LEFT && mp_Bird)
            {
                mp_Bird->Release(m_SlingshotOrigin);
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

    if (mp_Bird) mp_Bird->Update(deltaTime);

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

    // Draw background in Render function so it is always at the back
    Graphics::DrawTexture(Graphics::Width() / 2.0, Graphics::Height() / 2.0, Graphics::Width(), Graphics::Height(), 0, m_BackgroundTexture);

    if (mp_Bird) mp_Bird->Render(debug);
    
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
