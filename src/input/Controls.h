#pragma once
#include <xtl.h>
#include <xinput.h>

struct GameControls {
    float lean;
    float armX;
    float armY;
    bool pogo;
    bool pausePressed;
    bool resetPressed;
    bool confirmPressed;
    bool backPressed;
    bool menuUpPressed;
    bool menuDownPressed;
    bool grabPressed;
    bool releasePressed;
    GameControls() : lean(0), armX(0), armY(0), pogo(false), pausePressed(false),
        resetPressed(false), confirmPressed(false), backPressed(false), menuUpPressed(false),
        menuDownPressed(false), grabPressed(false), releasePressed(false) {}
};

class ControlEngine {
public:
    ControlEngine();
    void Poll(GameControls& out);
private:
    XINPUT_STATE previous;
    bool havePrevious;
};