#include "PogoRider.h"
#include <math.h>

static float ClampFloat(float v, float lo, float hi) {
    if (v<lo) return lo;
    if (v>hi) return hi;
    return v;
}

static float Length2D(float x,float y) { return sqrtf(x*x+y*y); }

static void MovePointWithoutVelocity(VerletPoint& p, const Vec2& target, float amount) {
    const float dx=(target.x-p.position.x)*amount;
    const float dy=(target.y-p.position.y)*amount;
    p.position.x+=dx; p.position.y+=dy;
    p.previous.x+=dx; p.previous.y+=dy;
}

PogoRider::PogoRider()
    : base(-1), pogoConstraint(-1), surfaceGrabHand(-1), surfaceGrabHand2(-1), surfaceGrabConstraint(-1), surfaceGrabConstraint2(-1), surfaceGrabAnchor(0,0),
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
    surfaceGrabHand2=-1;
    surfaceGrabConstraint=-1;
    surfaceGrabConstraint2=-1;
    for (int i=0;i<POINT_COUNT;++i) detached[i]=false;

    // Lock both hands to the handlebar and both feet to the pegs while mounted.
    const int mountPoints[4]={LEFT_HAND,RIGHT_HAND,LEFT_FOOT,RIGHT_FOOT};
    for (int i=0;i<4;++i) {
        VerletPoint& p=world.points[base+mountPoints[i]];
        p.pinned=true;
        p.inverseMass=0.0f;
    }
}

