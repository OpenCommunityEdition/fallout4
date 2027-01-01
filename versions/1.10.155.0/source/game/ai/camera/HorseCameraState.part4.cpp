#include "f4_common.h"
#include <cstdlib>
#include "NiRefObject.h"

// @f4 0x1412477f0
// HorseCameraState::HandleEvent   horsecamerastate.cpp:187
namespace f4m_141247800 {
extern "C" void BSFixedString_ctor(void* str, const char* text);
extern "C" void atexit_f(void* cleanup);
extern "C" void ThirdPersonState_HandleEvent(void* state, const void* event);

extern uint8_t DAT_145a59220[];
extern uint32_t DAT_145a59228;
extern uint8_t QTogglePOV_2_destroy_TogglePOVStr;
extern uint64_t NiPoint2_ZERO;
extern const char DAT_142d07bd0[];

struct IDEvent
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual uint64_t* GetName() = 0;
};

struct ButtonEvent : IDEvent
{
    uint8_t pad18[0x20];
    uint32_t type;
    uint8_t pad28[0x10];
    float value;
    float heldDownSecs;
};

struct ThirdPersonState
{
    virtual void HandleEvent(const ButtonEvent* event);
    uint8_t pad08[0xb8];
    uint64_t mountHandle;
    float lastHorseHeading;
    bool atMaxHorseAngle;
};

struct HorseCameraState : ThirdPersonState
{
    virtual void HandleEvent(const ButtonEvent* apEvent);
};

// src: PC_PDB_2019 0x141247800
void HorseCameraState::HandleEvent(const ButtonEvent* apEvent)
{
    if (*(uint8_t*)((uint8_t*)this + 0x12e) != 0)
    {
        uint32_t flags = DAT_145a59228;
        if ((flags & 1) == 0)
        {
            flags |= 1;
            DAT_145a59228 = flags;
            BSFixedString_ctor(DAT_145a59220, DAT_142d07bd0);
            atexit_f(&QTogglePOV_2_destroy_TogglePOVStr);
        }

        uint64_t* eventName = ((IDEvent*)apEvent)->GetName();
        if (*eventName == *(uint64_t*)DAT_145a59220)
        {
            if (*(float*)((uint8_t*)apEvent + 0x38) == 0.0f &&
                *(float*)((uint8_t*)apEvent + 0x3c) >= 0.0f)
            {
                *(uint64_t*)((uint8_t*)this + 0xc0) = NiPoint2_ZERO;
                *(uint32_t*)((uint8_t*)apEvent + 0x24) = 2;
                return;
            }
        }
    }

    ThirdPersonState_HandleEvent(this, apEvent);
}
}   // namespace f4m_141247800
