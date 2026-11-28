#pragma once
#include <xtl.h>
#include <vector>
#include "../physics/Verlet.h"
#include "../render/Renderer.h"

enum TestObjectType {
    TEST_HARPOON,
    TEST_BOTTLE,
    TEST_BASKETBALL,
    TEST_CHARACTER,
    TEST_TRIGGER,
    TEST_MINE
};

struct TestObject {
    TestObjectType type;
    Vec2 position;
    Vec2 velocity;
    float radius;
    float timer;
    bool active;
    bool fired;
    TestObject(TestObjectType t, float x, float y, float r)
        : type(t), position(x,y), velocity(0,0), radius(r), timer(0), active(true), fired(false) {}
};

class SampleLevel {
public:
    std::vector<TestObject> objects;
    bool checkpointReached;
    bool finishReached;
    bool harpoonHit;
    bool explosionThisFrame;
    bool explosionJustTriggered;
    Vec2 explosionPosition;
    float explosionRadius;
    float explosionTimer;
    int heldObject;
    bool holdingRightHand;
    void Load();
    void Update(const Vec2& riderPosition, const Vec2& leftHand, const Vec2& rightHand,
                bool grabPressed, bool releasePressed, float dt);
    void Draw(Renderer& renderer);
};
