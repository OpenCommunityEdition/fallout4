#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de1bf0
// finishLoadedObjecthkbDockingGeneratorInternalState   hkbdockinggeneratorinternalstatereflection.cpp:69
namespace f4m_141de1c00 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e4f518;

void finishLoadedObjecthkbDockingGeneratorInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e4f518;
    }
}
}   // namespace f4m_141de1c00

// @f4 0x141de1c10
// cleanupLoadedObjecthkbDockingGeneratorInternalState   hkbdockinggeneratorinternalstatereflection.cpp:75
namespace f4m_141de1c20 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbDockingGeneratorInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de1c20

// @f4 0x141de1c20
// getVtablehkbDockingGeneratorInternalState   hkbdockinggeneratorinternalstatereflection.cpp:79
namespace f4m_141de1c30 {
extern unsigned char DAT_142e4f518[];

void* getVtablehkbDockingGeneratorInternalState_f()
{
    return DAT_142e4f518;
}
}   // namespace f4m_141de1c30

// @f4 0x142afb5b0
// `dynamic initializer for 'hkbDockingGeneratorInternalStateClass''   hkbdockinggeneratorinternalstatereflection.cpp:59
namespace f4m_142afb5c0 {
extern "C" {
extern char hkbDockingGeneratorInternalStateClass_Members;
extern char hkReferencedObjectClass_f;
extern char hkbDockingGeneratorInternalStateClass_f;

// Registers a Havok behavior type descriptor in the behavior type table.
void* hkClass_ctor(void* table, const char* name, const void* typeInfo, int size,
                    const void* reserved, int flags, const void* unused1, int unused2,
                    const void* extra, int category, const void* unused3, const void* unused4,
                    int unused5, int unused6);
}

// Registers the hkbDockingGeneratorInternalState type descriptor.
// src: STRING "hkbDockingGeneratorInternalState"
void registerHkbDockingGeneratorInternalState()
{
    hkClass_ctor(&hkbDockingGeneratorInternalStateClass_f, "hkbDockingGeneratorInternalState", &hkReferencedObjectClass_f, 0x20,
                  nullptr, 0, nullptr, 0, &hkbDockingGeneratorInternalStateClass_Members, 4, nullptr, nullptr, 0, 0);
}
}   // namespace f4m_142afb5c0

// @f4 0x142afb620
// `dynamic initializer for 'hkbDockingGeneratorInternalStateTypeInfo''   hkbdockinggeneratorinternalstatereflection.cpp:101
namespace f4m_142afb630 {
extern const char* hkbDockingGeneratorInternalStateTypeInfo_f;
extern const char* DAT_146566b28;
extern void* DAT_146566b30;
extern void* DAT_146566b38;
extern void* DAT_146566b40;
extern unsigned __int64 DAT_146566b48;
void* getVtablehkbDockingGeneratorInternalState_f();
void finishLoadedObjecthkbDockingGeneratorInternalState_f(void* apObject);
void cleanupLoadedObjecthkbDockingGeneratorInternalState_f(void* apObject);

void init_hkbDockingGeneratorInternalStateTypeInfo()
{
	void* pType = getVtablehkbDockingGeneratorInternalState_f();
	hkbDockingGeneratorInternalStateTypeInfo_f = "hkbDockingGeneratorInternalState";
	DAT_146566b28 = "!hkbDockingGeneratorInternalState";
	DAT_146566b30 = finishLoadedObjecthkbDockingGeneratorInternalState_f;
	DAT_146566b38 = cleanupLoadedObjecthkbDockingGeneratorInternalState_f;
	DAT_146566b40 = pType;
	DAT_146566b48 = 0x20;
}
}   // namespace f4m_142afb630
