#include "PogoRider.h"

PogoRider::PogoRider() : base(-1), pogoWasPressed(false) {}

void PogoRider::Reset(VerletWorld& world, float x, float y) {
    // Rebuild the whole prototype rig; Reset is called on a fresh world.
    base=(int)world.points.size();
    world.AddPoint(Vec2(x,y));              // head
    world.AddPoint(Vec2(x,y+22));           // neck
    world.AddPoint(Vec2(x,y+43));           // chest
    world.AddPoint(Vec2(x,y+70));           // hip
    world.AddPoint(Vec2(x-22,y+48));        // left hand
    world.AddPoint(Vec2(x+22,y+48));        // right hand
    world.AddPoint(Vec2(x-7,y+112));        // left foot
    world.AddPoint(Vec2(x+7,y+112));        // right foot
    world.AddPoint(Vec2(x,y+88));           // pogo top
    world.AddPoint(Vec2(x,y+154));          // pogo bottom

    world.AddConstraint(base+HEAD,base+NECK,1.0f);
    world.AddConstraint(base+NECK,base+CHEST,1.0f);
    world.AddConstraint(base+CHEST,base+HIP,1.0f);
    world.AddConstraint(base+CHEST,base+LEFT_HAND,0.9f);
    world.AddConstraint(base+CHEST,base+RIGHT_HAND,0.9f);
    world.AddConstraint(base+HIP,base+LEFT_FOOT,0.9f);
    world.AddConstraint(base+HIP,base+RIGHT_FOOT,0.9f);
    world.AddConstraint(base+LEFT_HAND,base+RIGHT_HAND,0.65f);
    world.AddConstraint(base+LEFT_FOOT,base+RIGHT_FOOT,0.65f);
    world.AddConstraint(base+HIP,base+POGO_TOP,0.95f);
    world.AddConstraint(base+POGO_TOP,base+POGO_BOTTOM,0.85f);
    world.AddConstraint(base+POGO_BOTTOM,base+LEFT_FOOT,0.7f);
    world.AddConstraint(base+POGO_BOTTOM,base+RIGHT_FOOT,0.7f);
    world.AddConstraint(base+CHEST,base+HIP,0.95f);
    pogoWasPressed=false;
}

void PogoRider::Update(VerletWorld& world, const GameControls& controls, float dt) {
    if (base<0 || dt<=0.0f) return;
    const float drive=controls.moveX*420.0f*dt;
    const float lean=controls.lean*260.0f*dt;
    for (int i=0;i<POINT_COUNT;++i) {
        VerletPoint& p=world.points[base+i];
        if (p.pinned) continue;
        p.position.x += drive*dt;
        p.previous.x -= drive*dt;
    }
    // Apply lean as a gentle horizontal impulse to the upper body.
    VerletPoint& chest=world.points[base+CHEST];
    VerletPoint& head=world.points[base+HEAD];
    chest.position.x += lean*dt;
    head.position.x += lean*dt*1.25f;

    VerletPoint& pogoTop=world.points[base+POGO_TOP];
    VerletPoint& pogoBottom=world.points[base+POGO_BOTTOM];
    if (controls.pogo) {
        // Compress the pogo toward the rider while held; constraints restore it on release.
        pogoBottom.position.y -= 520.0f*dt;
    } else if (pogoWasPressed) {
        // A short upward impulse on release creates a controllable spring bounce.
        const float impulse=250.0f;
        pogoBottom.previous.y += impulse*dt;
        pogoTop.previous.y += impulse*dt*0.35f;
    }
    pogoWasPressed=controls.pogo;
}
