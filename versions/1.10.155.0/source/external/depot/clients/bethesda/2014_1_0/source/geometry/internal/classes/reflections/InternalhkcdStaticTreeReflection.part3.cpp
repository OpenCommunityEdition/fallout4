#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae7a20
// `dynamic initializer for 'hkcdStaticTreeDefaultTreeStorage32Class''   internalhkcdstatictreereflection.cpp:67
namespace f4m_142ae7a30 {
// Class-descriptor constructor: (this, name, parent, objectSize, interfaces, numInterfaces,
// enums, numEnums, members, numMembers, defaults, attributes, flags, version).
void hkClass_ctor(void* self, const char* name, void* parent, int objectSize,
                   const void* interfaces, int numInterfaces,
                   const void* enums, int numEnums,
                   const void* members, int numMembers,
                   const void* defaults, const void* attributes,
                   uint32_t flags, uint32_t version);

extern uint8_t hkcdStaticTreeDefaultTreeStorage32Class_f[];
extern uint8_t hkcdStaticTreeTreehkcdStaticTreeDynamicStorage32Class_f[];

// src: reasoned name unknown; kept as the placeholder.
// Static initializer for the hkcdStaticTreeDefaultTreeStorage32 class descriptor.
void init_hkcdStaticTreeDefaultTreeStorage32Class()
{
    hkClass_ctor(hkcdStaticTreeDefaultTreeStorage32Class_f, "hkcdStaticTreeDefaultTreeStorage32", hkcdStaticTreeTreehkcdStaticTreeDynamicStorage32Class_f, 0x30,
                  0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae7a30

// @f4 0x142ae7ae0
// `dynamic initializer for 'hkcdStaticTreeDefaultTreeStorage5Class''   internalhkcdstatictreereflection.cpp:167
namespace f4m_142ae7af0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdStaticTreeDefaultTreeStorage5Class_f;
extern const hkClass hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5Class_f;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeDefaultTreeStorage5"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdStaticTreeDefaultTreeStorage5()
{
    hkClass_ctor(&hkcdStaticTreeDefaultTreeStorage5Class_f, "hkcdStaticTreeDefaultTreeStorage5", &hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5Class_f, 0x30, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae7af0

// @f4 0x142ae7b40
// `dynamic initializer for 'hkcdStaticTreeDefaultTreeStorage6Class''   internalhkcdstatictreereflection.cpp:217
namespace f4m_142ae7b50 {
extern "C" char hkcdStaticTreeDefaultTreeStorage6Class_f[];
extern "C" char hkcdStaticTreeTreehkcdStaticTreeDynamicStorage6Class_f[];

void hkClass_ctor(void* object, const char* name, const void* parent, int objectSize,
                   const void* p5, int p6, const void* p7, int p8, const void* p9, int p10,
                   const void* p11, const void* p12, int p13, int p14);

// src: reasoned name — the class registration string "hkcdStaticTreeDefaultTreeStorage6"
// and the name/parent/object-size fields hkClass_ctor stores.
void hkClassInit_hkcdStaticTreeDefaultTreeStorage6()
{
    hkClass_ctor(hkcdStaticTreeDefaultTreeStorage6Class_f, "hkcdStaticTreeDefaultTreeStorage6", hkcdStaticTreeTreehkcdStaticTreeDynamicStorage6Class_f, 0x30,
                  0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae7b50
