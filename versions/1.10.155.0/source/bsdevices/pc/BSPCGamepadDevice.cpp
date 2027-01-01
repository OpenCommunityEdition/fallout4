#include "f4_common.h"
#include <stdint.h>

// @f4 0x141b32500
// BSPCGamepadDevice::Initialize   bspcgamepaddevice.cpp:24
namespace f4m_141b32510 {
struct Object;

struct Object
{
	char pad00[0xb8];
	unsigned __int64 ub8;
	unsigned __int64 uc0;
	unsigned __int64 uc8;
	unsigned __int64 ud0;
	unsigned __int64 ud8;
	unsigned __int64 ue0;
	unsigned __int64 ue8;
	unsigned __int64 uf0;
	unsigned __int64 uf8;
	unsigned __int64 u100;
};

extern unsigned __int64 DAT_1459da210;
void ControlMap_SwitchGamepadBindings(unsigned __int64, unsigned int);

void BSPCGamepadDevice_Initialize(Object* apThis)
{
	ControlMap_SwitchGamepadBindings(DAT_1459da210, 0);
	apThis->ub8 = 0;
	apThis->uc0 = 0;
	apThis->uc8 = 0;
	apThis->ud0 = 0;
	apThis->ud8 = 0;
	apThis->ue0 = 0;
	apThis->ue8 = 0;
	apThis->uf0 = 0;
	apThis->uf8 = 0;
	apThis->u100 = 0;
}
}   // namespace f4m_141b32510

// @f4 0x141b328f0
// BSPCGamepadDevice::Shutdown   bspcgamepaddevice.cpp:108
namespace f4m_141b32900 {
class BSPCGamepadDevice;

void BSPCGamepadDevice_Shutdown(BSPCGamepadDevice*)
{
}
}   // namespace f4m_141b32900

// @f4 0x141b32900
// BSPCGamepadDevice::ClearInputState   bspcgamepaddevice.cpp:112
namespace f4m_141b32910 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFieldsB8AndC0AndC8AndD0AndD8AndE0AndE8AndF0AndF8And100(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 184) = 0;
    *reinterpret_cast<uint64_t*>(fields + 192) = 0;
    *reinterpret_cast<uint64_t*>(fields + 200) = 0;
    *reinterpret_cast<uint64_t*>(fields + 208) = 0;
    *reinterpret_cast<uint64_t*>(fields + 216) = 0;
    *reinterpret_cast<uint64_t*>(fields + 224) = 0;
    *reinterpret_cast<uint64_t*>(fields + 232) = 0;
    *reinterpret_cast<uint64_t*>(fields + 240) = 0;
    *reinterpret_cast<uint64_t*>(fields + 248) = 0;
    *reinterpret_cast<uint64_t*>(fields + 256) = 0;
}
}   // namespace f4m_141b32910

// @f4 0x141b32950
// BSPCGamepadDevice::SetVibration   bspcgamepaddevice.cpp:123
namespace f4m_141b32960 {
uint64_t XInputSetState(uint32_t, uint64_t);

uint64_t BSPCGamepadDevice_SetVibration(uint64_t arg1, float arg2, float arg3)
{
    struct LocalHelperState1 {
        uint16_t value1;
        uint16_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value1 = static_cast<uint16_t>(static_cast<int64_t>(arg2));
    localState1.value2 = static_cast<uint16_t>(static_cast<int64_t>(arg3));
    const uint64_t callResult1 = XInputSetState(0, reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}
}   // namespace f4m_141b32960
