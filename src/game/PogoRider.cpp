#include "PogoRider.h"
#include <math.h>

PogoRider::PogoRider()
    : base(-1), pogoConstraint(-1), pogoWasPressed(false), pogoAttached(true), alive(true) {
    for (int i=0;i<POINT_COUNT;++i) detached[i]=false;
    for (int i=0;i<13;++i) links[i]=-1;
}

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

    links[0]=world.AddConstraint(base+HEAD,base+NECK,1.0f);
    links[1]=world.AddConstraint(base+NECK,base+CHEST,1.0f);
    links[2]=world.AddConstraint(base+CHEST,base+HIP,1.0f);
    links[3]=world.AddConstraint(base+CHEST,base+LEFT_HAND,0.9f);
    links[4]=world.AddConstraint(base+CHEST,base+RIGHT_HAND,0.9f);
    links[5]=world.AddConstraint(base+HIP,base+LEFT_FOOT,0.9f);
    links[6]=world.AddConstraint(base+HIP,base+RIGHT_FOOT,0.9f);
    links[7]=world.AddConstraint(base+LEFT_HAND,base+RIGHT_HAND,0.65f);
    links[8]=world.AddConstraint(base+LEFT_FOOT,base+RIGHT_FOOT,0.65f);
    links[9]=world.AddConstraint(base+HIP,base+POGO_TOP,0.95f);
    pogoConstraint=world.AddConstraint(base+POGO_TOP,base+POGO_BOTTOM,0.9f);
    links[10]=pogoConstraint;
    links[11]=world.AddConstraint(base+POGO_BOTTOM,base+LEFT_FOOT,0.7f);
    links[12]=world.AddConstraint(base+POGO_BOTTOM,base+RIGHT_FOOT,0.7f);
    pogoWasPressed=false;
    pogoAttached=true;
    alive=true;
    for (int i=0;i<POINT_COUNT;++i) detached[i]=false;
}

void PogoRider::DetachPoint(VerletWorld& world, int localPoint) {
    if (localPoint<0 || localPoint>=POINT_COUNT || base<0) return;
    detached[localPoint]=true;
    const int index=base+localPoint;
    for (size_t i=0;i<world.constraints.size();++i) {
        if (world.constraints[i].a==index || world.constraints[i].b==index)
            world.constraints[i].stiffness=0.0f;
    }
}

void PogoRider::ApplyBlast(VerletWorld& world, const Vec2& center, float radius) {
    if (!alive || base<0) return;
    const float r2=radius*radius;
    bool fatal=false;
    for (int i=0;i<POINT_COUNT;++i) {
        if (i==POGO_TOP || i==POGO_BOTTOM || detached[i]) continue;
        VerletPoint& p=world.points[base+i];
        const float dx=p.position.x-center.x, dy=p.position.y-center.y;
        const float d2=dx*dx+dy*dy;
        if (d2>r2) continue;
        const float distance=sqrtf(d2);
        const float strength=(1.0f-distance/radius);
        const float inv=distance>0.01f ? 1.0f/distance : 0.0f;
        p.previous.x-=dx*inv*strength*18.0f;
        p.previous.y-=dy*inv*strength*18.0f+strength*5.0f;
        if (i==HEAD || i==NECK || i==CHEST || i==HIP) fatal=true;
        else if (i==LEFT_HAND || i==RIGHT_HAND || i==LEFT_FOOT || i==RIGHT_FOOT)
            DetachPoint(world,i);
    }
    if (fatal) {
        alive=false;
        // Fatal torso/head hits collapse the main rig; detached pieces remain as inert ragdoll points.
        for (size_t c=0;c<world.constraints.size();++c) {
            const int a=world.constraints[c].a;
            const int b=world.constraints[c].b;
            if ((a>=base && a<base+POINT_COUNT) || (b>=base && b<base+POINT_COUNT))
                world.constraints[c].stiffness=0.0f;
        }
    }
}

void PogoRider::Update(VerletWorld& world, const GameControls& controls, float dt) {
    if (base<0 || dt<=0.0f || !alive) return;
    const float drive=controls.moveX*220.0f*dt;
    for (int i=0;i<POINT_COUNT;++i) {
        VerletPoint& p=world.points[base+i];
        if (p.pinned || detached[i]) continue;
        p.position.x+=drive;
        p.previous.x+=drive;
    }

    VerletPoint& chest=world.points[base+CHEST];
    if (pogoAttached) {
        const float lean=controls.lean*180.0f*dt;
        chest.position.x+=lean;
        chest.previous.x+=lean;
        VerletPoint& head=world.points[base+HEAD];
        head.position.x+=lean*1.25f;
        head.previous.x+=lean*1.25f;
    } else {
        if (links[3]>=0) world.constraints[links[3]].stiffness=0.0f;
        if (links[4]>=0) world.constraints[links[4]].stiffness=0.0f;
        if (links[7]>=0) world.constraints[links[7]].stiffness=0.0f;
        // With the pogo released, the right stick directly aims both hands in 2D.
        const float targetX=controls.armX*42.0f;
        const float targetY=controls.armY*42.0f;
        for (int side=0;side<2;++side) {
            const int hand=base+(side==0?LEFT_HAND:RIGHT_HAND);
            VerletPoint& h=world.points[hand];
            const float sideOffset=side==0?-18.0f:18.0f;
            const float tx=chest.position.x+sideOffset+targetX;
            const float ty=chest.position.y+targetY+10.0f;
            h.position.x+=(tx-h.position.x)*0.22f;
            h.position.y+=(ty-h.position.y)*0.22f;
            h.previous=h.position;
        }
    }

    if (controls.pogoDropPressed && pogoAttached) {
        pogoAttached=false;
        for (int i=9;i<=12;++i)
            if (links[i]>=0 && links[i]<(int)world.constraints.size())
                world.constraints[links[i]].stiffness=0.0f;
        // Give the released pogo a little independent momentum.
        VerletPoint& stick=world.points[base+POGO_BOTTOM];
        stick.previous.x-=controls.moveX*3.0f;
    }

    if (pogoAttached && pogoConstraint>=0 && pogoConstraint<(int)world.constraints.size()) {
        DistanceConstraint& spring=world.constraints[pogoConstraint];
        spring.restLength=controls.pogo ? 42.0f : 66.0f;
    }
    if (pogoAttached && !controls.pogo && pogoWasPressed) {
        VerletPoint& pogoBottom=world.points[base+POGO_BOTTOM];
        pogoBottom.previous.y+=180.0f*dt;
    }
    pogoWasPressed=controls.pogo;
}
