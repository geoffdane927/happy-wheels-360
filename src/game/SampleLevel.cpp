#include "SampleLevel.h"
#include <math.h>

void SampleLevel::Load() {
    objects.clear();
    checkpointReached=false;
    finishReached=false;
    harpoonHit=false;
    explosionThisFrame=false;
    explosionJustTriggered=false;
    explosionPosition=Vec2(0,0);
    explosionRadius=0.0f;
    explosionTimer=0.0f;
    heldObject=-1;
    holdingRightHand=false;
    riderLaunched=false;
    riderLaunchSpeed=0.0f;
    objects.push_back(TestObject(TEST_HARPOON,590.0f,330.0f,18.0f));
    objects.push_back(TestObject(TEST_BOTTLE,270.0f,405.0f,12.0f));
    objects.push_back(TestObject(TEST_BASKETBALL,390.0f,385.0f,17.0f));
    objects.push_back(TestObject(TEST_CHARACTER,500.0f,355.0f,18.0f));
    objects.push_back(TestObject(TEST_TRIGGER,700.0f,410.0f,28.0f));
    objects.push_back(TestObject(TEST_MINE,640.0f,408.0f,17.0f)); // Ground mine: leg-only blast test.
    objects.push_back(TestObject(TEST_MINE,735.0f,245.0f,17.0f)); // Elevated mine: fatal torso/head test.
    objects.push_back(TestObject(TEST_SPIKES,155.0f,414.0f,25.0f));
    objects.push_back(TestObject(TEST_BOOSTER,355.0f,414.0f,29.0f));
    objects.push_back(TestObject(TEST_JUMP_PAD,535.0f,414.0f,34.0f));
}

