#include <xtl.h>
#include "physics/Verlet.h"
#include "input/Controls.h"
#include "game/PogoRider.h"
#include "game/SampleLevel.h"
#include "render/Renderer.h"

static const float FIXED_DT=1.0f/60.0f;
enum ScreenState { SCREEN_MENU, SCREEN_CONTROLS, SCREEN_PLAYING, SCREEN_PAUSED };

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
    if (!rider.IsAlive()) {
        renderer.Circle(head,10.0f,skin);
        renderer.Circle(neck,5.0f,skin);
        renderer.Circle(chest,8.0f,suit);
        renderer.Circle(hip,7.0f,suit);
        renderer.Line(Vec2(lh.x-5.0f,lh.y),Vec2(lh.x+5.0f,lh.y),skin,4.0f);
        renderer.Line(Vec2(rh.x-5.0f,rh.y),Vec2(rh.x+5.0f,rh.y),skin,4.0f);
        renderer.Line(Vec2(lf.x-6.0f,lf.y),Vec2(lf.x+6.0f,lf.y),dark,5.0f);
        renderer.Line(Vec2(rf.x-6.0f,rf.y),Vec2(rf.x+6.0f,rf.y),dark,5.0f);
        if (rider.PogoAttached()) renderer.Line(pt,pb,D3DCOLOR_XRGB(235,190,65),5.0f);
        return;
    }
    if (!rider.IsLimbDetached(PogoRider::HEAD) && !rider.IsLimbDetached(PogoRider::NECK))
        renderer.Line(head,neck,skin,4.0f);
    if (!rider.IsLimbDetached(PogoRider::NECK) && !rider.IsLimbDetached(PogoRider::CHEST))
        renderer.Line(neck,chest,suit,8.0f);
    if (!rider.IsLimbDetached(PogoRider::CHEST) && !rider.IsLimbDetached(PogoRider::HIP))
        renderer.Line(chest,hip,suit,7.0f);
    const Vec2 le=world.points[rider.PointIndex(PogoRider::LEFT_ELBOW)].position;
    const Vec2 re=world.points[rider.PointIndex(PogoRider::RIGHT_ELBOW)].position;
    if (!rider.IsLimbDetached(PogoRider::LEFT_HAND) && !rider.IsLimbDetached(PogoRider::CHEST)) {
        renderer.Line(chest,le,skin,4.0f);
        renderer.Line(le,lh,skin,4.0f);
    }
    if (!rider.IsLimbDetached(PogoRider::RIGHT_HAND) && !rider.IsLimbDetached(PogoRider::CHEST)) {
        renderer.Line(chest,re,skin,4.0f);
        renderer.Line(re,rh,skin,4.0f);
    }
    if (!rider.IsLimbDetached(PogoRider::LEFT_FOOT) && !rider.IsLimbDetached(PogoRider::HIP))
        renderer.Line(hip,lf,dark,5.0f);
    if (!rider.IsLimbDetached(PogoRider::RIGHT_FOOT) && !rider.IsLimbDetached(PogoRider::HIP))
        renderer.Line(hip,rf,dark,5.0f);
    if (!rider.IsLimbDetached(PogoRider::HEAD)) renderer.Circle(head,10.0f,skin);
    if (rider.IsLimbDetached(PogoRider::LEFT_HAND)) renderer.Circle(lh,5.0f,skin);
    if (rider.IsLimbDetached(PogoRider::RIGHT_HAND)) renderer.Circle(rh,5.0f,skin);
    if (rider.IsLimbDetached(PogoRider::LEFT_FOOT)) renderer.Circle(lf,6.0f,dark);
    if (rider.IsLimbDetached(PogoRider::RIGHT_FOOT)) renderer.Circle(rf,6.0f,dark);
    if (rider.PogoAttached()) {
        renderer.Line(pt,pb,D3DCOLOR_XRGB(235,190,65),5.0f);
        renderer.Line(Vec2(pb.x-13.0f,pb.y),Vec2(pb.x+13.0f,pb.y),D3DCOLOR_XRGB(235,190,65),4.0f);
    }
}
static void ResetCourse(VerletWorld& world, PogoRider& rider, SampleLevel& level) {
    world.Clear();
    world.gravity=Vec2(0.0f,980.0f);
    world.damping=0.992f;
    world.groundY=430.0f;
    world.leftWall=8.0f;
    world.rightWall=792.0f;
    rider.Reset(world,85.0f,180.0f);
    level.Load();
}

