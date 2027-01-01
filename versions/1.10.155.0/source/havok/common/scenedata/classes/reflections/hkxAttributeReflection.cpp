#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141ab9b80
// hkxAttribute::staticClass   hkxattributereflection.cpp:79
namespace f4m_141ab9b90 {
extern unsigned char hkxAttributeClass_f[];

void* hkxAttribute_staticClass()
{
    return hkxAttributeClass_f;
}
}   // namespace f4m_141ab9b90

// @f4 0x141ab9b90
// finishLoadedObjecthkxAttribute   hkxattributereflection.cpp:86
namespace f4m_141ab9ba0 {
void hkxAttribute_ctor(void* pThis, int flag);

void finishLoadedObjecthkxAttribute_f(void* p, int flag)
{
    if (p)
        hkxAttribute_ctor(p, flag);
}
}   // namespace f4m_141ab9ba0

// @f4 0x141ab9bb0
// cleanupLoadedObjecthkxAttribute   hkxattributereflection.cpp:92
namespace f4m_141ab9bc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


void hkStringPtr_dtor(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void cleanupLoadedObjecthkxAttribute_f(Object* apArg1)
{
    if (apArg1->m8 != 0)
    {
        HkRemoveReference(apArg1->m8);
    }
    apArg1->m8 = 0;
    hkStringPtr_dtor(apArg1);
}
}   // namespace f4m_141ab9bc0

// @f4 0x142aeae50
// `dynamic initializer for 'hkxAttributeClass''   hkxattributereflection.cpp:76
namespace f4m_142aeae60 {
extern unsigned char hkxAttributeEnums[];
extern unsigned char hkxAttributeClass_Members[];
extern unsigned char hkxAttributeClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxAttributeClass()
{
    hkClass_ctor(hkxAttributeClass_f, "hkxAttribute", 0, 16, 0, 0, hkxAttributeEnums, 1, hkxAttributeClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142aeae60
