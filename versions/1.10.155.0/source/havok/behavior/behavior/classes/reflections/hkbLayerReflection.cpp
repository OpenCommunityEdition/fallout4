#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de4cc0
// finishLoadedObjecthkbLayer   hkblayerreflection.cpp:214
namespace f4m_141de4cd0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbLayer_ctor(void* apThis);

void finishLoadedObjecthkbLayer_f(void* apThis)
{
	if (apThis)
		hkbLayer_ctor(apThis);
}
}   // namespace f4m_141de4cd0

// @f4 0x141de4ce0
// cleanupLoadedObjecthkbLayer   hkblayerreflection.cpp:220
namespace f4m_141de4cf0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbLayer_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de4cf0

// @f4 0x141de4cf0
// getVtablehkbLayer   hkblayerreflection.cpp:224
namespace f4m_141de4d00 {
// src: REASONED - constructs an hkbLayer on the stack (zeroed finish flag) and returns the
// pointer-sized field at its start.

class hkFinishLoadedObjectFlag
{
public:
    unsigned char m_flag;   // 0x00
};

class hkbLayer
{
public:
    hkbLayer(hkFinishLoadedObjectFlag flag);

    void *m_first;          // 0x00
    __int64 m_rest[0xa];    // 0x08
};

void *getVtablehkbLayer_f()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbLayer tmp(flag);
    return tmp.m_first;
}
}   // namespace f4m_141de4d00

// @f4 0x142afd530
// `dynamic initializer for 'hkbLayerClass''   hkblayerreflection.cpp:204
namespace f4m_142afd540 {
extern unsigned char hkbLayer_Default[];
extern unsigned char hkbLayerClass_Members[];
extern unsigned char hkbBindableClass[];
extern unsigned char hkbLayerClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbLayerClass()
{
    hkClass_ctor(hkbLayerClass_f, "hkbLayer", hkbBindableClass, 96, 0, 0, 0, 0, hkbLayerClass_Members, 10, hkbLayer_Default, 0, 0, 1);
}
}   // namespace f4m_142afd540

// @f4 0x142afd5a0
// `dynamic initializer for 'hkbLayerTypeInfo''   hkblayerreflection.cpp:246
namespace f4m_142afd5b0 {
extern const char* hkbLayerTypeInfo_f;
extern const char* DAT_146567ea8;
extern void* DAT_146567eb0;
extern void* DAT_146567eb8;
extern void* DAT_146567ec0;
extern unsigned __int64 DAT_146567ec8;
void* getVtablehkbLayer_f();
void finishLoadedObjecthkbLayer_f(void* apObject);
void cleanupLoadedObjecthkbLayer_f(void* apObject);

void init_hkbLayerTypeInfo()
{
	void* pType = getVtablehkbLayer_f();
	hkbLayerTypeInfo_f = "hkbLayer";
	DAT_146567ea8 = "!hkbLayer";
	DAT_146567eb0 = finishLoadedObjecthkbLayer_f;
	DAT_146567eb8 = cleanupLoadedObjecthkbLayer_f;
	DAT_146567ec0 = pType;
	DAT_146567ec8 = 0x60;
}
}   // namespace f4m_142afd5b0
