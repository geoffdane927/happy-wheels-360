#pragma once
#include <xtl.h>
#include <xinput.h>

struct GameControls {
    float moveX;
    float lean;
    bool pogo;
    bool pausePressed;
    bool resetPressed;
    bool confirmPressed;
    bool backPressed;
    bool menuUpPressed;
    bool menuDownPressed;
    GameControls() : moveX(0), lean(0), pogo(false), pausePressed(false), resetPressed(false),
        confirmPressed(false), backPressed(false), menuUpPressed(false), menuDownPressed(false) {}
};

class ControlEngine {
public:
    ControlEngine();
    void Poll(GameControls& out);
private:
    XINPUT_STATE previous;
    bool havePrevious;
};
