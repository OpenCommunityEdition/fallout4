#include "f4_common.h"
#include <string.h>

// @f4 0x141b32570
// BSPCGamepadDevice::Poll   bspcgamepaddevice.cpp:36
namespace f4m_141b32580 {
struct __declspec(align(8)) GamepadState {
    unsigned packet;
    unsigned short buttons;
    unsigned char leftTrigger, rightTrigger;
    short leftX, leftY, rightX, rightY;
    float leftValue, rightValue, lx, ly, rx, ry;
};

struct ThumbstickDirectionHandler {
    float fRepeatTimer, fLongRepeatRate, fShortRepeatRate;
    int eLastPressedDir;
    unsigned uiNumRepeats;
    float fHeldTime;
    bool bRepeat, bDebounce;
};

struct GamepadHandler {
    struct Methods {
        void *deviceMethods[14];
        void (*disconnect)(GamepadHandler *);
    } *methods;
};
struct BSPCGamepadDevice {
    virtual void Poll(float afPollDelta);
    int eDeviceType, _DeviceID;
    char DeviceButtons[48], ButtonNameIDMap[48];
    ThumbstickDirectionHandler LTDirectionHandler, RTDirectionHandler;
    int iForceGamepadID;
    bool bConnected, bListeningForInput;
    GamepadHandler *handler;
    GamepadState PrevState, CurrState;
};

extern bool DAT_143846340;
extern const unsigned short buttonEnumsA[14];
extern float DAT_143846570, DAT_143846588, DAT_143846540, DAT_1438465a0, DAT_143846558;
struct BSInputEventQueue;
extern BSInputEventQueue *DAT_145a5fa60;
extern unsigned XInputGetState(int, GamepadState *);
extern void BSInputDevice_CreateButtonEvent(BSPCGamepadDevice *, int, float, bool, bool);
extern float BSGamepadDevice_NormalizeTriggerValue(const BSPCGamepadDevice *, int, float);
extern void BSGamepadDevice_ProcessThumbstickValue(BSPCGamepadDevice *, int, int, float, float, float &, float &);
extern void BSInputDevice_CreateButtonEvent_2(BSPCGamepadDevice *, int, float, float, float);
extern void ThumbstickDirectionHandler_HandleThumbstickEvent(ThumbstickDirectionHandler *, float, float, float, int &, int &);
extern void BSInputEventQueue_AddThumbstickEvent(BSInputEventQueue *, int, int, float, float, int, int);

// src: PC_PDB_2019 0x141b32580
void BSPCGamepadDevice::Poll(float afPollDelta)
{
    memcpy(&PrevState, &CurrState, sizeof(PrevState));
    unsigned result = 1167;
    if (_DeviceID != -1 && DAT_143846340)
        result = XInputGetState(_DeviceID, &CurrState);
    if (result == 0) {
        for (unsigned i = 0; i < 14; ++i) {
            BSInputDevice_CreateButtonEvent(this, buttonEnumsA[i], afPollDelta,
                (PrevState.buttons & buttonEnumsA[i]) != 0, (CurrState.buttons & buttonEnumsA[i]) != 0);
        }
        CurrState.leftValue = BSGamepadDevice_NormalizeTriggerValue(this, CurrState.leftTrigger, DAT_143846570);
        CurrState.rightValue = BSGamepadDevice_NormalizeTriggerValue(this, CurrState.rightTrigger, DAT_143846570);
        BSGamepadDevice_ProcessThumbstickValue(this, CurrState.leftX, CurrState.leftY, DAT_143846540,
            DAT_143846588, CurrState.lx, CurrState.ly);
        BSGamepadDevice_ProcessThumbstickValue(this, CurrState.rightX, CurrState.rightY, DAT_143846558,
            DAT_1438465a0, CurrState.rx, CurrState.ry);
        BSInputDevice_CreateButtonEvent_2(this, 9, afPollDelta, PrevState.leftValue, CurrState.leftValue);
        BSInputDevice_CreateButtonEvent_2(this, 10, afPollDelta, PrevState.rightValue, CurrState.rightValue);
        if (PrevState.lx || PrevState.ly || CurrState.lx || CurrState.ly) {
            int eprevDir = 0, ecurrDir = 0;
            ThumbstickDirectionHandler_HandleThumbstickEvent(&LTDirectionHandler, afPollDelta, CurrState.lx, CurrState.ly, eprevDir, ecurrDir);
            BSInputEventQueue_AddThumbstickEvent(DAT_145a5fa60, _DeviceID, 11, CurrState.lx, CurrState.ly, eprevDir, ecurrDir);
        }
        if (PrevState.rx || PrevState.ry || CurrState.rx || CurrState.ry) {
            int eprevDir = 0, ecurrDir = 0;
            ThumbstickDirectionHandler_HandleThumbstickEvent(&RTDirectionHandler, afPollDelta, CurrState.rx, CurrState.ry, eprevDir, ecurrDir);
            BSInputEventQueue_AddThumbstickEvent(DAT_145a5fa60, _DeviceID, 12, CurrState.rx, CurrState.ry, eprevDir, ecurrDir);
        }
    } else if (result == 1167) {
        memset(&CurrState, 0, sizeof(CurrState));
        handler->methods->disconnect(handler);
    }
}
}   // namespace f4m_141b32580
