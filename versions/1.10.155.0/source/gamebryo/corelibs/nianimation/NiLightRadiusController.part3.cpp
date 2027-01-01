#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <stddef.h>
#include "MemoryManager.h"
#include "BSFixedString.h"

// @f4 0x141c3ce90
// NiLightRadiusController::CreateObject   nilightradiuscontroller.cpp:15
namespace f4m_141c3cea0 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_142e229b8[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void NiFloatInterpController_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS;

struct AutoTag_141c3cea0 {
    uint32_t prev;
    AutoTag_141c3cea0(uint32_t v) {
        prev = etMemContextS;
        etMemContextS = v;
    }
    ~AutoTag_141c3cea0() {
        etMemContextS = prev;
    }
};

struct CreatedObj_141c3cea0 {
    void* vtbl;
};

static inline void* GetMemMgr_141c3cea0() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and initializes a NiLightRadiusController instance under TLS tag 0x74.
// src: reasoned name
void* Create_NiLightRadiusController_141c3cea0()
{
    AutoTag_141c3cea0 guard(0x74);
    CreatedObj_141c3cea0* obj = (CreatedObj_141c3cea0*)MemoryManager_Allocate(GetMemMgr_141c3cea0(), 0x50, 0, false);
    if (obj) {
        NiFloatInterpController_ctor(obj);
        obj->vtbl = DAT_142e229b8;
        return obj;
    }
    return 0;
}
}   // namespace f4m_141c3cea0

// @f4 0x142af1950
// `dynamic initializer for 'NiLightRadiusController::ms_RTTI''   nilightradiuscontroller.cpp:13
namespace f4m_142af1960 {
// The engine's type description; only its address is used here.
struct NiRTTI;

// Description of a light-radius controller type.
extern NiRTTI NiLightRadiusController_ms_RTTI;
// Description of the float-controller base type.
extern NiRTTI NiFloatInterpController_ms_RTTI;

NiRTTI* NiRTTI_ctor(NiRTTI* typeInfo, const char* name, const NiRTTI* baseTypeInfo);

// Initialise the type description of the light-radius controller.
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiLightRadiusController_ms_RTTI, "NiLightRadiusController", &NiFloatInterpController_ms_RTTI);
}
}   // namespace f4m_142af1960
