#include "f4_common.h"
#include "NiRefObject.h"
#include <stdint.h>
#include <intrin.h>
#include <atomic>
#include <stddef.h>
#include <new>

// @f4 0x141c34910
// NiBoolTimelineInterpolator::CreateObject   nibooltimelineinterpolator.cpp:148
namespace f4m_141c34920 {
struct MemoryManager {
    void* Allocate(size_t size, uint32_t align, bool aligned) throw();
};

struct NiBoolTimelineInterpolator {
    void* vtable;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t m30;
    uint8_t m34;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_142e20548[];
extern __declspec(thread) int etMemContextS;
void NiBoolInterpolator_ctor(void*, void*) throw();
void MemoryManager_UpdateInitState(void*, void*) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

NiBoolTimelineInterpolator* NiBoolTimelineInterpolator_CreateObject()
{
    ContextGuard guard(0x74);
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    NiBoolTimelineInterpolator* obj = (NiBoolTimelineInterpolator*)DAT_1438cc980.Allocate(0x38, 0, false);
    if (obj)
    {
        NiBoolInterpolator_ctor(obj, 0);
        ((void**)obj)[0] = (void*)DAT_142e20548;
        obj->m30 = 0;
        obj->m34 = 0;
        return obj;
    }
    return obj;
}
}   // namespace f4m_141c34920

// @f4 0x142af15a0
// `dynamic initializer for 'NiBoolTimelineInterpolator::ms_RTTI''   nibooltimelineinterpolator.cpp:20
namespace f4m_142af15b0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBoolTimelineInterpolator_ms_RTTI;
extern TypeInfo NiBoolInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBoolTimelineInterpolator type by name.  src: STRING "NiBoolTimelineInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBoolTimelineInterpolator_ms_RTTI, "NiBoolTimelineInterpolator", &NiBoolInterpolator_ms_RTTI);
}
}   // namespace f4m_142af15b0
