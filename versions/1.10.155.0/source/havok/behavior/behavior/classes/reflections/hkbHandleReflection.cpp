#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de47b0
// finishLoadedObjecthkbHandle   hkbhandlereflection.cpp:138
namespace f4m_141de47c0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142dcc548;

void finishLoadedObjecthkbHandle_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dcc548;
    }
}
}   // namespace f4m_141de47c0

// @f4 0x141de47d0
// cleanupLoadedObjecthkbHandle   hkbhandlereflection.cpp:144
namespace f4m_141de47e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbHandle_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de47e0

// @f4 0x141de47e0
// getVtablehkbHandle   hkbhandlereflection.cpp:148
namespace f4m_141de47f0 {
extern unsigned char DAT_142dcc548[];

void* getVtablehkbHandle_f()
{
    return DAT_142dcc548;
}
}   // namespace f4m_141de47f0

// @f4 0x141de47f0
// hkbHandle::hkbHandle   hkbhandle.h:87
namespace f4m_141de4800 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dcc548[];

Object* hkbHandle_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142dcc548;
    return apArg1;
}
}   // namespace f4m_141de4800

// @f4 0x141de4800
// hkbHandle::operator new   hkbhandle.h:29
namespace f4m_141de4810 {
class hkbHandle {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbHandle::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de4810

// @f4 0x142afd090
// `dynamic initializer for 'hkbHandleClass''   hkbhandlereflection.cpp:128
namespace f4m_142afd0a0 {
extern unsigned char hkbHandleClass_Members[];
extern unsigned char hkbHandle_Default[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbHandleClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbHandleClass()
{
    hkClass_ctor(hkbHandleClass_f, "hkbHandle", hkReferencedObjectClass_f, 48, 0, 0, 0, 0, hkbHandleClass_Members, 4, hkbHandle_Default, 0, 0, 2);
}
}   // namespace f4m_142afd0a0

// @f4 0x142afd100
// `dynamic initializer for 'hkbHandleTypeInfo''   hkbhandlereflection.cpp:170
namespace f4m_142afd110 {
extern const char* hkbHandleTypeInfo_f;
extern const char* DAT_146567bc8;
extern void* DAT_146567bd0;
extern void* DAT_146567bd8;
extern void* DAT_146567be0;
extern unsigned __int64 DAT_146567be8;
void* getVtablehkbHandle_f();
void finishLoadedObjecthkbHandle_f(void* apObject);
void cleanupLoadedObjecthkbHandle_f(void* apObject);

void init_hkbHandleTypeInfo()
{
	void* pType = getVtablehkbHandle_f();
	hkbHandleTypeInfo_f = "hkbHandle";
	DAT_146567bc8 = "!hkbHandle";
	DAT_146567bd0 = finishLoadedObjecthkbHandle_f;
	DAT_146567bd8 = cleanupLoadedObjecthkbHandle_f;
	DAT_146567be0 = pType;
	DAT_146567be8 = 0x30;
}
}   // namespace f4m_142afd110
