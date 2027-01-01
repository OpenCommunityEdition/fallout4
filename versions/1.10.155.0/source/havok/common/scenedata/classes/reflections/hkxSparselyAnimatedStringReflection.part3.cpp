#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141ab9140
// finishLoadedObjecthkxSparselyAnimatedString   hkxsparselyanimatedstringreflection.cpp:71
namespace f4m_141ab9150 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e074c8;

void finishLoadedObjecthkxSparselyAnimatedString_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e074c8;
    }
}
}   // namespace f4m_141ab9150

// @f4 0x141ab9160
// cleanupLoadedObjecthkxSparselyAnimatedString   hkxsparselyanimatedstringreflection.cpp:77
namespace f4m_141ab9170 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkxSparselyAnimatedString_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ab9170

// @f4 0x141ab9170
// getVtablehkxSparselyAnimatedString   hkxsparselyanimatedstringreflection.cpp:81
namespace f4m_141ab9180 {
extern unsigned char DAT_142e074c8[];

void* getVtablehkxSparselyAnimatedString_f()
{
    return DAT_142e074c8;
}
}   // namespace f4m_141ab9180

// @f4 0x142aeaa10
// `dynamic initializer for 'hkxSparselyAnimatedStringClass''   hkxsparselyanimatedstringreflection.cpp:61
namespace f4m_142aeaa20 {
extern unsigned char hkxSparselyAnimatedStringClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkxSparselyAnimatedStringClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxSparselyAnimatedStringClass()
{
    hkClass_ctor(hkxSparselyAnimatedStringClass_f, "hkxSparselyAnimatedString", hkReferencedObjectClass_f, 48, 0, 0, 0, 0, hkxSparselyAnimatedStringClass_Members, 2, 0, 0, 0, 2);
}
}   // namespace f4m_142aeaa20

// @f4 0x142aeaa80
// `dynamic initializer for 'hkxSparselyAnimatedStringTypeInfo''   hkxsparselyanimatedstringreflection.cpp:103
namespace f4m_142aeaa90 {
extern const char* hkxSparselyAnimatedStringTypeInfo_f;
extern const char* DAT_145b0cc18;
extern void* DAT_145b0cc20;
extern void* DAT_145b0cc28;
extern void* DAT_145b0cc30;
extern unsigned __int64 DAT_145b0cc38;
void* getVtablehkxSparselyAnimatedString_f();
void finishLoadedObjecthkxSparselyAnimatedString_f(void* apObject);
void cleanupLoadedObjecthkxSparselyAnimatedString_f(void* apObject);

void init_hkxSparselyAnimatedStringTypeInfo()
{
	void* pType = getVtablehkxSparselyAnimatedString_f();
	hkxSparselyAnimatedStringTypeInfo_f = "hkxSparselyAnimatedString";
	DAT_145b0cc18 = "!hkxSparselyAnimatedString";
	DAT_145b0cc20 = finishLoadedObjecthkxSparselyAnimatedString_f;
	DAT_145b0cc28 = cleanupLoadedObjecthkxSparselyAnimatedString_f;
	DAT_145b0cc30 = pType;
	DAT_145b0cc38 = 0x30;
}
}   // namespace f4m_142aeaa90
