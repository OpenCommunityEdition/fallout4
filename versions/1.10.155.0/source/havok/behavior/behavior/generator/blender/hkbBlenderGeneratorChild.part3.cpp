#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x1419b9c50
// hkbBlenderGeneratorChild::~hkbBlenderGeneratorChild   hkbblendergeneratorchild.cpp:42
namespace f4m_1419b9c60 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x30];
    void* m38; // +0x38
};


extern unsigned char DAT_142dd0338[];
void hkbBindable_dtor(void*);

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

void hkbBlenderGeneratorChild_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142dd0338;
    if (apArg1->m38 != 0)
    {
        HkRemoveReference(apArg1->m38);
    }
    apArg1->m38 = 0;
    hkbBindable_dtor(apArg1);
}
}   // namespace f4m_1419b9c60

// @f4 0x1419b9cc0
// hkbBlenderGeneratorChild::collectBindables   hkbblendergeneratorchild.cpp:46
namespace f4m_1419b9cd0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0(void*);
};

struct Object2
{
    uint8_t pad0[0x38];
    Object3* m38; // +0x38
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(Object*);
};


void hkbBlenderGeneratorChild_collectBindables(Object2* apArg1, Object* apArg2)
{
    apArg2->vf0(apArg1);
    if (apArg1->m38 != 0)
    {
        apArg1->m38->vf4(apArg2);
    }
}
}   // namespace f4m_1419b9cd0
