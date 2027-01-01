#include "f4_common.h"
#include <new>
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141bc9c90
// NiTriShape::CreateClone   nitrishape.cpp:116
namespace f4m_141bc9ca0 {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// The engine's heap.  src: reasoned name
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The base part of the object; its constructor is the shared one.  src: reasoned name
struct ObjectBase141bc9be0 {
    void** vtable;
    char unknown008[0x148];
};

void NiTriBasedGeom_ctor(ObjectBase141bc9be0* base) throw();

// src: RTTI NiTriShape
extern void* DAT_142e18c08[];

// src: RTTI NiTriShape
struct NiTriShape : ObjectBase141bc9be0 {
    NiTriShape()
    {
        NiTriBasedGeom_ctor(this);
        vtable = DAT_142e18c08;
    }
};

// Sets the thread's allocation context for a scope.  src: reasoned name
struct ContextScope {
    uint32_t saved;
    explicit ContextScope(uint32_t id) : saved(etMemContextS) { etMemContextS = id; }
    ~ContextScope() { etMemContextS = saved; }
};

// src: reasoned name
struct ObjectStream;
void NiTriBasedGeom_CopyMembers(ObjectStream* stream, NiTriShape* object, void* arg) throw();

// Creates a NiTriShape with the thread context set to 0x3b and loads it from the stream.
NiTriShape* NiTriShape_CreateClone(ObjectStream* stream, void* arg)
{
    ContextScope scope(0x3b);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiTriShape), 0x10, true);
    NiTriShape* object = memory ? new (memory) NiTriShape() : nullptr;
    NiTriBasedGeom_CopyMembers(stream, object, arg);
    return object;
}
}   // namespace f4m_141bc9ca0

// @f4 0x141bc9dc0
// NiTriShape::CreateObject   nitrishape.cpp:138
namespace f4m_141bc9dd0 {
struct NiTriShape {
    void* vtable;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern char DAT_142e18c08[];
extern __declspec(thread) int etMemContextS;
void NiTriBasedGeom_ctor(void*) throw();
void MemoryManager_UpdateInitState(void*, void*) throw();
void* MemoryManager_Allocate(void*, size_t, uint32_t, bool) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

void* NiTriShape_CreateObject()
{
    ContextGuard guard(0x3b);
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    NiTriShape* obj = (NiTriShape*)MemoryManager_Allocate(DAT_1438cc980, 0x150, 0x10, true);
    if (obj)
    {
        NiTriBasedGeom_ctor(obj);
        ((void**)obj)[0] = (void*)DAT_142e18c08;
        return obj;
    }
    return obj;
}
}   // namespace f4m_141bc9dd0

// @f4 0x142aefb50
// `dynamic initializer for 'NiTriShape::ms_RTTI''   nitrishape.cpp:22
namespace f4m_142aefb60 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiTriShape_ms_RTTI;
extern TypeInfo NiTriBasedGeom_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTriShape type by name.  src: STRING "NiTriShape"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiTriShape_ms_RTTI, "NiTriShape", &NiTriBasedGeom_ms_RTTI);
}
}   // namespace f4m_142aefb60
