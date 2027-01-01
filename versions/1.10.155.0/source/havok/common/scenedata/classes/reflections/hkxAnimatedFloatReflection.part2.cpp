#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141ab9330
// finishLoadedObjecthkxAnimatedFloat   hkxanimatedfloatreflection.cpp:71
namespace f4m_141ab9340 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e07510;

void finishLoadedObjecthkxAnimatedFloat_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e07510;
    }
}
}   // namespace f4m_141ab9340

// @f4 0x141ab9350
// cleanupLoadedObjecthkxAnimatedFloat   hkxanimatedfloatreflection.cpp:77
namespace f4m_141ab9360 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkxAnimatedFloat_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ab9360

// @f4 0x141ab9360
// getVtablehkxAnimatedFloat   hkxanimatedfloatreflection.cpp:81
namespace f4m_141ab9370 {
extern unsigned char DAT_142e07510[];

void* getVtablehkxAnimatedFloat_f()
{
    return DAT_142e07510;
}
}   // namespace f4m_141ab9370

// @f4 0x141ab94f0
// hkxAnimatedFloat::getClassType   hkxanimatedfloat.h:29
namespace f4m_141ab9500 {
extern unsigned char hkxAnimatedFloatClass_f[];

void* hkxAnimatedFloat_getClassType()
{
    return hkxAnimatedFloatClass_f;
}
}   // namespace f4m_141ab9500

// @f4 0x142aeaae0
// `dynamic initializer for 'hkxAnimatedFloatClass''   hkxanimatedfloatreflection.cpp:61
namespace f4m_142aeaaf0 {
extern unsigned char hkxAnimatedFloatClass_Members_f[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkxAnimatedFloatClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxAnimatedFloatClass()
{
    hkClass_ctor(hkxAnimatedFloatClass_f, "hkxAnimatedFloat", hkReferencedObjectClass_f, 40, 0, 0, 0, 0, hkxAnimatedFloatClass_Members_f, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142aeaaf0

// @f4 0x142aeab50
// `dynamic initializer for 'hkxAnimatedFloatClass_Members''   hkxanimatedfloatreflection.cpp:44
namespace f4m_142aeab60 {
extern uint64_t hkxAttributeHintEnum;
extern uint64_t DAT_143840f38;

void init_hkxAnimatedFloatClass_Members()
{
    DAT_143840f38 = hkxAttributeHintEnum;
}
}   // namespace f4m_142aeab60

// @f4 0x142aeab60
// `dynamic initializer for 'hkxAnimatedFloatTypeInfo''   hkxanimatedfloatreflection.cpp:103
namespace f4m_142aeab70 {

extern uint64_t DAT_145b0ccb8;
extern const char* hkxAnimatedFloatTypeInfo_f;
extern void* DAT_145b0ccb0;
extern const char* DAT_145b0cc98;
extern void (*DAT_145b0cca0)();
extern void (*DAT_145b0cca8)();

void* getVtablehkxAnimatedFloat_f();
void finishLoadedObjecthkxAnimatedFloat_2();
void cleanupLoadedObjecthkxAnimatedFloat_2();

// Fills a global class descriptor record.
void init_hkxAnimatedFloatTypeInfo()
{
    void* parent = getVtablehkxAnimatedFloat_f();
    DAT_145b0ccb8 = 0x28;
    hkxAnimatedFloatTypeInfo_f = "hkxAnimatedFloat";
    DAT_145b0cc98 = "!hkxAnimatedFloat";
    DAT_145b0cca0 = finishLoadedObjecthkxAnimatedFloat_2;
    DAT_145b0cca8 = cleanupLoadedObjecthkxAnimatedFloat_2;
    DAT_145b0ccb0 = parent;
}

}   // namespace f4m_142aeab70
