#pragma once
#include "../physics/Verlet.h"
#include "../input/Controls.h"

class PogoRider {
public:
    enum { HEAD, NECK, CHEST, HIP, LEFT_HAND, RIGHT_HAND, LEFT_FOOT, RIGHT_FOOT, POGO_TOP, POGO_BOTTOM, LEFT_ELBOW, RIGHT_ELBOW, POINT_COUNT };
    PogoRider();
    void Reset(VerletWorld& world, float x, float y);
    void Update(VerletWorld& world, const GameControls& controls, float dt);
    void ApplyBlast(VerletWorld& world, const Vec2& center, float radius);
    void DetachPoint(VerletWorld& world, int localPoint);
    int PointIndex(int localIndex) const { return base+localIndex; }
    bool IsBuilt() const { return base>=0; }
    bool IsAlive() const { return alive; }
    bool PogoAttached() const { return pogoAttached; }
    bool HasSurfaceGrab() const { return surfaceGrabHand>=0 || surfaceGrabHand2>=0; }
    bool IsLimbDetached(int localPoint) const { return localPoint>=0 && localPoint<POINT_COUNT ? detached[localPoint] : false; }
private:
    int base;
    int pogoConstraint;
    int links[13];
    int surfaceGrabHand;
    int surfaceGrabHand2;
    int surfaceGrabConstraint;
    int surfaceGrabConstraint2;
    Vec2 surfaceGrabAnchor;
    bool pogoWasPressed;
    bool pogoAttached;
    bool alive;
    bool detached[POINT_COUNT];
};