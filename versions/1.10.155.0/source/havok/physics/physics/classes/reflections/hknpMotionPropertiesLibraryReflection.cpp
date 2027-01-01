#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x141e06d40
// finishLoadedObjecthknpMotionPropertiesLibrary   hknpmotionpropertieslibraryreflection.cpp:77
namespace f4m_141e06d50 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpMotionPropertiesLibrary_ctor(void* apThis);

void finishLoadedObjecthknpMotionPropertiesLibrary_f(void* apThis)
{
	if (apThis)
		hknpMotionPropertiesLibrary_ctor(apThis);
}
}   // namespace f4m_141e06d50

// @f4 0x141e06d60
// cleanupLoadedObjecthknpMotionPropertiesLibrary   hknpmotionpropertieslibraryreflection.cpp:83
namespace f4m_141e06d70 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpMotionPropertiesLibrary_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e06d70

// @f4 0x141e06d70
// getVtablehknpMotionPropertiesLibrary   hknpmotionpropertieslibraryreflection.cpp:87
namespace f4m_141e06d80 {
// addr: 0x141de9030
// src: reasoned from disassembly of hkMemoryResourceContainer construction

struct hkFinishLoadedObjectFlag_141de9030
{
    int m_finishing;
};

struct hkMemoryResourceContainer_141de9030
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
    long long m_field4;
    long long m_field5;
};

extern "C" {
void hknpMotionPropertiesLibrary_ctor(hkMemoryResourceContainer_141de9030* self, hkFinishLoadedObjectFlag_141de9030 flag);
}

void* getVtablehknpMotionPropertiesLibrary_f()
{
    hkFinishLoadedObjectFlag_141de9030 flag = {0};
    hkMemoryResourceContainer_141de9030 obj;
    hknpMotionPropertiesLibrary_ctor(&obj, flag);
    return obj.vtable;
}
}   // namespace f4m_141e06d80

// @f4 0x142b11560
// `dynamic initializer for 'hknpMotionPropertiesLibraryClass''   hknpmotionpropertieslibraryreflection.cpp:67
namespace f4m_142b11570 {
extern unsigned char hknpMotionPropertiesLibrary_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hknpMotionPropertiesLibraryClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpMotionPropertiesLibraryClass()
{
    hkClass_ctor(hknpMotionPropertiesLibraryClass_f, "hknpMotionPropertiesLibrary", hkReferencedObjectClass_f, 64, 0, 0, 0, 0, hknpMotionPropertiesLibrary_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b11570

// @f4 0x142b115d0
// `dynamic initializer for 'hknpMotionPropertiesLibraryTypeInfo''   hknpmotionpropertieslibraryreflection.cpp:109
namespace f4m_142b115e0 {
extern const char* hknpMotionPropertiesLibraryTypeInfo_f;
extern const char* DAT_146575138;
extern void* DAT_146575140;
extern void* DAT_146575148;
extern void* DAT_146575150;
extern unsigned __int64 DAT_146575158;
void* getVtablehknpMotionPropertiesLibrary_f();
void finishLoadedObjecthknpMotionPropertiesLibrary_f(void* apObject);
void cleanupLoadedObjecthknpMotionPropertiesLibrary_f(void* apObject);

void init_hknpMotionPropertiesLibraryTypeInfo()
{
	void* pType = getVtablehknpMotionPropertiesLibrary_f();
	hknpMotionPropertiesLibraryTypeInfo_f = "hknpMotionPropertiesLibrary";
	DAT_146575138 = "!hknpMotionPropertiesLibrary";
	DAT_146575140 = finishLoadedObjecthknpMotionPropertiesLibrary_f;
	DAT_146575148 = cleanupLoadedObjecthknpMotionPropertiesLibrary_f;
	DAT_146575150 = pType;
	DAT_146575158 = 0x40;
}
}   // namespace f4m_142b115e0
