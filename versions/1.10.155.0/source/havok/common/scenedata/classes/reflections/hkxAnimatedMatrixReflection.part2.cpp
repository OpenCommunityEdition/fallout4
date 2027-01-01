#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141ab9890
// finishLoadedObjecthkxAnimatedMatrix   hkxanimatedmatrixreflection.cpp:71
namespace f4m_141ab98a0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e075f8;

void finishLoadedObjecthkxAnimatedMatrix_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e075f8;
    }
}
}   // namespace f4m_141ab98a0

// @f4 0x141ab98b0
// cleanupLoadedObjecthkxAnimatedMatrix   hkxanimatedmatrixreflection.cpp:77
namespace f4m_141ab98c0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkxAnimatedMatrix_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ab98c0

// @f4 0x141ab98c0
// getVtablehkxAnimatedMatrix   hkxanimatedmatrixreflection.cpp:81
namespace f4m_141ab98d0 {
extern unsigned char DAT_142e075f8[];

void* getVtablehkxAnimatedMatrix_f()
{
    return DAT_142e075f8;
}
}   // namespace f4m_141ab98d0

// @f4 0x142aead70
// `dynamic initializer for 'hkxAnimatedMatrixClass''   hkxanimatedmatrixreflection.cpp:61
namespace f4m_142aead80 {
extern unsigned char hkxAnimatedMatrixClass_Members_f[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkxAnimatedMatrixClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxAnimatedMatrixClass()
{
    hkClass_ctor(hkxAnimatedMatrixClass_f, "hkxAnimatedMatrix", hkReferencedObjectClass_f, 40, 0, 0, 0, 0, hkxAnimatedMatrixClass_Members_f, 2, 0, 0, 0, 2);
}
}   // namespace f4m_142aead80

// @f4 0x142aeade0
// `dynamic initializer for 'hkxAnimatedMatrixClass_Members''   hkxanimatedmatrixreflection.cpp:44
namespace f4m_142aeadf0 {
extern uint64_t hkxAttributeHintEnum;
extern uint64_t DAT_143841068;

void init_hkxAnimatedMatrixClass_Members()
{
    DAT_143841068 = hkxAttributeHintEnum;
}
}   // namespace f4m_142aeadf0

// @f4 0x142aeadf0
// `dynamic initializer for 'hkxAnimatedMatrixTypeInfo''   hkxanimatedmatrixreflection.cpp:103
namespace f4m_142aeae00 {

extern uint64_t DAT_145b0ce38;
extern const char* hkxAnimatedMatrixTypeInfo_f;
extern void* DAT_145b0ce30;
extern const char* DAT_145b0ce18;
extern void (*DAT_145b0ce20)();
extern void (*DAT_145b0ce28)();

void* getVtablehkxAnimatedMatrix_f();
void finishLoadedObjecthkxAnimatedMatrix_2();
void cleanupLoadedObjecthkxAnimatedMatrix_2();

// Fills a global class descriptor record.
void init_hkxAnimatedMatrixTypeInfo()
{
    void* parent = getVtablehkxAnimatedMatrix_f();
    DAT_145b0ce38 = 0x28;
    hkxAnimatedMatrixTypeInfo_f = "hkxAnimatedMatrix";
    DAT_145b0ce18 = "!hkxAnimatedMatrix";
    DAT_145b0ce20 = finishLoadedObjecthkxAnimatedMatrix_2;
    DAT_145b0ce28 = cleanupLoadedObjecthkxAnimatedMatrix_2;
    DAT_145b0ce30 = parent;
}

}   // namespace f4m_142aeae00
