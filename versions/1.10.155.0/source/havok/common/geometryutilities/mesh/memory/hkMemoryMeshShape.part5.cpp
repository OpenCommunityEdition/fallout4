#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x141f5c3d0
// hkMemoryMeshShape::unlockSection   hkmemorymeshshape.cpp:130
namespace f4m_141f5c3e0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
    uint8_t pad30[0x8];
    int m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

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

void hkMemoryMeshShape_unlockSection(Object2* apArg1, Object* apArg2)
{
    Object3* value3 = (Object3*)((uint8_t*)apArg1->m10 + ((__int64)apArg2->m38 * 0x38));
    void* value4 = apArg2->m28;
    if (apArg2->m28 != 0)
    {
        void* value = (uint8_t*)apArg1->m10 + ((__int64)apArg2->m38 * 0x38);
        void* value2 = apArg2->m28;
        HkAddReference(apArg2->m28);
        value3 = (Object3*)value;
        value4 = value2;
    }
    if (value3->m8 != 0)
    {
        HkRemoveReference(value3->m8);
    }
    value3->m8 = value4;
}
}   // namespace f4m_141f5c3e0
