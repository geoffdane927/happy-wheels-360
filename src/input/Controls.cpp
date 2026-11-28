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
    const WORD buttons=state.Gamepad.wButtons;
    const WORD oldButtons=previous.Gamepad.wButtons;
    out.moveX=NormalizeStick(state.Gamepad.sThumbLX,XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE);
    out.lean=NormalizeStick(state.Gamepad.sThumbRX,XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE);
    out.armX=NormalizeStick(state.Gamepad.sThumbRX,XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE);
    out.armY=NormalizeStick(state.Gamepad.sThumbRY,XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE);
    if (buttons & XINPUT_GAMEPAD_DPAD_LEFT) out.moveX=-1.0f;
    if (buttons & XINPUT_GAMEPAD_DPAD_RIGHT) out.moveX=1.0f;
    out.pogo=(buttons & XINPUT_GAMEPAD_A)!=0;
    out.confirmPressed=havePrevious && (buttons & XINPUT_GAMEPAD_A) && !(oldButtons & XINPUT_GAMEPAD_A);
    out.grabPressed=havePrevious && (buttons & XINPUT_GAMEPAD_X) && !(oldButtons & XINPUT_GAMEPAD_X);
    out.pogoDropPressed=havePrevious && (buttons & XINPUT_GAMEPAD_B) && !(oldButtons & XINPUT_GAMEPAD_B);
    out.backPressed=havePrevious && (buttons & XINPUT_GAMEPAD_Y) && !(oldButtons & XINPUT_GAMEPAD_Y);
    out.pausePressed=havePrevious && (buttons & XINPUT_GAMEPAD_START) && !(oldButtons & XINPUT_GAMEPAD_START);
    out.resetPressed=havePrevious && (buttons & XINPUT_GAMEPAD_BACK) && !(oldButtons & XINPUT_GAMEPAD_BACK);
    out.menuUpPressed=havePrevious && (buttons & XINPUT_GAMEPAD_DPAD_UP) && !(oldButtons & XINPUT_GAMEPAD_DPAD_UP);
    out.menuDownPressed=havePrevious && (buttons & XINPUT_GAMEPAD_DPAD_DOWN) && !(oldButtons & XINPUT_GAMEPAD_DPAD_DOWN);
    previous=state;
    havePrevious=true;
}
