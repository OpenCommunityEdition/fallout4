#include "f4_common.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x141c24610
// NiBlendTransformInterpolator::CreateClone   niblendtransforminterpolator.cpp:287
namespace f4m_141c24620 {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_142e1e178[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void NiBlendInterpolator_ctor(void* mem);
void NiBlendInterpolator_CopyMembers(void* self, void* prop, void* arg);
}

struct _141c24620_Tls {
    uint32_t prev;
    _141c24620_Tls(uint32_t v) : prev(etMemContextS) {
        etMemContextS = v;
    }
    ~_141c24620_Tls() {
        etMemContextS = prev;
    }
};

struct _141c24620_Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty_141c24620(void* self, void* arg) {
    _141c24620_Tls guard(0x74);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    _141c24620_Obj* obj = (_141c24620_Obj*)MemoryManager_Allocate(DAT_1438cc980, 0x48, 0, false);
    if (obj) {
        NiBlendInterpolator_ctor(obj);
        obj->vtbl = DAT_142e1e178;
    } else {
        obj = 0;
    }
    NiBlendInterpolator_CopyMembers(self, obj, arg);
    return obj;
}
}   // namespace f4m_141c24620

// @f4 0x141c24750
// NiBlendTransformInterpolator::CreateObject   niblendtransforminterpolator.cpp:307
namespace f4m_141c24760 {
class NiBlendInterpolator
{
public:
    virtual void vm00();
};

class NiBlendTransformInterpolator
{
public:
    virtual void vm00();
};

// Per-thread heap guard: .tls + 0x9c0 (template VA 0x146a8c9c0).
extern __declspec(thread) int etMemContextS[1];

extern unsigned char DAT_1438cc980;
extern unsigned int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, unsigned int* state);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int align, unsigned int flags);
void NiBlendInterpolator_ctor(void* self);

// The saved guard value kept in a holder object.
struct Holder
{
    int saved;
};

NiBlendTransformInterpolator* NiBlendTransformInterpolator_CreateObject()
{
    Holder holder;
    holder.saved = etMemContextS[0];
    etMemContextS[0] = 0x74;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x48, 0, 0);
    if (mem != 0)
    {
        NiBlendInterpolator_ctor(mem);
        ((NiBlendTransformInterpolator*)mem)
            ->NiBlendTransformInterpolator::NiBlendTransformInterpolator();
        etMemContextS[0] = holder.saved;
        return (NiBlendTransformInterpolator*)mem;
    }
    etMemContextS[0] = holder.saved;
    return 0;
}
}   // namespace f4m_141c24760

// @f4 0x142af0b90
// `dynamic initializer for 'NiBlendTransformInterpolator::ms_RTTI''   niblendtransforminterpolator.cpp:20
namespace f4m_142af0ba0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBlendTransformInterpolator_ms_RTTI;
extern TypeInfo NiBlendInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBlendTransformInterpolator type by name.  src: STRING "NiBlendTransformInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBlendTransformInterpolator_ms_RTTI, "NiBlendTransformInterpolator", &NiBlendInterpolator_ms_RTTI);
}
}   // namespace f4m_142af0ba0