static void DrawCourse(Renderer& r, const VerletWorld& world, const PogoRider& rider, SampleLevel& level) {
    r.Rect(0.0f,430.0f,800.0f,50.0f,D3DCOLOR_XRGB(55,75,70));
    r.Line(Vec2(0.0f,430.0f),Vec2(800.0f,430.0f),D3DCOLOR_XRGB(130,180,145),3.0f);
    r.Circle(Vec2(690.0f,78.0f),27.0f,D3DCOLOR_XRGB(245,205,105));
    // A low platform, a ramp, and a suspended test beam.
    r.Rect(205.0f,395.0f,105.0f,13.0f,D3DCOLOR_XRGB(105,115,125));
    r.Line(Vec2(350.0f,430.0f),Vec2(420.0f,385.0f),D3DCOLOR_XRGB(145,155,165),8.0f);
    r.Rect(455.0f,300.0f,110.0f,10.0f,D3DCOLOR_XRGB(105,115,125));
    level.Draw(r);
    DrawRider(r,world,rider);
    r.Text(12.0f,12.0f,"SAMPLE COURSE",D3DCOLOR_XRGB(245,245,245),2.0f);
    r.Text(12.0f,28.0f,"LEAN  A POGO  RT GRAB  SPRING PADS LAUNCH RIDERS AND PROPS",D3DCOLOR_XRGB(205,215,225),1.4f);
    if (level.checkpointReached)
        r.Text(565.0f,20.0f,"CHECKPOINT",D3DCOLOR_XRGB(90,245,135),2.0f);
    if (level.finishReached)
        r.Text(300.0f,95.0f,"COURSE COMPLETE",D3DCOLOR_XRGB(255,230,105),3.0f);
}

static void DrawMenu(Renderer& r, int selection) {
    r.Rect(0,0,800,480,D3DCOLOR_XRGB(23,31,46));
    r.Circle(Vec2(690.0f,90.0f),34.0f,D3DCOLOR_XRGB(245,205,105));
    r.Text(105.0f,72.0f,"HAPPY WHEELS 360",D3DCOLOR_XRGB(245,245,250),5.0f);
    r.Text(112.0f,116.0f,"CARTOON PHYSICS COURSE",D3DCOLOR_XRGB(125,205,230),2.0f);
    r.Rect(225.0f,210.0f,350.0f,54.0f,selection==0?D3DCOLOR_XRGB(75,115,145):D3DCOLOR_XRGB(45,65,82));
    r.Rect(225.0f,278.0f,350.0f,54.0f,selection==1?D3DCOLOR_XRGB(75,115,145):D3DCOLOR_XRGB(45,65,82));
    r.Text(270.0f,229.0f,selection==0?"> START SAMPLE COURSE":"  START SAMPLE COURSE",D3DCOLOR_XRGB(255,255,255),2.0f);
    r.Text(270.0f,297.0f,selection==1?"> CONTROLS":"  CONTROLS",D3DCOLOR_XRGB(255,255,255),2.0f);
    r.Text(215.0f,390.0f,"UP DOWN SELECT  A CONFIRM",D3DCOLOR_XRGB(180,195,210),2.0f);
}

