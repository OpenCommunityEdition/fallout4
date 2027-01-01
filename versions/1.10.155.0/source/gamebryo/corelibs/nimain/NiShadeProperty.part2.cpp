#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x141bcf460
// NiShadeProperty::CreateObject   nishadeproperty.cpp:39
namespace f4m_141bcf470 {

struct ShadeProperty
{
    const void* dispatch;
    uint32_t refCount;
    const void* name;
    void* controllers;
    void* extraData;
};

extern const char DAT_142e19308;
extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void NiObjectNET_ctor(ShadeProperty* property);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

ShadeProperty* NiShadeProperty_CreateObject()
{
    AllocationContext context;
    context.Enter(0x3b);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ShadeProperty* property = static_cast<ShadeProperty*>(
        MemoryManager_Allocate(&DAT_1438cc980, sizeof(ShadeProperty), 0, false));
    if (property)
    {
        NiObjectNET_ctor(property);
        property->dispatch = &DAT_142e19308;
        context.Leave();
        return property;
    }
    context.Leave();
    return property;
}
}   // namespace f4m_141bcf470

// @f4 0x142aefd10
// `dynamic initializer for 'NiShadeProperty::ms_RTTI''   nishadeproperty.cpp:20
namespace f4m_142aefd20 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiShadeProperty_ms_RTTI;
extern TypeInfo NiProperty_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiShadeProperty type by name.  src: STRING "NiShadeProperty"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiShadeProperty_ms_RTTI, "NiShadeProperty", &NiProperty_ms_RTTI);
}
}   // namespace f4m_142aefd20

// @f4 0x142aefd30
// `dynamic initializer for 'NiShadeProperty::ms_spDefault''   nishadeproperty.cpp:22
namespace f4m_142aefd40 {
void destroy_ms_spDefault();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_ms_spDefault()
{
    atexit_f(destroy_ms_spDefault);
}
}   // namespace f4m_142aefd40

// @f4 0x142bfe0d0
// `dynamic atexit destructor for 'NiShadeProperty::ms_spDefault''
namespace f4m_142bfe0e0 {
struct RefObject_142bfe0e0
{
    virtual ~RefObject_142bfe0e0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bfe0e0* NiShadeProperty_ms_spDefault;

void destroy_ms_spDefault()
{
    RefObject_142bfe0e0* object = NiShadeProperty_ms_spDefault;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bfe0e0