void PogoRider::DetachPoint(VerletWorld& world, int localPoint) {
    if (localPoint<0 || localPoint>=POINT_COUNT || base<0) return;
    detached[localPoint]=true;
    if (surfaceGrabHand==localPoint || surfaceGrabHand2==localPoint) {
        VerletPoint& grabbed=world.points[base+localPoint];
        grabbed.pinned=false; grabbed.inverseMass=1.0f; grabbed.previous=grabbed.position;
        const int constraint=(surfaceGrabHand==localPoint)?surfaceGrabConstraint:surfaceGrabConstraint2;
        if (constraint>=0 && constraint<(int)world.constraints.size()) world.constraints[constraint].stiffness=0.0f;
        if (surfaceGrabHand==localPoint) { surfaceGrabHand=-1; surfaceGrabConstraint=-1; }
        else { surfaceGrabHand2=-1; surfaceGrabConstraint2=-1; }
    }
    if (localPoint==LEFT_HAND || localPoint==RIGHT_HAND || localPoint==LEFT_FOOT || localPoint==RIGHT_FOOT) {
        VerletPoint& limb=world.points[base+localPoint];
        limb.pinned=false; limb.inverseMass=1.0f; limb.previous=limb.position;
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
        if (surfaceGrabHand>=0 || surfaceGrabHand2>=0) {
            const int firstGrab=surfaceGrabHand>=0?surfaceGrabHand:surfaceGrabHand2;
            VerletPoint& grabbed=world.points[base+firstGrab];
            grabbed.pinned=false; grabbed.inverseMass=1.0f; grabbed.previous=grabbed.position;
            surfaceGrabHand=-1; surfaceGrabHand2=-1;
            surfaceGrabConstraint=-1; surfaceGrabConstraint2=-1;
        }
        for (int p=0;p<POINT_COUNT;++p) {
            VerletPoint& part=world.points[base+p];
            if (part.pinned) { part.pinned=false; part.inverseMass=1.0f; part.previous=part.position; }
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
    if (!pogoAttached && controls.grabPressed && (surfaceGrabHand<0 || surfaceGrabHand2<0)) {
        float best=38.0f;
        int bestHand=-1;
        Vec2 bestAnchor;
        const int hands[2]={LEFT_HAND,RIGHT_HAND};
        for (int h=0;h<2;++h) {
            const int local=hands[h];
            if (detached[local] || local==surfaceGrabHand || local==surfaceGrabHand2) continue;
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
            surfaceGrabAnchor=bestAnchor;
            VerletPoint& hand=world.points[base+bestHand];
            hand.position=bestAnchor;
            hand.previous=bestAnchor;
            hand.pinned=true;
            hand.inverseMass=0.0f;
            const int tether=world.AddConstraint(base+CHEST,base+bestHand,0.82f);
            if (surfaceGrabHand<0) { surfaceGrabHand=bestHand; surfaceGrabConstraint=tether; }
            else { surfaceGrabHand2=bestHand; surfaceGrabConstraint2=tether; }
        }
    }

    // LT releases a surface grip first; otherwise it releases the pogo.
    if (controls.releasePressed) {
        if (surfaceGrabHand>=0 || surfaceGrabHand2>=0) {
            const int grabbedHands[2]={surfaceGrabHand,surfaceGrabHand2};
            const int tethers[2]={surfaceGrabConstraint,surfaceGrabConstraint2};
            for (int i=0;i<2;++i) if (grabbedHands[i]>=0) {
                VerletPoint& hand=world.points[base+grabbedHands[i]];
                hand.pinned=false; hand.inverseMass=1.0f; hand.previous=hand.position;
                if (tethers[i]>=0 && tethers[i]<(int)world.constraints.size())
                    world.constraints[tethers[i]].stiffness=0.0f;
            }
            surfaceGrabHand=-1; surfaceGrabHand2=-1;
            surfaceGrabConstraint=-1; surfaceGrabConstraint2=-1;
        } else if (pogoAttached) {
            pogoAttached=false;
            for (int i=9;i<=12;++i)
                if (links[i]>=0 && links[i]<(int)world.constraints.size())
                    world.constraints[links[i]].stiffness=0.0f;
            const int mountPoints[4]={LEFT_HAND,RIGHT_HAND,LEFT_FOOT,RIGHT_FOOT};
            for (int i=0;i<4;++i) {
                VerletPoint& p=world.points[base+mountPoints[i]];
                p.pinned=false; p.inverseMass=1.0f; p.previous=p.position;
            }
        }
    }

    VerletPoint& chest=world.points[base+CHEST];
    VerletPoint& head=world.points[base+HEAD];
    VerletPoint& pogoTop=world.points[base+POGO_TOP];
    VerletPoint& pogoBottom=world.points[base+POGO_BOTTOM];
    if (pogoAttached) {
        // Keep the pogo vertical. The rider follows an upright pose, but the
        // left stick rotates the whole torso around the handlebar instead of
        // merely shoving the torso sideways (which caused the handstand lock).
        MovePointWithoutVelocity(pogoBottom,Vec2(pogoTop.position.x,pogoBottom.position.y),ClampFloat(dt*12.0f,0.0f,0.35f));
        const float leanAngle=ClampFloat(controls.lean,-1.0f,1.0f)*0.72f;
        const float ca=cosf(leanAngle), sa=sinf(leanAngle);
        const Vec2 targetHip(pogoTop.position.x+sa*18.0f,pogoTop.position.y-ca*18.0f);
        const Vec2 targetChest(pogoTop.position.x+sa*45.0f,pogoTop.position.y-ca*45.0f);
        const Vec2 targetNeck(pogoTop.position.x+sa*66.0f,pogoTop.position.y-ca*66.0f);
        const Vec2 targetHead(pogoTop.position.x+sa*88.0f,pogoTop.position.y-ca*88.0f);
        MovePointWithoutVelocity(world.points[base+HIP],targetHip,0.55f);
        MovePointWithoutVelocity(chest,targetChest,0.55f);
        MovePointWithoutVelocity(world.points[base+NECK],targetNeck,0.55f);
        MovePointWithoutVelocity(head,targetHead,0.55f);

        // The hands follow the handlebar; feet follow the two foot pegs.
        const int mountPoints[4]={LEFT_HAND,RIGHT_HAND,LEFT_FOOT,RIGHT_FOOT};
        const Vec2 mountTargets[4]={
            Vec2(pogoTop.position.x-18.0f,pogoTop.position.y-2.0f),
            Vec2(pogoTop.position.x+18.0f,pogoTop.position.y-2.0f),
            Vec2(pogoBottom.position.x-8.0f,pogoBottom.position.y-36.0f),
            Vec2(pogoBottom.position.x+8.0f,pogoBottom.position.y-36.0f)
        };
        for (int i=0;i<4;++i) {
            VerletPoint& p=world.points[base+mountPoints[i]];
            if (!detached[mountPoints[i]]) {
                p.pinned=true; p.inverseMass=0.0f;
                p.position=mountTargets[i]; p.previous=mountTargets[i];
            }
        }
    } else if (surfaceGrabHand>=0 || surfaceGrabHand2>=0) {
        // Lean now drives the torso around the planted hand for floor crawling.
        const float crawl=controls.lean*115.0f*dt;
        chest.position.x+=crawl; chest.previous.x+=crawl;
        world.points[base+HIP].position.x+=crawl*0.72f;
        world.points[base+HIP].previous.x+=crawl*0.72f;
        head.position.x+=crawl*0.85f; head.previous.x+=crawl*0.85f;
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
        const bool planted=(surfaceGrabHand==local || surfaceGrabHand2==local);
        const float shoulderOffset=side==0?-10.0f:10.0f;
        float dx=sx, dy=sy;
        if (stickLength<0.08f) { dx=side==0?-0.55f:0.55f; dy=0.83f; }
        if (!pogoAttached && !planted) {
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
        }

        // Recalculate the elbow even for a planted hand, keeping the arm visible.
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

    if (pogoAttached && pogoConstraint>=0 && pogoConstraint<(int)world.constraints.size()) {
        DistanceConstraint& spring=world.constraints[pogoConstraint];
        spring.restLength=controls.pogo ? 40.0f : 66.0f;
        if (pogoWasPressed && !controls.pogo) {
            // A gentle, vertical spring rebound. Spread the impulse through
            // the rider's torso so the launch scales with the character mass
            // instead of kicking the pogo sideways through a single point.
            const float launchSpeed=72.0f;
            pogoBottom.previous.y+=launchSpeed*dt;
            const int bodyPoints[4]={HIP,CHEST,NECK,HEAD};
            const float share[4]={0.30f,0.24f,0.16f,0.10f};
            for (int i=0;i<4;++i) {
                VerletPoint& body=world.points[base+bodyPoints[i]];
                if (!body.pinned && !detached[bodyPoints[i]])
                    body.previous.y+=launchSpeed*share[i]*dt;
            }
        }
    }
    pogoWasPressed=controls.pogo;
}