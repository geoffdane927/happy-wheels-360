#include "PogoRider.h"
#include <math.h>

static float ClampFloat(float v, float lo, float hi) {
    if (v<lo) return lo;
    if (v>hi) return hi;
    return v;
}

static float Length2D(float x,float y) { return sqrtf(x*x+y*y); }

PogoRider::PogoRider()
    : base(-1), pogoConstraint(-1), surfaceGrabHand(-1), surfaceGrabAnchor(0,0),
      pogoWasPressed(false), pogoAttached(true), alive(true) {
    for (int i=0;i<POINT_COUNT;++i) detached[i]=false;
    for (int i=0;i<13;++i) links[i]=-1;
}

void PogoRider::Reset(VerletWorld& world, float x, float y) {
    base=(int)world.points.size();
    world.AddPoint(Vec2(x,y));
    world.AddPoint(Vec2(x,y+22));
    world.AddPoint(Vec2(x,y+43));
    world.AddPoint(Vec2(x,y+70));
    world.AddPoint(Vec2(x-22,y+48));
    world.AddPoint(Vec2(x+22,y+48));
    world.AddPoint(Vec2(x-7,y+112));
    world.AddPoint(Vec2(x+7,y+112));
    world.AddPoint(Vec2(x,y+88));
    world.AddPoint(Vec2(x,y+154));
    world.AddPoint(Vec2(x-13,y+47));
    world.AddPoint(Vec2(x+13,y+47));
    links[0]=world.AddConstraint(base+HEAD,base+NECK,1.0f);
    links[1]=world.AddConstraint(base+NECK,base+CHEST,1.0f);
    links[2]=world.AddConstraint(base+CHEST,base+HIP,1.0f);
    links[3]=world.AddConstraint(base+CHEST,base+LEFT_HAND,0.0f);
    links[4]=world.AddConstraint(base+CHEST,base+RIGHT_HAND,0.0f);
    links[5]=world.AddConstraint(base+HIP,base+LEFT_FOOT,0.9f);
    links[6]=world.AddConstraint(base+HIP,base+RIGHT_FOOT,0.9f);
    links[7]=world.AddConstraint(base+LEFT_HAND,base+RIGHT_HAND,0.0f);
    links[8]=world.AddConstraint(base+LEFT_FOOT,base+RIGHT_FOOT,0.65f);
    links[9]=world.AddConstraint(base+HIP,base+POGO_TOP,0.95f);
    pogoConstraint=world.AddConstraint(base+POGO_TOP,base+POGO_BOTTOM,0.9f);
    links[10]=pogoConstraint;
    links[11]=world.AddConstraint(base+POGO_BOTTOM,base+LEFT_FOOT,0.7f);
    links[12]=world.AddConstraint(base+POGO_BOTTOM,base+RIGHT_FOOT,0.7f);
    pogoWasPressed=false;
    pogoAttached=true;
    alive=true;
    surfaceGrabHand=-1;
    for (int i=0;i<POINT_COUNT;++i) detached[i]=false;
}

void PogoRider::DetachPoint(VerletWorld& world, int localPoint) {
    if (localPoint<0 || localPoint>=POINT_COUNT || base<0) return;
    detached[localPoint]=true;
    if (surfaceGrabHand==localPoint) {
        VerletPoint& grabbed=world.points[base+localPoint];
        grabbed.pinned=false; grabbed.inverseMass=1.0f; grabbed.previous=grabbed.position;
        surfaceGrabHand=-1;
    }
    const int index=base+localPoint;
    for (size_t i=0;i<world.constraints.size();++i)
        if (world.constraints[i].a==index || world.constraints[i].b==index)
            world.constraints[i].stiffness=0.0f;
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
        else if (i==LEFT_HAND || i==RIGHT_HAND || i==LEFT_FOOT || i==RIGHT_FOOT) DetachPoint(world,i);
    }
    if (fatal) {
        alive=false;
        if (surfaceGrabHand>=0) {
            VerletPoint& grabbed=world.points[base+surfaceGrabHand];
            grabbed.pinned=false; grabbed.inverseMass=1.0f; grabbed.previous=grabbed.position;
            surfaceGrabHand=-1;
        }
        for (size_t c=0;c<world.constraints.size();++c) {
            const int a=world.constraints[c].a, b=world.constraints[c].b;
            if ((a>=base && a<base+POINT_COUNT) || (b>=base && b<base+POINT_COUNT))
                world.constraints[c].stiffness=0.0f;
        }
    }
}

