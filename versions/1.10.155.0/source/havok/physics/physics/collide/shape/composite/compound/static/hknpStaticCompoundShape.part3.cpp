#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141e141b0
// hknpStaticCompoundShape::~hknpStaticCompoundShape   hknpstaticcompoundshape.cpp:44
namespace f4m_141e141c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xb8];
    void* mc0; // +0xc0
};


extern unsigned char DAT_142e99da8[];
void hknpCompoundShape_dtor(void*);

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

void hknpStaticCompoundShape_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142e99da8;
    if (apArg1->mc0 != 0)
    {
        HkRemoveReference(apArg1->mc0);
        apArg1->mc0 = 0;
    }
    hknpCompoundShape_dtor(apArg1);
}
}   // namespace f4m_141e141c0
