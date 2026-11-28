#include "PogoRider.h"

PogoRider::PogoRider() : base(-1), pogoConstraint(-1), pogoWasPressed(false) {}

void PogoRider::Reset(VerletWorld& world, float x, float y) {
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
    pogoConstraint=world.AddConstraint(base+POGO_TOP,base+POGO_BOTTOM,0.9f);
    world.AddConstraint(base+POGO_BOTTOM,base+LEFT_FOOT,0.7f);
    world.AddConstraint(base+POGO_BOTTOM,base+RIGHT_FOOT,0.7f);
    pogoWasPressed=false;
}

void PogoRider::Update(VerletWorld& world, const GameControls& controls, float dt) {
    if (base<0 || dt<=0.0f) return;

    // Translate the whole rig without injecting artificial velocity.
    const float drive=controls.moveX*220.0f*dt;
    for (int i=0;i<POINT_COUNT;++i) {
        VerletPoint& p=world.points[base+i];
        if (p.pinned) continue;
        p.position.x+=drive;
        p.previous.x+=drive;
    }

    // Right stick leans the rider around the pogo.
    const float lean=controls.lean*180.0f*dt;
    VerletPoint& chest=world.points[base+CHEST];
    VerletPoint& head=world.points[base+HEAD];
    chest.position.x+=lean;
    chest.previous.x+=lean;
    head.position.x+=lean*1.25f;
    head.previous.x+=lean*1.25f;

    if (pogoConstraint>=0 && pogoConstraint<(int)world.constraints.size()) {
        DistanceConstraint& spring=world.constraints[pogoConstraint];
        spring.restLength=controls.pogo ? 42.0f : 66.0f;
    }

    if (!controls.pogo && pogoWasPressed) {
        // Releasing a compressed spring gives the rider a short upward kick.
        VerletPoint& pogoBottom=world.points[base+POGO_BOTTOM];
        pogoBottom.previous.y+=180.0f*dt;
    }
    pogoWasPressed=controls.pogo;
}
