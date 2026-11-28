#pragma once
#include "../physics/Verlet.h"
#include "../input/Controls.h"

class PogoRider {
public:
    enum { HEAD, NECK, CHEST, HIP, LEFT_HAND, RIGHT_HAND, LEFT_FOOT, RIGHT_FOOT, POGO_TOP, POGO_BOTTOM, POINT_COUNT };
    PogoRider();
    void Reset(VerletWorld& world, float x, float y);
    void Update(VerletWorld& world, const GameControls& controls, float dt);
    int PointIndex(int localIndex) const { return base+localIndex; }
    bool IsBuilt() const { return base>=0; }
private:
    int base;
    int pogoConstraint;
    bool pogoWasPressed;
};
