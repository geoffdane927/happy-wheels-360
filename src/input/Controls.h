#pragma once
#include <xtl.h>

// xtl.h already declares the Xbox 360 XInput API and its native state type.
// Alias that SDK type instead of redeclaring XInputGetState with a conflicting
// C-linkage signature.
typedef XINPUT_STATE HW_XINPUT_STATE;

#ifndef XINPUT_GAMEPAD_DPAD_UP
#define XINPUT_GAMEPAD_DPAD_UP       0x0001
#define XINPUT_GAMEPAD_DPAD_DOWN     0x0002
#define XINPUT_GAMEPAD_DPAD_LEFT     0x0004
#define XINPUT_GAMEPAD_DPAD_RIGHT    0x0008
#define XINPUT_GAMEPAD_START         0x0010
#define XINPUT_GAMEPAD_BACK          0x0020
#define XINPUT_GAMEPAD_A             0x1000
#define XINPUT_GAMEPAD_B             0x2000
#define XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE  7849
#define XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE 8689
#endif

#ifndef ERROR_SUCCESS
#define ERROR_SUCCESS 0L
#endif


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
    HW_XINPUT_STATE previous;
    bool havePrevious;
};
