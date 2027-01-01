#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x14175b600
// hkSingletonInitNode::populate   hksingleton.cpp:14
namespace f4m_14175b610 {
struct hkSingletonInitNode
{
    const char* m_name;
    void* m_createFunc;
    hkSingletonInitNode* m_next;
    void** m_value;
};

struct hkStringMapOperations
{
    uint8_t dummy;
};

void hkCachedHashMap_ctor(void*, hkStringMapOperations);
void hkCachedHashMap_dtor(void*);
hkSingletonInitNode* hkCachedHashMap_getWithDefault(void*, const char*, uint64_t);
void hkCachedHashMap_insert(void*, const char*, const hkSingletonInitNode*);

struct hkCachedHashMap
{
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    int m_capacity;
    int m_pad;

    hkCachedHashMap(hkStringMapOperations ops = hkStringMapOperations())
    {
        hkCachedHashMap_ctor(this, ops);
    }
    ~hkCachedHashMap()
    {
        hkCachedHashMap_dtor(this);
    }
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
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

void hkSingletonInitNode_populate(hkSingletonInitNode* dstBase, const hkSingletonInitNode* srcBase)
{
    hkCachedHashMap srcNodeFromName;
    if (srcBase != 0)
    {
        do
        {
            hkCachedHashMap_insert(&srcNodeFromName, srcBase->m_name, srcBase);
            srcBase = srcBase->m_next;
        } while (srcBase != 0);
    }
    if (dstBase != 0)
    {
        do
        {
            hkSingletonInitNode* s = hkCachedHashMap_getWithDefault(&srcNodeFromName, dstBase->m_name, 0);
            if (s != 0)
            {
                *dstBase->m_value = *s->m_value;
                if (*dstBase->m_value != 0)
                {
                    HkAddReference(*dstBase->m_value);
                }
            }
            dstBase = dstBase->m_next;
        } while (dstBase != 0);
    }
}
}   // namespace f4m_14175b610
