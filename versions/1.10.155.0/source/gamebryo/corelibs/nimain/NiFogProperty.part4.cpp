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
