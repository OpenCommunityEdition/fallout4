#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <new>
#include <cstddef>
#include <cstdint>
#include "MemoryManager.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x141bd1c90
// NiFogProperty::CreateClone   nifogproperty.cpp:29
namespace f4m_141bd1ca0 {
struct MemoryManager;
struct CloningProcess;
struct FogProperty;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
FogProperty* NiFogProperty_ctor(void* storage);
void NiProperty_CopyMembers(FogProperty* source, FogProperty* copy, CloningProcess* process);
void NiObject_CopyMembers(FogProperty* source, FogProperty* copy, CloningProcess* process);

struct FogProperty
{
    void* dispatch;
    uint64_t referenceState;
    const char* name;
    void* controller;
    void* extraData;
    uint16_t flags;
    float depth;
    float nearRed;
    float nearGreen;
    float nearBlue;
    float farRed;
    float farGreen;
    float farBlue;

    FogProperty* NiFogProperty_CreateClone(CloningProcess* process);
};

inline void* AllocateFogProperty()
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(&DAT_1438cc980, sizeof(FogProperty), 0, false);
}

FogProperty* FogProperty::NiFogProperty_CreateClone(CloningProcess* process)
{
    if (controller)
    {
        void* storage = AllocateFogProperty();
        FogProperty* copy = storage ? NiFogProperty_ctor(storage) : 0;
        NiProperty_CopyMembers(this, copy, process);
        copy->flags = flags;
        copy->depth = depth;
        copy->nearRed = nearRed;
        copy->nearGreen = nearGreen;
        copy->nearBlue = nearBlue;
        copy->farRed = farRed;
        copy->farGreen = farGreen;
        copy->farBlue = farBlue;
        return copy;
    }
    NiObject_CopyMembers(this, this, process);
    return this;
}
}   // namespace f4m_141bd1ca0

// @f4 0x142aeff30
// `dynamic initializer for 'NiFogProperty::ms_RTTI''   nifogproperty.cpp:20
namespace f4m_142aeff40 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiFogProperty_ms_RTTI;
extern TypeInfo NiProperty_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFogProperty type by name.  src: STRING "NiFogProperty"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiFogProperty_ms_RTTI, "NiFogProperty", &NiProperty_ms_RTTI);
}
}   // namespace f4m_142aeff40

// @f4 0x142aeff50
// `dynamic initializer for 'NiFogProperty::ms_spDefault''   nifogproperty.cpp:22
namespace f4m_142aeff60 {
void destroy_ms_spDefault();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_ms_spDefault()
{
    atexit_f(destroy_ms_spDefault);
}
}   // namespace f4m_142aeff60

// @f4 0x142bfe0f0
// `dynamic atexit destructor for 'NiFogProperty::ms_spDefault''
namespace f4m_142bfe100 {
struct RefObject_142bfe100
{
    virtual ~RefObject_142bfe100();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bfe100* NiFogProperty_ms_spDefault;

void destroy_ms_spDefault()
{
    RefObject_142bfe100* object = NiFogProperty_ms_spDefault;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bfe100
