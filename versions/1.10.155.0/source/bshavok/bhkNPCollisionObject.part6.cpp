#include "f4_common.h"
#include "Setting.h"
#include <stdlib.h>
#include <windows.h>
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142af7900
// `dynamic initializer for 'bhkNPCollisionObject::ms_RTTI''   bhknpcollisionobject.cpp:20
namespace f4m_142af7910 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration bhkNPCollisionObject_ms_RTTI;
extern TypeInfo bhkNPCollisionObjectBase_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the bhkNPCollisionObject type by name.  src: STRING "bhkNPCollisionObject"
void init_ms_RTTI()
{
    NiRTTI_ctor(&bhkNPCollisionObject_ms_RTTI, "bhkNPCollisionObject", &bhkNPCollisionObjectBase_ms_RTTI);
}
}   // namespace f4m_142af7910

// @f4 0x142af7920
// `dynamic initializer for 'bhkNPCollisionObjectBase::ms_RTTI''   bhknpcollisionobject.cpp:18
namespace f4m_142af7930 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration bhkNPCollisionObjectBase_ms_RTTI;
extern TypeInfo NiCollisionObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the bhkNPCollisionObjectBase type by name.  src: STRING "bhkNPCollisionObjectBase"
void init_ms_RTTI_2()
{
    NiRTTI_ctor(&bhkNPCollisionObjectBase_ms_RTTI, "bhkNPCollisionObjectBase", &NiCollisionObject_ms_RTTI);
}
}   // namespace f4m_142af7930

// @f4 0x142af7940
// `dynamic initializer for 'bhkNPCollisionObjectUnlinked::ms_RTTI''   bhknpcollisionobject.cpp:21
namespace f4m_142af7950 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration bhkNPCollisionObjectUnlinked_ms_RTTI;
extern TypeInfo bhkNPCollisionObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the bhkNPCollisionObjectUnlinked type by name.  src: STRING "bhkNPCollisionObjectUnlinked"
void init_ms_RTTI_3()
{
    NiRTTI_ctor(&bhkNPCollisionObjectUnlinked_ms_RTTI, "bhkNPCollisionObjectUnlinked", &bhkNPCollisionObject_ms_RTTI);
}
}   // namespace f4m_142af7950

// @f4 0x142af7960
// `dynamic initializer for 'bhkNPCollisionProxyObject::ms_RTTI''   bhknpcollisionobject.cpp:19
namespace f4m_142af7970 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration bhkNPCollisionProxyObject_ms_RTTI;
extern TypeInfo bhkNPCollisionObjectBase_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the bhkNPCollisionProxyObject type by name.  src: STRING "bhkNPCollisionProxyObject"
void init_ms_RTTI_4()
{
    NiRTTI_ctor(&bhkNPCollisionProxyObject_ms_RTTI, "bhkNPCollisionProxyObject", &bhkNPCollisionObjectBase_ms_RTTI);
}
}   // namespace f4m_142af7970