void SampleLevel::Update(const Vec2& riderPosition, const Vec2& leftHand,
                         const Vec2& rightHand, bool grabPressed, bool releasePressed, float dt) {
    if (dt<=0.0f) return;
    harpoonHit=false;
    riderLaunched=false;
    riderLaunchSpeed=0.0f;
    explosionJustTriggered=false;
    if (explosionTimer>0.0f) explosionTimer-=dt;
    explosionThisFrame=explosionTimer>0.0f;

    if (releasePressed && heldObject>=0) heldObject=-1;

    if (grabPressed && heldObject<0) {
            float best=44.0f*44.0f;
            for (size_t i=0;i<objects.size();++i) {
                TestObject& o=objects[i];
                if (!o.active || (o.type!=TEST_BOTTLE && o.type!=TEST_BASKETBALL)) continue;
                const float dlx=o.position.x-leftHand.x, dly=o.position.y-leftHand.y;
                const float drx=o.position.x-rightHand.x, dry=o.position.y-rightHand.y;
                const float ld=dlx*dlx+dly*dly, rd=drx*drx+dry*dry;
                if (ld<best || rd<best) {
                    best=ld<rd?ld:rd;
                    heldObject=(int)i;
                    holdingRightHand=rd<ld;
                }
            }
        }

    // Spring-loaded tops snap upward on contact, then retract and cool down.
    for (size_t i=0;i<objects.size();++i) {
        TestObject& pad=objects[i];
        if (pad.type!=TEST_SPIKES && pad.type!=TEST_BOOSTER && pad.type!=TEST_JUMP_PAD) continue;
        if (pad.timer>0.0f) {
            pad.timer-=dt;
            const float t=pad.timer>0.10f ? (0.18f-pad.timer)/0.08f : pad.timer/0.10f;
            pad.topOffset=-18.0f*(t<0.0f?0.0f:(t>1.0f?1.0f:t));
            if (pad.timer<=0.0f) { pad.timer=0.0f; pad.topOffset=0.0f; pad.activated=false; }
        }
        const float halfWidth=pad.radius+8.0f;
        const float topY=pad.position.y-7.0f+pad.topOffset;
        const bool riderOnPad=fabsf(riderPosition.x-pad.position.x)<halfWidth && riderPosition.y>topY-118.0f && riderPosition.y<topY+24.0f;
        bool objectOnPad=false;
        for (size_t j=0;j<objects.size();++j) {
            TestObject& item=objects[j];
            if (!item.active || (int)j==heldObject || (item.type!=TEST_BOTTLE && item.type!=TEST_BASKETBALL)) continue;
            if (pad.timer<=0.0f && fabsf(item.position.x-pad.position.x)<halfWidth-item.radius*0.15f && fabsf((item.position.y+item.radius)-topY)<item.radius+8.0f) {
                item.velocity.y=-(pad.type==TEST_BOOSTER?650.0f:pad.type==TEST_JUMP_PAD?500.0f:390.0f);
                item.velocity.x+=(item.position.x<pad.position.x?-1.0f:1.0f)*35.0f;
                objectOnPad=true;
            }
        }
        if ((riderOnPad || objectOnPad) && pad.timer<=0.0f) {
            pad.timer=0.18f; pad.activated=true; pad.topOffset=-18.0f;
            if (riderOnPad) { riderLaunched=true; riderLaunchSpeed=pad.type==TEST_BOOSTER?650.0f:pad.type==TEST_JUMP_PAD?500.0f:390.0f; }
        }
    }

    for (size_t i=0;i<objects.size();++i) {
        TestObject& o=objects[i];
        if (!o.active) continue;
        if (o.type==TEST_SPIKES || o.type==TEST_BOOSTER || o.type==TEST_JUMP_PAD) continue;
        if ((int)i==heldObject) {
            o.position=holdingRightHand?rightHand:leftHand;
            o.velocity=Vec2(0,0);
            continue;
        }
        } else if (o.type==TEST_HARPOON) {
            if (!o.fired && riderPosition.x>o.position.x-180.0f &&
                riderPosition.x<o.position.x && riderPosition.y>o.position.y-100.0f &&
                riderPosition.y<o.position.y+100.0f) {
                o.fired=true;
                o.velocity=Vec2(-470.0f,0.0f);
            }
            if (o.fired) {
                o.position+=o.velocity*dt;
                if (o.position.x<8.0f) o.active=false;
                if (o.position.x<riderPosition.x+24.0f && o.position.x>riderPosition.x-24.0f &&
                    o.position.y>riderPosition.y-85.0f && o.position.y<riderPosition.y+85.0f) {
                    o.active=false;
                    harpoonHit=true;
                }
            }
        } else if (o.type==TEST_BASKETBALL || o.type==TEST_BOTTLE) {
            o.velocity.y+=760.0f*dt;
            o.position+=o.velocity*dt;
            if (o.position.y>410.0f-o.radius) {
                o.position.y=410.0f-o.radius;
                o.velocity.y=-fabsf(o.velocity.y)*(o.type==TEST_BASKETBALL?0.78f:0.42f);
                o.velocity.x*=0.985f;
            }
            if (o.position.x<o.radius || o.position.x>790.0f-o.radius) o.velocity.x=-o.velocity.x;
            if (o.type==TEST_BOTTLE) {
                const float dx=riderPosition.x-o.position.x, dy=riderPosition.y-o.position.y;
                if (dx*dx+dy*dy<82.0f*82.0f) { o.active=false; if (heldObject==(int)i) heldObject=-1; }
            }
            if (o.type==TEST_BASKETBALL && o.position.x<riderPosition.x+28.0f && o.position.x>riderPosition.x-28.0f &&
                o.position.y<riderPosition.y+80.0f && o.position.y>riderPosition.y-45.0f)
                o.velocity.x+=(o.position.x<riderPosition.x ? -150.0f : 150.0f);
        } else if (o.type==TEST_TRIGGER) {
            const float dx=riderPosition.x-o.position.x;
            const float dy=riderPosition.y-o.position.y;
            if (fabsf(dx)<o.radius && fabsf(dy)<125.0f) {
                checkpointReached=true;
                o.fired=true;
            }
            if (riderPosition.x>o.position.x+70.0f) finishReached=true;
        } else if (o.type==TEST_MINE) {
            const float dx=riderPosition.x-o.position.x;
            const float dy=riderPosition.y-o.position.y;
            if (dx*dx+dy*dy<165.0f*165.0f) {
                o.active=false;
                explosionThisFrame=true;
                explosionPosition=o.position;
                explosionRadius=165.0f;
                explosionTimer=0.28f;
                explosionThisFrame=true;
                explosionJustTriggered=true;
            }
        }
    }
}

