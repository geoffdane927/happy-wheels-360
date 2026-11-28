#include "Verlet.h"
#include <math.h>

static float Distance(const Vec2& a, const Vec2& b) {
    const float x=b.x-a.x, y=b.y-a.y;
    return sqrtf(x*x+y*y);
}

VerletWorld::VerletWorld()
    : gravity(0.0f, 980.0f), damping(0.995f), groundY(430.0f),
      leftWall(12.0f), rightWall(788.0f), solverIterations(8) {}

int VerletWorld::AddPoint(const Vec2& p, float mass) {
    points.push_back(VerletPoint(p,mass));
    return (int)points.size()-1;
}

void VerletWorld::AddConstraint(int a, int b, float stiffness) {
    if (a < 0 || b < 0 || a >= (int)points.size() || b >= (int)points.size() || a == b) return;
    constraints.push_back(DistanceConstraint(a,b,Distance(points[a].position,points[b].position),stiffness));
}

void VerletWorld::Step(float dt) {
    if (dt <= 0.0f) return;
    const float dt2=dt*dt;
    for (size_t i=0;i<points.size();++i) {
        VerletPoint& p=points[i];
        if (p.pinned || p.inverseMass<=0.0f) continue;
        Vec2 velocity=(p.position-p.previous)*damping;
        p.previous=p.position;
        p.position += velocity + gravity*dt2;
    }
    SolveConstraints();
    for (size_t i=0;i<points.size();++i) {
        if (!points[i].pinned) CollidePoint(points[i]);
    }
}

void VerletWorld::SolveConstraints() {
    for (int iteration=0;iteration<solverIterations;++iteration) {
        for (size_t i=0;i<constraints.size();++i) {
            const DistanceConstraint& c=constraints[i];
            VerletPoint& a=points[c.a];
            VerletPoint& b=points[c.b];
            const Vec2 delta=b.position-a.position;
            const float length=Distance(a.position,b.position);
            if (length<0.0001f) continue;
            const float wa=a.pinned?0.0f:a.inverseMass;
            const float wb=b.pinned?0.0f:b.inverseMass;
            const float total=wa+wb;
            if (total<=0.0f) continue;
            const float error=(length-c.restLength)/length*c.stiffness;
            const Vec2 correction=delta*error;
            a.position += correction*(wa/total);
            b.position -= correction*(wb/total);
        }
    }
}

void VerletWorld::CollidePoint(VerletPoint& p) {
    const float radius=3.0f;
    if (p.position.y > groundY-radius) {
        p.position.y=groundY-radius;
        // Keep a small amount of tangential motion; vertical impact is dissipated.
        p.previous.y=p.position.y;
        p.previous.x=p.position.x-(p.position.x-p.previous.x)*0.92f;
    }
    if (p.position.x < leftWall+radius) {
        p.position.x=leftWall+radius;
        p.previous.x=p.position.x;
    } else if (p.position.x > rightWall-radius) {
        p.position.x=rightWall-radius;
        p.previous.x=p.position.x;
    }
}

void VerletWorld::Clear() {
    points.clear();
    constraints.clear();
}
