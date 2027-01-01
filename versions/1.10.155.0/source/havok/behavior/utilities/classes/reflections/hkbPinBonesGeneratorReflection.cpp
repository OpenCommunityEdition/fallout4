#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>
#include <new>

// @f4 0x141deea30
// finishLoadedObjecthkbPinBonesGenerator   hkbpinbonesgeneratorreflection.cpp:140
namespace f4m_141deea40 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbPinBonesGenerator_ctor(void* apThis);

void finishLoadedObjecthkbPinBonesGenerator_f(void* apThis)
{
	if (apThis)
		hkbPinBonesGenerator_ctor(apThis);
}
}   // namespace f4m_141deea40

// @f4 0x141deea50
// cleanupLoadedObjecthkbPinBonesGenerator   hkbpinbonesgeneratorreflection.cpp:146
namespace f4m_141deea60 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbPinBonesGenerator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141deea60

// @f4 0x141deea60
// getVtablehkbPinBonesGenerator   hkbpinbonesgeneratorreflection.cpp:150
namespace f4m_141deea70 {
class hkFinishLoadedObjectFlag {
public:
    int m_finishing;
    hkFinishLoadedObjectFlag() : m_finishing(0) {}
};

class hkbPinBonesGenerator {
public:
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    hkbPinBonesGenerator(hkFinishLoadedObjectFlag flag) throw();
    char pad[0xB0];
};

// src: PC_PDB_2019 0x141deea70
const void* getVtablehkbPinBonesGenerator() {
    union {
        void* ptr;
        char buf[sizeof(hkbPinBonesGenerator)];
    } u;
    new (u.buf) hkbPinBonesGenerator(hkFinishLoadedObjectFlag());
    return u.ptr;
}
}   // namespace f4m_141deea70

// @f4 0x142b04dc0
// `dynamic initializer for 'hkbPinBonesGeneratorClass''   hkbpinbonesgeneratorreflection.cpp:130
namespace f4m_142b04dd0 {
extern unsigned char hkbPinBonesGeneratorClass_Members[];
extern unsigned char hkbPinBonesGenerator_Default[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char hkbPinBonesGeneratorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbPinBonesGeneratorClass()
{
    hkClass_ctor(hkbPinBonesGeneratorClass_f, "hkbPinBonesGenerator", hkbGeneratorClass, 168, 0, 0, 0, 0, hkbPinBonesGeneratorClass_Members, 4, hkbPinBonesGenerator_Default, 0, 0, 0);
}
}   // namespace f4m_142b04dd0

// @f4 0x142b04e30
// `dynamic initializer for 'hkbPinBonesGeneratorTypeInfo''   hkbpinbonesgeneratorreflection.cpp:172
namespace f4m_142b04e40 {
// dynamic initializer for 'hkbPinBonesGeneratorTypeInfo' // src: PDB 1.10.155

extern const char DAT_142e6f020[];  // "hkbPinBonesGenerator"
extern const char DAT_142e6f038[];  // "!hkbPinBonesGenerator"
extern unsigned __int64 hkbPinBonesGeneratorTypeInfo_f;
extern unsigned __int64 DAT_14656cd28;
extern unsigned __int64 DAT_14656cd30;
extern unsigned __int64 DAT_14656cd38;
extern unsigned __int64 DAT_14656cd40;
extern unsigned __int64 DAT_14656cd48;

extern unsigned __int64 __fastcall getVtablehkbPinBonesGenerator_f(void);  // getVtablehkbPinBonesGenerator // src: PDB 1.10.155
extern void __fastcall finishLoadedObjecthkbPinBonesGenerator_f(void*, int);  // finishLoadedObjecthkbPinBonesGenerator // src: PDB 1.10.155
extern void __fastcall cleanupLoadedObjecthkbPinBonesGenerator_f(void*);  // cleanupLoadedObjecthkbPinBonesGenerator // src: PDB 1.10.155

unsigned __int64 __fastcall init_hkbPinBonesGeneratorTypeInfo(void)
{
    unsigned __int64 vtable = getVtablehkbPinBonesGenerator_f();
    DAT_14656cd48 = 0xa8;
    hkbPinBonesGeneratorTypeInfo_f = (unsigned __int64)DAT_142e6f020;
    DAT_14656cd40 = vtable;
    DAT_14656cd28 = (unsigned __int64)DAT_142e6f038;
    DAT_14656cd30 = (unsigned __int64)&finishLoadedObjecthkbPinBonesGenerator_f;
    DAT_14656cd38 = (unsigned __int64)&cleanupLoadedObjecthkbPinBonesGenerator_f;
    return vtable;
}
}   // namespace f4m_142b04e40
