#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a894b0
// finishLoadedObjecthkxAttributeHolder   hkxattributeholderreflection.cpp:70
namespace f4m_141a894c0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142dff228;

void finishLoadedObjecthkxAttributeHolder_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dff228;
    }
}
}   // namespace f4m_141a894c0

// @f4 0x141a894d0
// cleanupLoadedObjecthkxAttributeHolder   hkxattributeholderreflection.cpp:76
namespace f4m_141a894e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkxAttributeHolder_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141a894e0

// @f4 0x141a894e0
// getVtablehkxAttributeHolder   hkxattributeholderreflection.cpp:80
namespace f4m_141a894f0 {
extern unsigned char DAT_142dff228[];

void* getVtablehkxAttributeHolder_f()
{
    return DAT_142dff228;
}
}   // namespace f4m_141a894f0

// @f4 0x141a894f0
// hkxAttributeHolder::operator new   hkxattributeholder.h:22
namespace f4m_141a89500 {
// src: PC_PDB_2019 0x141a89500  static void* hkxAttributeHolder::operator new(unsigned __int64, void* p)
void* hkxAttributeHolder_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141a89500

// @f4 0x142ae9050
// `dynamic initializer for 'hkxAttributeHolderClass''   hkxattributeholderreflection.cpp:60
namespace f4m_142ae9060 {
extern unsigned char hkxAttributeHolderClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkxAttributeHolderClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxAttributeHolderClass()
{
    hkClass_ctor(hkxAttributeHolderClass_f, "hkxAttributeHolder", hkReferencedObjectClass_f, 32, 0, 0, 0, 0, hkxAttributeHolderClass_Members, 1, 0, 0, 0, 2);
}
}   // namespace f4m_142ae9060

// @f4 0x142ae90c0
// `dynamic initializer for 'hkxAttributeHolderTypeInfo''   hkxattributeholderreflection.cpp:102
namespace f4m_142ae90d0 {
// Reflection type info record of the Havok attribute holder class.
struct hkTypeInfo
{
    const char* m_typeName;
    const char* m_scopedName;
    void (*m_finishLoadedObjectFunction)(void*, int);
    void (*m_cleanupLoadedObjectFunction)(void*);
    const void* m_vtable;
    unsigned __int64 m_size;
};

extern hkTypeInfo hkxAttributeHolderTypeInfo_f;
extern const char DAT_142dd8940[];  // "hkxAttributeHolder"
extern const char DAT_142e01d40[];  // "!hkxAttributeHolder"

void** getVtablehkxAttributeHolder_f();          // getVtablehkxAttributeHolder
void finishLoadedObjecthkxAttributeHolder_f(void*, int);  // finishLoadedObjecthkxAttributeHolder
void cleanupLoadedObjecthkxAttributeHolder_f(void*);       // cleanupLoadedObjecthkxAttributeHolder

// dynamic initializer for 'hkxAttributeHolderTypeInfo'  // src: PDB 1.10.155
void init_hkxAttributeHolderTypeInfo()
{
    void** vtable = getVtablehkxAttributeHolder_f();
    hkxAttributeHolderTypeInfo_f.m_typeName = DAT_142dd8940;
    hkxAttributeHolderTypeInfo_f.m_size = 32;  // sizeof(hkxAttributeHolder)
    hkxAttributeHolderTypeInfo_f.m_scopedName = DAT_142e01d40;
    hkxAttributeHolderTypeInfo_f.m_finishLoadedObjectFunction = finishLoadedObjecthkxAttributeHolder_f;
    hkxAttributeHolderTypeInfo_f.m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkxAttributeHolder_f;
    hkxAttributeHolderTypeInfo_f.m_vtable = vtable;
}
}   // namespace f4m_142ae90d0
