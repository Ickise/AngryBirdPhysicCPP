#pragma once

#include "Vec2.h"

class Pouch;
class Bird;


class Slingshot
{
public:

    Pouch* m_pPouch;
    Bird* m_pBird;

    bool m_bDragging;
    bool m_bLaunched;

    Slingshot(Pouch* pouch, Bird* bird, float maxStretch, float strength, float resistance, Vec2 initialPos, Vec2 anchorRight, Vec2 anchorLeft, float cableWidth);
    ~Slingshot();

    void Init();

    void Update(float dt);

    void StartDragging();
    void Drag(int x, int y);
    void LaunchBird();

private:

    float m_fMaxStretch;
    float m_fStrength;
    float m_fResistance;

    Vec2 m_vInitialPosition;
    Vec2 m_vAnchorRight;
    Vec2 m_vAnchorLeft;

    float m_fCableWidth;

    void HandlePouch();
    void HandleBird();
    void DrawCables();
};

