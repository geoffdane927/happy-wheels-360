#pragma once
#include <vector>

struct Vec2 {
    float x, y;
    Vec2() : x(0), y(0) {}
    Vec2(float px, float py) : x(px), y(py) {}
    Vec2 operator+(const Vec2& b) const { return Vec2(x+b.x,y+b.y); }
    Vec2 operator-(const Vec2& b) const { return Vec2(x-b.x,y-b.y); }
    Vec2 operator*(float s) const { return Vec2(x*s,y*s); }
    Vec2& operator+=(const Vec2& b) { x+=b.x; y+=b.y; return *this; }
    Vec2& operator-=(const Vec2& b) { x-=b.x; y-=b.y; return *this; }
};

struct VerletPoint {
    Vec2 position;
    Vec2 previous;
    float inverseMass;
    bool pinned;
    VerletPoint() : inverseMass(1.0f), pinned(false) {}
    VerletPoint(const Vec2& p, float mass=1.0f)
        : position(p), previous(p), inverseMass(mass > 0.0f ? 1.0f/mass : 0.0f), pinned(mass <= 0.0f) {}
};

struct DistanceConstraint {
    int a, b;
    float restLength;
    float stiffness;
    DistanceConstraint(int pa, int pb, float length, float strength=1.0f)
        : a(pa), b(pb), restLength(length), stiffness(strength) {}
};

class VerletWorld {
public:
    std::vector<VerletPoint> points;
    std::vector<DistanceConstraint> constraints;
    Vec2 gravity;
    float damping;
    float groundY;
    float leftWall, rightWall;
    int solverIterations;

    VerletWorld();
    int AddPoint(const Vec2& p, float mass=1.0f);
    int AddConstraint(int a, int b, float stiffness=1.0f);
    void Step(float dt);
    void SolveConstraints();
    void CollidePoint(VerletPoint& p);
    void Clear();
};