int main() {
    Renderer renderer;
    if (!renderer.Initialize()) return 1;

    VerletWorld world;
    PogoRider rider;
    SampleLevel level;
    ControlEngine controls;
    GameControls input;
    ScreenState screen=SCREEN_MENU;
    int menuSelection=0;
    int pauseSelection=0;
    bool pauseControls=false;
    ResetCourse(world,rider,level);

    DWORD previousTime=GetTickCount();
    float accumulator=0.0f;
    bool pendingGrab=false;
    bool pendingRelease=false;

    for (;;) {
        const DWORD now=GetTickCount();
        float frameTime=(float)(now-previousTime)/1000.0f;
        previousTime=now;
        if (frameTime>0.1f) frameTime=0.1f;
        accumulator+=frameTime;
        controls.Poll(input);
        if (screen==SCREEN_PLAYING && input.grabPressed) pendingGrab=true;
        if (screen==SCREEN_PLAYING && input.releasePressed) pendingRelease=true;

        if (screen==SCREEN_MENU) {
            if (input.menuUpPressed || input.menuDownPressed) menuSelection=1-menuSelection;
            if (input.confirmPressed) {
                if (menuSelection==0) { ResetCourse(world,rider,level); screen=SCREEN_PLAYING; accumulator=0.0f; }
                else screen=SCREEN_CONTROLS;
            }
        } else if (screen==SCREEN_CONTROLS) {
            if (input.backPressed || input.confirmPressed) screen=SCREEN_MENU;
        } else if (screen==SCREEN_PLAYING) {
            if (input.pausePressed) { screen=SCREEN_PAUSED; pauseSelection=0; accumulator=0.0f; }
            else if (input.resetPressed) { ResetCourse(world,rider,level); accumulator=0.0f; }
            else {
                int steps=0;
                while (accumulator>=FIXED_DT && steps<5) {
                    GameControls stepInput=input;
                    stepInput.grabPressed=pendingGrab;
                    stepInput.releasePressed=pendingRelease;
                    pendingGrab=false;
                    pendingRelease=false;
                    GameControls riderInput=stepInput;
                    riderInput.releasePressed=stepInput.releasePressed && level.heldObject<0;
                    riderInput.grabPressed=stepInput.grabPressed;
                    rider.Update(world,riderInput,FIXED_DT);
                    world.Step(FIXED_DT);
                    const Vec2 riderCenter=world.points[rider.PointIndex(PogoRider::HIP)].position;
                    const Vec2 leftHand=world.points[rider.PointIndex(PogoRider::LEFT_HAND)].position;
                    const Vec2 rightHand=world.points[rider.PointIndex(PogoRider::RIGHT_HAND)].position;
                    level.Update(riderCenter,leftHand,rightHand,stepInput.grabPressed && !rider.HasSurfaceGrab(),stepInput.releasePressed,FIXED_DT);
                    if (level.riderLaunched) for (int p=0;p<PogoRider::POINT_COUNT;++p) {
                        VerletPoint& part=world.points[rider.PointIndex(p)];
                        if (!part.pinned) part.previous.y+=level.riderLaunchSpeed*FIXED_DT;
                    }
                    if (level.explosionJustTriggered) rider.ApplyBlast(world,level.explosionPosition,level.explosionRadius);
                    if (level.harpoonHit) {
                        for (int p=0;p<PogoRider::POINT_COUNT;++p) {
                            VerletPoint& part=world.points[rider.PointIndex(p)];
                            part.previous.x+=4.5f;
                            part.previous.y+=3.0f;
                        }
                    }
                    accumulator-=FIXED_DT;
                    ++steps;
                }
                if (steps==5 && accumulator>FIXED_DT) accumulator=0.0f;
            }
        } else if (screen==SCREEN_PAUSED) {
            accumulator=0.0f;
            if (input.menuUpPressed) pauseSelection=(pauseSelection+2)%3;
            if (input.menuDownPressed) pauseSelection=(pauseSelection+1)%3;
            if (pauseControls) {
                if (input.backPressed || input.pausePressed || input.confirmPressed) pauseControls=false;
            } else {
                if (input.backPressed) screen=SCREEN_PLAYING;
                if (input.confirmPressed) {
                    if (pauseSelection==0) screen=SCREEN_PLAYING;
                    else if (pauseSelection==1) pauseControls=true;
                    else screen=SCREEN_MENU;
                }
            }
        }

        renderer.BeginFrame();
        if (screen==SCREEN_MENU) {
            DrawMenu(renderer,menuSelection);
        } else if (screen==SCREEN_CONTROLS) {
            renderer.Rect(0,0,800,480,D3DCOLOR_XRGB(23,31,46));
            renderer.Text(115.0f,75.0f,"CONTROLS",D3DCOLOR_XRGB(245,245,250),4.0f);
            renderer.Text(120.0f,170.0f,"LEFT STICK LEAN",D3DCOLOR_XRGB(220,230,240),2.5f);
            renderer.Text(120.0f,215.0f,"RIGHT STICK AIM / ARM REACH",D3DCOLOR_XRGB(220,230,240),2.5f);
            renderer.Text(120.0f,260.0f,"HOLD A COMPRESS / RELEASE TO LAUNCH",D3DCOLOR_XRGB(220,230,240),2.5f);
            renderer.Text(120.0f,305.0f,"LT RELEASE  RT GRAB / WALLS IN RAGDOLL",D3DCOLOR_XRGB(220,230,240),2.5f);
            renderer.Text(120.0f,350.0f,"START PAUSE  BACK RESTART",D3DCOLOR_XRGB(220,230,240),2.5f);
            renderer.Text(120.0f,390.0f,"NO WALKING: LEAN, BALANCE AND CONTROL BOTH ARMS",D3DCOLOR_XRGB(220,230,240),1.6f);
        } else {
            DrawCourse(renderer,world,rider,level);
            if (!rider.IsAlive()) {
                renderer.Rect(245.0f,175.0f,310.0f,105.0f,D3DCOLOR_XRGB(18,22,32));
                renderer.Text(300.0f,195.0f,"RIDER DOWN",D3DCOLOR_XRGB(255,225,180),3.0f);
                renderer.Text(275.0f,245.0f,"BACK TO RESTART",D3DCOLOR_XRGB(235,235,245),1.5f);
            }
            if (screen==SCREEN_PAUSED) {
                renderer.Rect(165.0f,125.0f,470.0f,270.0f,D3DCOLOR_XRGB(18,22,32));
                if (pauseControls) {
                    renderer.Text(300.0f,145.0f,"CONTROLS",D3DCOLOR_XRGB(255,255,255),3.0f);
                    renderer.Text(205.0f,205.0f,"LEFT STICK  LEAN",D3DCOLOR_XRGB(220,230,240),1.8f);
                    renderer.Text(205.0f,235.0f,"HOLD A  COMPRESS / RELEASE TO LAUNCH",D3DCOLOR_XRGB(220,230,240),1.8f);
                    renderer.Text(205.0f,265.0f,"LT  RELEASE PROP OR POGO",D3DCOLOR_XRGB(220,230,240),1.8f);
                    renderer.Text(205.0f,295.0f,"RT  GRAB OBJECT / FLOOR / WALL   RIGHT STICK  ARM REACH",D3DCOLOR_XRGB(220,230,240),1.8f);
                    renderer.Text(205.0f,335.0f,"START/B  BACK TO PAUSE MENU",D3DCOLOR_XRGB(180,195,210),1.5f);
                } else {
                    renderer.Text(320.0f,145.0f,"PAUSED",D3DCOLOR_XRGB(255,255,255),3.0f);
                    renderer.Rect(245.0f,200.0f,310.0f,38.0f,pauseSelection==0?D3DCOLOR_XRGB(75,115,145):D3DCOLOR_XRGB(32,40,52));
                    renderer.Rect(245.0f,248.0f,310.0f,38.0f,pauseSelection==1?D3DCOLOR_XRGB(75,115,145):D3DCOLOR_XRGB(32,40,52));
                    renderer.Rect(245.0f,296.0f,310.0f,38.0f,pauseSelection==2?D3DCOLOR_XRGB(75,115,145):D3DCOLOR_XRGB(32,40,52));
                    renderer.Text(270.0f,211.0f,"RESUME",D3DCOLOR_XRGB(255,255,255),2.0f);
                    renderer.Text(270.0f,259.0f,"CONTROLS",D3DCOLOR_XRGB(255,255,255),2.0f);
                    renderer.Text(270.0f,307.0f,"LEAVE LEVEL",D3DCOLOR_XRGB(255,255,255),2.0f);
                    renderer.Text(270.0f,355.0f,"BACK RESTARTS LEVEL",D3DCOLOR_XRGB(180,195,210),1.4f);
                }
            }
        }
        renderer.EndFrame();
    }

    renderer.Shutdown();
    return 0;
}
