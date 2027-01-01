#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x1419c8160
// finishLoadedObjecthknpCharacterProxyCinfo   hknpcharacterproxycinforeflection.cpp:349
namespace f4m_1419c8170 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142dd1b18;

void finishLoadedObjecthknpCharacterProxyCinfo_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dd1b18;
    }
}
}   // namespace f4m_1419c8170

// @f4 0x1419c8180
// cleanupLoadedObjecthknpCharacterProxyCinfo   hknpcharacterproxycinforeflection.cpp:355
namespace f4m_1419c8190 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpCharacterProxyCinfo_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419c8190

// @f4 0x1419c8190
// getVtablehknpCharacterProxyCinfo   hknpcharacterproxycinforeflection.cpp:359
namespace f4m_1419c81a0 {
extern unsigned char DAT_142dd1b18[];

void* getVtablehknpCharacterProxyCinfo_f()
{
    return DAT_142dd1b18;
}
}   // namespace f4m_1419c81a0

// @f4 0x1419c81a0
// hkRangeInt32Attribute::hkRangeInt32Attribute   hkattributes.h:62
namespace f4m_1419c81b0 {
// src: PC_PDB_2019 0x1419c81b0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkRangeInt32Attribute
{
public:
    hkRangeInt32Attribute(int, int, int, int);

    int m_absmin;   // 00
    int m_absmax;   // 04
    int m_softmin;   // 08
    int m_softmax;   // 0C
};

hkRangeInt32Attribute::hkRangeInt32Attribute(int absmin, int absmax, int softmin, int softmax)
    : m_absmin((int)absmin), m_absmax((int)absmax), m_softmin((int)softmin), m_softmax((int)softmax)
{
}
}   // namespace f4m_1419c81b0

// @f4 0x1419c81c0
// hknpCharacterProxyCinfo::hknpCharacterProxyCinfo   hknpcharacterproxycinfo.h:196
namespace f4m_1419c81d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dd1b18[];

Object* hknpCharacterProxyCinfo_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142dd1b18;
    return apArg1;
}
}   // namespace f4m_1419c81d0

// @f4 0x1419c81d0
// hknpCharacterProxyCinfo::operator new   hknpcharacterproxycinfo.h:26
namespace f4m_1419c81e0 {
// src: PC_PDB_2019 0x1419c81e0  static void* hknpCharacterProxyCinfo::operator new(unsigned __int64, void* p)
void* hknpCharacterProxyCinfo_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1419c81e0

// @f4 0x142ae5d90
// `dynamic initializer for 'hknpCharacterProxyCinfoClass''   hknpcharacterproxycinforeflection.cpp:339
namespace f4m_142ae5da0 {
extern unsigned char hknpCharacterProxyCinfoClass_Members[];
extern unsigned char hknpCharacterProxyCinfo_Default[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hknpCharacterProxyCinfoClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hknpCharacterProxyCinfoClass()
{
    hkClass_ctor(hknpCharacterProxyCinfoClass_f, "hknpCharacterProxyCinfo", hkReferencedObjectClass_f, 176, 0, 0, 0, 0, hknpCharacterProxyCinfoClass_Members, 22, hknpCharacterProxyCinfo_Default, 0, 0, 1);
}
}   // namespace f4m_142ae5da0

// @f4 0x142ae5e00
// `dynamic initializer for 'hknpCharacterProxyCinfoTypeInfo''   hknpcharacterproxycinforeflection.cpp:381
namespace f4m_142ae5e10 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehknpCharacterProxyCinfo_f();
extern unsigned char finishLoadedObjecthknpCharacterProxyCinfo_2[];
extern unsigned char cleanupLoadedObjecthknpCharacterProxyCinfo_2[];

extern const char* hknpCharacterProxyCinfoTypeInfo_f;
extern const char* DAT_145b09a98;
extern void* DAT_145b09aa0;
extern void* DAT_145b09aa8;
extern void* DAT_145b09ab0;
extern uint64_t DAT_145b09ab8;

void init_hknpCharacterProxyCinfoTypeInfo()
{
    void* parent = getVtablehknpCharacterProxyCinfo_f();
    DAT_145b09ab8 = 0xb0;
    hknpCharacterProxyCinfoTypeInfo_f = "hknpCharacterProxyCinfo";
    DAT_145b09a98 = "!hknpCharacterProxyCinfo";
    DAT_145b09aa0 = finishLoadedObjecthknpCharacterProxyCinfo_2;
    DAT_145b09aa8 = cleanupLoadedObjecthknpCharacterProxyCinfo_2;
    DAT_145b09ab0 = parent;
}
}   // namespace f4m_142ae5e10
