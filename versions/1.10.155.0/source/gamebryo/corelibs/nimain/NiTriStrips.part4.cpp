#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <intrin.h>

// @f4 0x141bd7540
// NiTriStrips::CreateObject   nitristrips.cpp:129
namespace f4m_141bd7550 {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The object's base part; its constructor is the shared one.  src: reasoned name
struct ObjectBase141bc9be0 {
    void** vtable;
    char unknown008[0x148];
};

void NiTriBasedGeom_ctor(ObjectBase141bc9be0* base) throw();

// src: RTTI NiTriStrips
extern void* DAT_142e1b088[];

// src: RTTI NiTriStrips
struct NiTriStrips : ObjectBase141bc9be0 {
    NiTriStrips()
    {
        NiTriBasedGeom_ctor(this);
        vtable = DAT_142e1b088;
    }
};

// Sets the thread's allocation context for a scope.  src: reasoned name
struct ContextScope {
    uint32_t saved;
    explicit ContextScope(uint32_t id) : saved(etMemContextS) { etMemContextS = id; }
    ~ContextScope() { etMemContextS = saved; }
};

// Creates a NiTriStrips (16-byte aligned) with the thread context set to 0x3b.
NiTriStrips* NiTriStrips_CreateObject()
{
    ContextScope scope(0x3b);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiTriStrips), 0x10, true);
    if (memory)
        return new (memory) NiTriStrips();
    return nullptr;
}
}   // namespace f4m_141bd7550

// @f4 0x142af01a0
// `dynamic initializer for 'NiTriStrips::ms_RTTI''   nitristrips.cpp:22
namespace f4m_142af01b0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiTriStrips_ms_RTTI;
extern TypeInfo NiTriBasedGeom_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTriStrips type by name.  src: STRING "NiTriStrips"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiTriStrips_ms_RTTI, "NiTriStrips", &NiTriBasedGeom_ms_RTTI);
}
}   // namespace f4m_142af01b0
