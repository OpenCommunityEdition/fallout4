#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141ab87e0
// finishLoadedObjecthkxSparselyAnimatedInt   hkxsparselyanimatedintreflection.cpp:68
namespace f4m_141ab87f0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e07308;

void finishLoadedObjecthkxSparselyAnimatedInt_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e07308;
    }
}
}   // namespace f4m_141ab87f0

// @f4 0x141ab8800
// cleanupLoadedObjecthkxSparselyAnimatedInt   hkxsparselyanimatedintreflection.cpp:74
namespace f4m_141ab8810 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkxSparselyAnimatedInt_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ab8810

// @f4 0x141ab8810
// getVtablehkxSparselyAnimatedInt   hkxsparselyanimatedintreflection.cpp:78
namespace f4m_141ab8820 {
extern unsigned char DAT_142e07308[];

void* getVtablehkxSparselyAnimatedInt_f()
{
    return DAT_142e07308;
}
}   // namespace f4m_141ab8820

// @f4 0x142aea740
// `dynamic initializer for 'hkxSparselyAnimatedIntClass''   hkxsparselyanimatedintreflection.cpp:58
namespace f4m_142aea750 {
// Registers the Havok "hkxSparselyAnimatedInt" type descriptor (src: the type-name
// string in the executable) by building the descriptor through the shared ctor.
extern "C" void hkClass_ctor(void* dest, const char* name, const void* data,
                              uint32_t size, uint64_t a5, uint32_t a6,
                              uint64_t a7, uint32_t a8, uint64_t a9,
                              uint32_t a10, uint64_t a11, uint64_t a12,
                              uint32_t a13, uint32_t a14);

extern char hkxSparselyAnimatedIntClass_f;
extern char hkReferencedObjectClass_f;
extern char hkxSparselyAnimatedIntClass_Members;

void RegisterHKXSparselyAnimatedInt()
{
    hkClass_ctor(&hkxSparselyAnimatedIntClass_f, "hkxSparselyAnimatedInt", &hkReferencedObjectClass_f,
                  0x30, 0, 0, 0, 0, (uint64_t)&hkxSparselyAnimatedIntClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142aea750

// @f4 0x142aea7b0
// `dynamic initializer for 'hkxSparselyAnimatedIntTypeInfo''   hkxsparselyanimatedintreflection.cpp:100
namespace f4m_142aea7c0 {
struct hkClass;

// Registration record of a Havok type.
struct hkTypeInfo
{
    const char* typeName;          // 0x00
    const char* scopedName;        // 0x08
    void (*finishLoadedObject)();  // 0x10
    void (*cleanupLoadedObject)(); // 0x18
    const hkClass* vtableClass;    // 0x20
    uint64_t size;                 // 0x28

    void Set(const char* name, const char* scoped, void (*finish)(), void (*cleanup)(), const hkClass* klass,
             uint64_t objectSize)
    {
        typeName = name;
        scopedName = scoped;
        finishLoadedObject = finish;
        cleanupLoadedObject = cleanup;
        vtableClass = klass;
        size = objectSize;
    }
};

extern hkTypeInfo hkxSparselyAnimatedIntTypeInfo_f;

const hkClass* getVtablehkxSparselyAnimatedInt_f();
void finishLoadedObjecthkxSparselyAnimatedInt_2();
void cleanupLoadedObjecthkxSparselyAnimatedInt_2();

// Registers hkxSparselyAnimatedInt at startup.
void init_hkxSparselyAnimatedIntTypeInfo()
{
    hkxSparselyAnimatedIntTypeInfo_f.Set("hkxSparselyAnimatedInt", "!hkxSparselyAnimatedInt", finishLoadedObjecthkxSparselyAnimatedInt_2, cleanupLoadedObjecthkxSparselyAnimatedInt_2, getVtablehkxSparselyAnimatedInt_f(),
                      0x30);
}
}   // namespace f4m_142aea7c0
