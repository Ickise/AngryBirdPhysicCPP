# Slingshot Physics C++

Slingshot destruction game written in C++ with SDL2.

Exercise made at Rubika in September and October 2025. The 2D rigid-body engine (shapes, collision detection, contacts, forces) was written by my instructor. My work is the game built on top of it.

## What I programmed

- **Slingshot:** [dragging, launch and trajectory preview](Rubika%20Physics/src/Physics/Slingshot.cpp). The preview is computed with the same impulse and gravity as the real shot.
- **Destructible objects:** [health, damage and score](Rubika%20Physics/src/Physics/DamageableBody.cpp), shared by the [pigs](Rubika%20Physics/src/Physics/Pig.cpp) and the [breakable walls](Rubika%20Physics/src/Physics/BreakableWall.cpp). Their sprite changes when they are badly damaged.
- **Level:** [layout](Rubika%20Physics/src/Physics/LevelLoader.cpp) built through an [entity factory](Rubika%20Physics/src/Physics/EntityFactory.cpp).
- **Added to the engine:** [damage based on the impact speed, removal of destroyed objects and a new bird when the last one leaves the screen](Rubika%20Physics/src/Physics/World.cpp), plus gravity and collisions that can be switched off for each object.

## Controls

Drag the bird with the mouse, then release it. `Space` gives a new bird, `R` restarts the level and `D` shows the collision shapes.

## Build

Put SDL2 2.30.5 and SDL2_image in `C:\SDL2-2.30.5`, then open `Rubika Physics.sln` with Visual Studio and build in x64.

The Angry Birds sprites belong to Rovio and are only used for this exercise.