void PogoRider::Update(VerletWorld& world, const GameControls& controls, float dt) {
    if (base<0 || dt<=0.0f || !alive) return;

    // In ragdoll mode, RT latches the nearest hand to the floor or a side wall.
    if (!pogoAttached && controls.grabPressed && surfaceGrabHand<0) {
        float best=38.0f;
        int bestHand=-1;
        Vec2 bestAnchor;
        const int hands[2]={LEFT_HAND,RIGHT_HAND};
        for (int h=0;h<2;++h) {
            const int local=hands[h];
            if (detached[local]) continue;
            const Vec2 p=world.points[base+local].position;
            const float floorY=world.groundY-3.0f;
            const float floorD=Length2D(0.0f,floorY-p.y);
            if (p.x>world.leftWall+5.0f && p.x<world.rightWall-5.0f && floorD<best) {
                best=floorD; bestHand=local; bestAnchor=Vec2(p.x,floorY);
            }
            const float leftX=world.leftWall+3.0f;
            const float leftD=Length2D(p.x-leftX,0.0f);
            if (p.y<world.groundY-4.0f && leftD<best) {
                best=leftD; bestHand=local; bestAnchor=Vec2(leftX,p.y);
            }
            const float rightX=world.rightWall-3.0f;
            const float rightD=Length2D(p.x-rightX,0.0f);
            if (p.y<world.groundY-4.0f && rightD<best) {
                best=rightD; bestHand=local; bestAnchor=Vec2(rightX,p.y);
            }
        }
        if (bestHand>=0) {
            surfaceGrabHand=bestHand;
            surfaceGrabAnchor=bestAnchor;
            VerletPoint& hand=world.points[base+bestHand];
            hand.position=bestAnchor;
            hand.previous=bestAnchor;
            hand.pinned=true;
            hand.inverseMass=0.0f;
        }
    }

    // LT releases a surface grip first; otherwise it releases the pogo.
    if (controls.releasePressed) {
        if (surfaceGrabHand>=0) {
            VerletPoint& hand=world.points[base+surfaceGrabHand];
            hand.pinned=false;
            hand.inverseMass=1.0f;
            hand.previous=hand.position;
            surfaceGrabHand=-1;
        } else if (pogoAttached) {
            pogoAttached=false;
            for (int i=9;i<=12;++i)
                if (links[i]>=0 && links[i]<(int)world.constraints.size())
                    world.constraints[links[i]].stiffness=0.0f;
        }
    }

    VerletPoint& chest=world.points[base+CHEST];
    VerletPoint& head=world.points[base+HEAD];
    if (pogoAttached) {
        const float lean=controls.lean*155.0f*dt;
        chest.position.x+=lean;
        chest.previous.x+=lean;
        head.position.x+=lean*1.2f;
        head.previous.x+=lean*1.2f;
    }

    // Radial stick magnitude controls arm extension: center = tucked, edge = extended.
    float sx=controls.armX, sy=-controls.armY;
    float stickLength=Length2D(sx,sy);
    if (stickLength>1.0f) { sx/=stickLength; sy/=stickLength; stickLength=1.0f; }
    const float reach=18.0f+stickLength*31.0f;
    for (int side=0;side<2;++side) {
        const int local=side==0?LEFT_HAND:RIGHT_HAND;
        const int elbowLocal=side==0?LEFT_ELBOW:RIGHT_ELBOW;
        if (detached[local]) continue;
        VerletPoint& hand=world.points[base+local];
        if (surfaceGrabHand==local) continue;
        const float shoulderOffset=side==0?-10.0f:10.0f;
        float dx=sx, dy=sy;
        if (stickLength<0.08f) { dx=side==0?-0.55f:0.55f; dy=0.83f; }
        const float tx=chest.position.x+shoulderOffset+dx*reach;
        const float ty=chest.position.y+dy*reach;
        float vx=hand.position.x-hand.previous.x;
        float vy=hand.position.y-hand.previous.y;
        const float desiredX=ClampFloat((tx-hand.position.x)*0.20f,-7.5f,7.5f);
        const float desiredY=ClampFloat((ty-hand.position.y)*0.20f,-7.5f,7.5f);
        vx=ClampFloat(vx*0.72f+(desiredX-vx)*0.28f,-8.0f,8.0f);
        vy=ClampFloat(vy*0.72f+(desiredY-vy)*0.28f,-8.0f,8.0f);
        hand.previous=hand.position;
        hand.position.x+=vx;
        hand.position.y+=vy;

        // Two-bone inverse-kinematics elbow placement (upper/lower arm = 27 units).
        const Vec2 shoulder(chest.position.x+shoulderOffset,chest.position.y);
        const float hx=hand.position.x-shoulder.x, hy=hand.position.y-shoulder.y;
        float d=Length2D(hx,hy);
        if (d<0.01f) d=0.01f;
        const float clampedD=ClampFloat(d,2.0f,53.8f);
        const float midX=shoulder.x+hx*(clampedD/(2.0f*d));
        const float midY=shoulder.y+hy*(clampedD/(2.0f*d));
        const float height=sqrtf(27.0f*27.0f-(clampedD*0.5f)*(clampedD*0.5f));
        const float perpX=-hy/d, perpY=hx/d;
        const float bend=side==0?-1.0f:1.0f;
        VerletPoint& elbow=world.points[base+elbowLocal];
        const Vec2 elbowTarget(midX+perpX*height*bend,midY+perpY*height*bend);
        elbow.previous=elbow.position;
        elbow.position.x+=(elbowTarget.x-elbow.position.x)*ClampFloat(dt*18.0f,0.0f,1.0f);
        elbow.position.y+=(elbowTarget.y-elbow.position.y)*ClampFloat(dt*18.0f,0.0f,1.0f);
    }

    // Arm extension gives a small counter-pull on the upper body while mounted.
    if (pogoAttached && stickLength>0.05f) {
        const float pull=stickLength*12.0f*dt;
        chest.position.x-=sx*pull;
        chest.previous.x-=sx*pull;
        chest.position.y-=sy*pull;
        chest.previous.y-=sy*pull;
        head.position.x-=sx*pull*0.45f;
        head.position.y-=sy*pull*0.45f;
        head.previous.x-=sx*pull*0.45f;
        head.previous.y-=sy*pull*0.45f;
    }

    if (pogoAttached && pogoConstraint>=0 && pogoConstraint<(int)world.constraints.size()) {
        DistanceConstraint& spring=world.constraints[pogoConstraint];
        spring.restLength=controls.pogo ? 40.0f : 66.0f;
        if (pogoWasPressed && !controls.pogo) {
            VerletPoint& pogoBottom=world.points[base+POGO_BOTTOM];
            pogoBottom.previous.y+=230.0f*dt;
        }
    }
    pogoWasPressed=controls.pogo;
}