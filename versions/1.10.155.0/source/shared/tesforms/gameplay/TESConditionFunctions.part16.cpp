#include "f4_common.h"
#include <intrin.h>
#include <cstring>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "TESObjectREFR.h"
#include <stdint.h>
#include "Actor.h"
#include "BSTArray.h"
#include <type_traits>
#include <string.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include <math.h>
#include <emmintrin.h>
#include <stdlib.h>
#include "BSHandleRefObject.h"
#include <new>
#include <cstdint>
#include <windows.h>

// @f4 0x1404de870
// HitData::QDamageLimb   hitdata.h:111
namespace f4m_1404de880 {
struct Obj {
    char m_pad[0xd0];
    int m_value;
};

int HitData_QDamageLimb(Obj* self) { return self->m_value; }
}   // namespace f4m_1404de880

// @f4 0x1404de9e0
// bhkCharacterController::QOutVelocity   bhkcharactercontroller.h:592
namespace f4m_1404de9f0 {
void* bhkCharacterController_QOutVelocity(void* a)
{
    return (uint8_t*)a + 0x160;
}
}   // namespace f4m_1404de9f0

// @f4 0x1404dea20
// VATS::QPlaybackTimer   vats.h:137
namespace f4m_1404dea30 {
struct Obj {
    char m_pad_0x0[0xc0];
    float m_value;
};

float VATS_QPlaybackTimer(Obj* self) { return self->m_value; }
}   // namespace f4m_1404dea30