void SampleLevel::Draw(Renderer& r) {
    for (size_t i=0;i<objects.size();++i) {
        const TestObject& o=objects[i];
        if (!o.active) continue;
        if (o.type==TEST_SPIKES || o.type==TEST_BOOSTER || o.type==TEST_JUMP_PAD) {
            const float top=o.position.y-8.0f+o.topOffset, width=o.radius+8.0f;
            D3DCOLOR baseColor=o.type==TEST_SPIKES?D3DCOLOR_XRGB(95,100,112):o.type==TEST_BOOSTER?D3DCOLOR_XRGB(55,125,205):D3DCOLOR_XRGB(55,175,115);
            D3DCOLOR topColor=o.type==TEST_SPIKES?D3DCOLOR_XRGB(220,105,85):o.type==TEST_BOOSTER?D3DCOLOR_XRGB(100,195,255):D3DCOLOR_XRGB(135,245,165);
            r.Rect(o.position.x-width,o.position.y-4.0f,width*2.0f,18.0f,baseColor);
            r.Rect(o.position.x-width+3.0f,top-5.0f,width*2.0f-6.0f,7.0f,topColor);
            if (o.type==TEST_SPIKES) {
                for (int k=-2;k<=2;++k) { const float x=o.position.x+(float)k*9.0f; r.Line(Vec2(x-4.0f,top-5.0f),Vec2(x,top-15.0f),D3DCOLOR_XRGB(245,225,205),3.0f); r.Line(Vec2(x,top-15.0f),Vec2(x+4.0f,top-5.0f),D3DCOLOR_XRGB(245,225,205),3.0f); }
            } else {
                for (int k=-1;k<=1;++k) r.Line(Vec2(o.position.x+k*12.0f,top-3.0f),Vec2(o.position.x+k*12.0f,top-12.0f),topColor,3.0f);
            }
        } else if (o.type==TEST_HARPOON) {
            r.Rect(o.position.x-24.0f,o.position.y-5.0f,30.0f,10.0f,D3DCOLOR_XRGB(105,115,125));
            r.Line(Vec2(o.position.x-3.0f,o.position.y),Vec2(o.position.x+23.0f,o.position.y),D3DCOLOR_XRGB(225,225,235),3.0f);
            r.Line(Vec2(o.position.x+23.0f,o.position.y),Vec2(o.position.x+14.0f,o.position.y-6.0f),D3DCOLOR_XRGB(245,205,95),2.0f);
            r.Line(Vec2(o.position.x+23.0f,o.position.y),Vec2(o.position.x+14.0f,o.position.y+6.0f),D3DCOLOR_XRGB(245,205,95),2.0f);
        } else if (o.type==TEST_BOTTLE) {
            r.Rect(o.position.x-7.0f,o.position.y-18.0f,14.0f,27.0f,D3DCOLOR_XRGB(90,205,155));
            r.Rect(o.position.x-4.0f,o.position.y-24.0f,8.0f,7.0f,D3DCOLOR_XRGB(170,220,185));
            r.Line(Vec2(o.position.x-5.0f,o.position.y-10.0f),Vec2(o.position.x+5.0f,o.position.y-10.0f),D3DCOLOR_XRGB(220,245,230),2.0f);
        } else if (o.type==TEST_BASKETBALL) {
            r.Circle(o.position,o.radius,D3DCOLOR_XRGB(235,125,45));
            r.Line(Vec2(o.position.x-o.radius,o.position.y),Vec2(o.position.x+o.radius,o.position.y),D3DCOLOR_XRGB(45,35,30),2.0f);
            r.Line(Vec2(o.position.x,o.position.y-o.radius),Vec2(o.position.x,o.position.y+o.radius),D3DCOLOR_XRGB(45,35,30),2.0f);
        } else if (o.type==TEST_CHARACTER) {
            D3DCOLOR skin=D3DCOLOR_XRGB(235,190,150);
            r.Circle(Vec2(o.position.x,o.position.y-35.0f),10.0f,skin);
            r.Line(Vec2(o.position.x,o.position.y-24.0f),Vec2(o.position.x,o.position.y+15.0f),D3DCOLOR_XRGB(185,205,225),8.0f);
            r.Line(Vec2(o.position.x,o.position.y-12.0f),Vec2(o.position.x-19.0f,o.position.y+4.0f),skin,4.0f);
            r.Line(Vec2(o.position.x,o.position.y-12.0f),Vec2(o.position.x+19.0f,o.position.y+4.0f),skin,4.0f);
            r.Line(Vec2(o.position.x,o.position.y+15.0f),Vec2(o.position.x-13.0f,o.position.y+42.0f),D3DCOLOR_XRGB(35,40,55),5.0f);
            r.Line(Vec2(o.position.x,o.position.y+15.0f),Vec2(o.position.x+13.0f,o.position.y+42.0f),D3DCOLOR_XRGB(35,40,55),5.0f);
        } else if (o.type==TEST_TRIGGER) {
            D3DCOLOR color=o.fired ? D3DCOLOR_XRGB(80,235,125) : D3DCOLOR_XRGB(235,205,75);
            r.Rect(o.position.x-22.0f,o.position.y-46.0f,44.0f,46.0f,D3DCOLOR_XRGB(45,55,65));
            r.Rect(o.position.x-17.0f,o.position.y-41.0f,34.0f,36.0f,color);
            r.Text(o.position.x-15.0f,o.position.y-34.0f,"GO",D3DCOLOR_XRGB(25,35,35),2.0f);
        } else if (o.type==TEST_MINE) {
            r.Circle(o.position,o.radius,D3DCOLOR_XRGB(65,70,78));
            r.Circle(o.position,o.radius-5.0f,D3DCOLOR_XRGB(125,135,145));
            r.Rect(o.position.x-4.0f,o.position.y-21.0f,8.0f,8.0f,D3DCOLOR_XRGB(235,85,55));
            r.Line(Vec2(o.position.x-11.0f,o.position.y+8.0f),Vec2(o.position.x+11.0f,o.position.y+8.0f),D3DCOLOR_XRGB(35,35,40),2.0f);
        }
    }
    if (explosionThisFrame) {
        r.Circle(explosionPosition,explosionRadius,D3DCOLOR_XRGB(245,175,65));
        r.Circle(explosionPosition,explosionRadius*0.65f,D3DCOLOR_XRGB(245,220,125));
        r.Circle(explosionPosition,explosionRadius*0.32f,D3DCOLOR_XRGB(255,245,205));
    }
}
