#pragma once
#include <xtl.h>
#include <d3d9.h>
#include "../physics/Verlet.h"

class Renderer {
public:
    Renderer();
    bool Initialize();
    void Shutdown();
    void BeginFrame();
    void EndFrame();
    void Line(const Vec2& a, const Vec2& b, D3DCOLOR color, float width=2.0f);
    void Circle(const Vec2& center, float radius, D3DCOLOR color);
    void Rect(float x, float y, float w, float h, D3DCOLOR color);
    void Text(float x, float y, const char* value, D3DCOLOR color, float scale=2.0f);
    D3DDevice* Device() const { return device; }
private:
    D3DDevice* device;
    IDirect3D9* d3d;
    struct Vertex { float x,y,z,rhw; D3DCOLOR color; };
    void DrawLine(const Vec2& a, const Vec2& b, D3DCOLOR color);
};
