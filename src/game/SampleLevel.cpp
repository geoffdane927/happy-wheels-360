#include "SampleLevel.h"
#include <math.h>

void SampleLevel::Load() {
    objects.clear();
    checkpointReached=false;
    finishReached=false;
    harpoonHit=false;
    // The course deliberately puts one of every object in a compact test lane.
    objects.push_back(TestObject(TEST_HARPOON,590.0f,330.0f,18.0f));
    objects.push_back(TestObject(TEST_BOTTLE,270.0f,405.0f,12.0f));
    objects.push_back(TestObject(TEST_BASKETBALL,390.0f,385.0f,17.0f));
    objects.push_back(TestObject(TEST_CHARACTER,500.0f,355.0f,18.0f));
    objects.push_back(TestObject(TEST_TRIGGER,700.0f,410.0f,28.0f));
}

void SampleLevel::Update(const Vec2& riderPosition, float dt) {
    if (dt<=0.0f) return;
    harpoonHit=false;
    for (size_t i=0;i<objects.size();++i) {
        TestObject& o=objects[i];
        if (!o.active) continue;
        if (o.type==TEST_HARPOON) {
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
                    harpoonHit=true; // The player receives a brief physics shove, with no injury visuals.
                }
            }
        } else if (o.type==TEST_BOTTLE) {
            const float dx=riderPosition.x-o.position.x;
            const float dy=riderPosition.y-o.position.y;
            if (dx*dx+dy*dy<82.0f*82.0f) {
                o.active=false; // Bottle breaks into a simple particle-free visual pop.
                o.timer=0.25f;
            }
        } else if (o.type==TEST_BASKETBALL) {
            o.velocity.y+=760.0f*dt;
            o.position+=o.velocity*dt;
            if (o.position.y>410.0f-o.radius) {
                o.position.y=410.0f-o.radius;
                o.velocity.y=-fabsf(o.velocity.y)*0.78f;
                o.velocity.x*=0.985f;
            }
            if (o.position.x<o.radius || o.position.x>790.0f-o.radius)
                o.velocity.x=-o.velocity.x;
            if (o.position.x<riderPosition.x+28.0f && o.position.x>riderPosition.x-28.0f &&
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
        }
    }
}

void SampleLevel::Draw(Renderer& r) {
    for (size_t i=0;i<objects.size();++i) {
        const TestObject& o=objects[i];
        if (!o.active) continue;
        if (o.type==TEST_HARPOON) {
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
        }
    }
}
