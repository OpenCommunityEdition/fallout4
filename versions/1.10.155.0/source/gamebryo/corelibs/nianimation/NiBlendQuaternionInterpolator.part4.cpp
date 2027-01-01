#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141c32b50
// NiBlendQuaternionInterpolator::CreateClone   niblendquaternioninterpolator.cpp:170
namespace f4m_141c32b60 {
struct ColorA_141c32b60 {
    float r, g, b, a;
};

extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_142e1ffb8[];
extern ColorA_141c32b60 NiInterpolator_INVALID_QUATERNION;
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void NiBlendInterpolator_ctor(void* mem);
void NiBlendInterpolator_CopyMembers(void* self, void* dst, void* arg);
}

struct TlsGuard_141c32b60 {
    uint32_t prev;
    TlsGuard_141c32b60(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~TlsGuard_141c32b60() { etMemContextS = prev; }
};

struct Obj_141c32b60 {
    void* vtbl;
    uint8_t pad08[0x40];
    ColorA_141c32b60 color;
    Obj_141c32b60() {
        NiBlendInterpolator_ctor(this);
        vtbl = DAT_142e1ffb8;
        color = NiInterpolator_INVALID_QUATERNION;
    }
};

// Clones the NiObject instance under TLS category 0x74 and copies its color field.
// src: PC_PDB_2019 0x141c32b60
Obj_141c32b60* CreateClone_141c32b60(Obj_141c32b60* self, void* arg) {
    TlsGuard_141c32b60 guard(0x74);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(DAT_1438cc980, 0x58, 0, false);
    Obj_141c32b60* obj = mem ? new (mem) Obj_141c32b60() : 0;
    NiBlendInterpolator_CopyMembers(self, obj, arg);
    obj->color = self->color;
    return obj;
}
}   // namespace f4m_141c32b60

// @f4 0x142af14f0
// `dynamic initializer for 'NiBlendQuaternionInterpolator::ms_RTTI''   niblendquaternioninterpolator.cpp:20
namespace f4m_142af1500 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBlendQuaternionInterpolator_ms_RTTI;
extern TypeInfo NiBlendInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBlendQuaternionInterpolator type by name.  src: STRING "NiBlendQuaternionInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBlendQuaternionInterpolator_ms_RTTI, "NiBlendQuaternionInterpolator", &NiBlendInterpolator_ms_RTTI);
}
}   // namespace f4m_142af1500
