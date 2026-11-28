#include <xtl.h>
#include "physics/Verlet.h"
#include "input/Controls.h"
#include "game/PogoRider.h"
#include "render/Renderer.h"

static const float FIXED_DT=1.0f/60.0f;

static void DrawRider(Renderer& renderer, const VerletWorld& world, const PogoRider& rider) {
    if (!rider.IsBuilt()) return;
    const D3DCOLOR suit=D3DCOLOR_XRGB(80,190,235);
    const D3DCOLOR skin=D3DCOLOR_XRGB(245,205,160);
    const D3DCOLOR dark=D3DCOLOR_XRGB(25,28,35);
    const Vec2 head=world.points[rider.PointIndex(PogoRider::HEAD)].position;
    const Vec2 neck=world.points[rider.PointIndex(PogoRider::NECK)].position;
    const Vec2 chest=world.points[rider.PointIndex(PogoRider::CHEST)].position;
    const Vec2 hip=world.points[rider.PointIndex(PogoRider::HIP)].position;
    const Vec2 lh=world.points[rider.PointIndex(PogoRider::LEFT_HAND)].position;
    const Vec2 rh=world.points[rider.PointIndex(PogoRider::RIGHT_HAND)].position;
    const Vec2 lf=world.points[rider.PointIndex(PogoRider::LEFT_FOOT)].position;
    const Vec2 rf=world.points[rider.PointIndex(PogoRider::RIGHT_FOOT)].position;
    const Vec2 pt=world.points[rider.PointIndex(PogoRider::POGO_TOP)].position;
    const Vec2 pb=world.points[rider.PointIndex(PogoRider::POGO_BOTTOM)].position;

    renderer.Line(head,neck,skin,4.0f);
    renderer.Line(neck,chest,suit,8.0f);
    renderer.Line(chest,hip,suit,7.0f);
    renderer.Line(chest,lh,skin,4.0f);
    renderer.Line(chest,rh,skin,4.0f);
    renderer.Line(hip,lf,dark,5.0f);
    renderer.Line(hip,rf,dark,5.0f);
    renderer.Circle(head,10.0f,skin);
    // Pogo shaft and foot plate.
    renderer.Line(pt,pb,D3DCOLOR_XRGB(235,190,65),5.0f);
    renderer.Line(Vec2(pb.x-13.0f,pb.y),Vec2(pb.x+13.0f,pb.y),D3DCOLOR_XRGB(235,190,65),4.0f);
}

int main() {
    Renderer renderer;
    if (!renderer.Initialize()) return 1;

    VerletWorld world;
    world.gravity=Vec2(0.0f,980.0f);
    world.damping=0.992f;
    world.groundY=430.0f;
    world.leftWall=8.0f;
    world.rightWall=792.0f;

    PogoRider rider;
    rider.Reset(world,400.0f,120.0f);
    ControlEngine controls;
    GameControls input;
    bool paused=false;
    DWORD previousTime=GetTickCount();
    float accumulator=0.0f;

    for (;;) {
        const DWORD now=GetTickCount();
        float frameTime=(float)(now-previousTime)/1000.0f;
        previousTime=now;
        if (frameTime>0.1f) frameTime=0.1f;
        accumulator+=frameTime;

        controls.Poll(input);
        if (input.pausePressed) paused=!paused;
        if (input.resetPressed) {
            world.Clear();
            rider.Reset(world,400.0f,120.0f);
            accumulator=0.0f;
        }

        if (!paused) {
            int steps=0;
            while (accumulator>=FIXED_DT && steps<5) {
                rider.Update(world,input,FIXED_DT);
                world.Step(FIXED_DT);
                accumulator-=FIXED_DT;
                ++steps;
            }
            // Avoid a spiral of death after a long frame.
            if (steps==5 && accumulator>FIXED_DT) accumulator=0.0f;
        } else {
            accumulator=0.0f;
        }

        renderer.BeginFrame();
        renderer.Rect(0.0f,430.0f,800.0f,50.0f,D3DCOLOR_XRGB(55,75,70));
        renderer.Line(Vec2(0.0f,430.0f),Vec2(800.0f,430.0f),D3DCOLOR_XRGB(130,180,145),3.0f);
        // Simple distant scenery gives the first build a readable test scene.
        renderer.Circle(Vec2(690.0f,78.0f),27.0f,D3DCOLOR_XRGB(245,205,105));
        DrawRider(renderer,world,rider);
        if (paused) {
            renderer.Rect(300.0f,190.0f,200.0f,70.0f,D3DCOLOR_XRGB(18,22,32));
            renderer.Line(Vec2(365.0f,208.0f),Vec2(365.0f,242.0f),D3DCOLOR_XRGB(245,245,245),8.0f);
            renderer.Line(Vec2(435.0f,208.0f),Vec2(435.0f,242.0f),D3DCOLOR_XRGB(245,245,245),8.0f);
        }
        renderer.EndFrame();
    }

    renderer.Shutdown();
    return 0;
}
