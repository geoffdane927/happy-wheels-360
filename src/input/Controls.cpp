#include "Controls.h"

static float NormalizeStick(SHORT value, SHORT deadzone) {
    if (value > -deadzone && value < deadzone) return 0.0f;
    float v=(float)value/32767.0f;
    if (v>1.0f) v=1.0f;
    if (v<-1.0f) v=-1.0f;
    return v;
}

ControlEngine::ControlEngine() : havePrevious(false) {
    ZeroMemory(&previous,sizeof(previous));
}

void ControlEngine::Poll(GameControls& out) {
    XINPUT_STATE state;
    ZeroMemory(&state,sizeof(state));
    if (XInputGetState(0,&state)!=ERROR_SUCCESS) {
        out=GameControls();
        havePrevious=false;
        return;
    }
    out.moveX=NormalizeStick(state.Gamepad.sThumbLX,XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE);
    out.lean=NormalizeStick(state.Gamepad.sThumbRX,XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE);
    if (state.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_LEFT) out.moveX=-1.0f;
    if (state.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_RIGHT) out.moveX=1.0f;
    out.pogo=(state.Gamepad.wButtons & XINPUT_GAMEPAD_A)!=0;
    out.pausePressed=havePrevious &&
        ((state.Gamepad.wButtons & XINPUT_GAMEPAD_START)!=0) &&
        ((previous.Gamepad.wButtons & XINPUT_GAMEPAD_START)==0);
    out.resetPressed=havePrevious &&
        ((state.Gamepad.wButtons & XINPUT_GAMEPAD_BACK)!=0) &&
        ((previous.Gamepad.wButtons & XINPUT_GAMEPAD_BACK)==0);
    previous=state;
    havePrevious=true;
}
