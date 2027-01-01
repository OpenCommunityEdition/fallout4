#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141b2eff0
// BSPCKeyboardDevice::Initialize   bspckeyboarddevice.cpp:16
namespace f4m_141b2f000 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
};


void BSPCKeyboardDevice_Initialize(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s5();
    return;
}
}   // namespace f4m_141b2f000

// @f4 0x141b2f000
// BSPCKeyboardDevice::Poll   bspckeyboarddevice.cpp:28
namespace f4m_141b2f010 {
// src: PC_PDB_2019 0x141b2f010
class BSInputDevice {
public:
    virtual void Update();

protected:
    void CreateButtonEvent(int aiButton, float afValue, bool abNewState, bool abOldState);
};

class BSKeyboardDevice : public BSInputDevice {
};

class BSPCKeyboardDevice : public BSKeyboardDevice {
public:
    virtual void Poll(float afPollDelta);

private:
    unsigned char reserved[0x68];
    bool pPrevKeyboardStateA[256];
    bool pCurrKeyboardStateA[256];
};

void BSPCKeyboardDevice::Poll(float afPollDelta) {
    for (uint32_t i = 0; i < 256; ++i) {
        if (i == 9 && (pCurrKeyboardStateA[0xA4] || pCurrKeyboardStateA[0xA5] ||
                       pCurrKeyboardStateA[0xA0] || pCurrKeyboardStateA[0xA1]))
            continue;

        const bool prev = pPrevKeyboardStateA[i];
        if (prev || pCurrKeyboardStateA[i] != prev)
            CreateButtonEvent(static_cast<int>(i), afPollDelta, prev, pCurrKeyboardStateA[i]);
    }

    bool* dst = pPrevKeyboardStateA; const bool* src = pCurrKeyboardStateA;
    memcpy(dst, src, 256);
}
}   // namespace f4m_141b2f010

// @f4 0x141b2f120
// BSPCKeyboardDevice::Shutdown   bspckeyboarddevice.cpp:22
namespace f4m_141b2f130 {
class BSPCKeyboardDevice;

void BSPCKeyboardDevice_Shutdown(BSPCKeyboardDevice*)
{
}
}   // namespace f4m_141b2f130

// @f4 0x141b2f130
// BSPCKeyboardDevice::ClearInputState   bspckeyboarddevice.cpp:170
namespace f4m_141b2f140 {
extern "C" void* __cdecl memset(void* destination, int value, unsigned long long size);

struct State_141b2f140 {
    char unk000[0x70];
    char current[0x100];   // 70
    char previous[0x100];  // 170
};

// src: reasoned; clears both 256-byte state tables. Name unknown.
void BSPCKeyboardDevice_ClearInputState(State_141b2f140* state)
{
    memset(state->current, 0, 0x100);
    memset(state->previous, 0, 0x100);
}
}   // namespace f4m_141b2f140

// @f4 0x141b2f170
// BSPCKeyboardDevice::ProcessWinPCRawInput   bspckeyboarddevice.cpp:43
namespace f4m_141b2f180 {
struct RawKeyboardInput_141b2f180
{
    uint8_t header[0x18];       
    uint16_t makeCode;          
    uint16_t flags;             
    uint16_t reserved;          
    uint16_t virtualKey;        
};

struct KeyboardState_141b2f180
{
    uint8_t unk00[0x170];       
    uint8_t keys[0x100];        
};

extern uint32_t (*imp_MapVirtualKeyA)(uint32_t code, uint32_t mapType);

void BSPCKeyboardDevice_ProcessWinPCRawInput(KeyboardState_141b2f180* keyboard, const RawKeyboardInput_141b2f180* input)
{
    uint32_t key = input->virtualKey;
    uint32_t flags = input->flags;
    uint32_t makeCode = input->makeCode;

    if (key == 0xff)
        return;

    if (key == 0x10)
        key = imp_MapVirtualKeyA(makeCode, 3);
    else if (key == 0x90)
        imp_MapVirtualKeyA(key, 0);

    uint8_t extended = (flags >> 1) & 1;
    uint8_t mapped = (flags >> 2) & 1;
    if (mapped && key != 0x13)
        imp_MapVirtualKeyA(key, 0);

    switch (key)
    {
    case 0x11:
        key = 0xa2 + (extended != 0);
        goto store;
    case 0x12:
        key = 0xa4 + (extended != 0);
        goto store;
    case 0x2d:
        if (extended) break;
        key = 0x60;
        goto store;
    case 0x2e:
        if (extended) break;
        key = 0x6e;
        goto store;
    case 0x24:
        if (extended) break;
        key = 0x67;
        goto store;
    case 0x23:
        if (extended) break;
        key = 0x61;
        goto store;
    case 0x21:
        if (extended) break;
        key = 0x69;
        goto store;
    case 0x22:
        if (extended) break;
        key = 0x63;
        goto store;
    case 0x25:
        if (extended) break;
        key = 0x64;
        goto store;
    case 0x27:
        if (extended) break;
        key = 0x66;
        goto store;
    case 0x26:
        if (extended) break;
        key = 0x68;
        goto store;
    case 0x28:
        if (extended) break;
        key = 0x62;
        goto store;
    case 0x0c:
        if (extended) break;
        key = 0x65;
        goto store;
    default:
        break;
    }

    if (key >= 0x100)
        goto done;
store:
    keyboard->keys[key] = static_cast<uint8_t>(~flags & 1);
done:
    ;
}
}   // namespace f4m_141b2f180

// @f4 0x141b2f350
// BSPCKeyboardDevice::ProcessWinPCCharInput   bspckeyboarddevice.cpp:163
namespace f4m_141b2f360 {
extern void* DAT_145a5fa60;
void BSInputEventQueue_AddCharEvent(void*);

void BSPCKeyboardDevice_ProcessWinPCCharInput()
{
    BSInputEventQueue_AddCharEvent(DAT_145a5fa60);
}
}   // namespace f4m_141b2f360
