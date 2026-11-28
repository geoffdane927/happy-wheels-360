#pragma once
#include <xtl.h>

// The Xbox 360 XDK exposes the XInput ABI through the system libraries, but
// some XDK installations do not ship a standalone xinput.h in the include path.
// Keep the small subset used by this game local so the project does not depend
// on the desktop Windows XInput SDK.
#ifndef HAPPY_WHEELS_XINPUT_TYPES
#define HAPPY_WHEELS_XINPUT_TYPES
typedef struct _HW_XINPUT_GAMEPAD {
    WORD wButtons;
    BYTE bLeftTrigger;
    BYTE bRightTrigger;
    SHORT sThumbLX;
    SHORT sThumbLY;
    SHORT sThumbRX;
    SHORT sThumbRY;
} HW_XINPUT_GAMEPAD;

typedef struct _HW_XINPUT_STATE {
    DWORD dwPacketNumber;
    HW_XINPUT_GAMEPAD Gamepad;
} HW_XINPUT_STATE;
#endif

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

extern "C" DWORD WINAPI XInputGetState(DWORD dwUserIndex, HW_XINPUT_STATE* pState);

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
