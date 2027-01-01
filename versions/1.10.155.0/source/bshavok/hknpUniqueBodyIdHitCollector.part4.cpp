#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stddef.h>
#include <windows.h>
#include <emmintrin.h>
#include "BSTArray.h"

// @f4 0x141db49d0
// hknpUniqueBodyIdHitCollector::addHit   hknpuniquebodyidhitcollector.cpp:21
namespace f4m_141db49e0 {
struct Object_141db49e0
{
    uint8_t unk00[0x40];   
    int32_t key;           
    uint8_t unk44[0x1c];   
};

struct Container_141db49e0
{
    uint8_t unk00[0x20];   
    Object_141db49e0* entries;  
    int32_t count;         
};

struct Query_141db49e0
{
    uint8_t unk00[0x40];   
    int32_t key;           
};

void hknpAllHitsCollector_addHit(Container_141db49e0* container);

void hknpUniqueBodyIdHitCollector_addHit(Container_141db49e0* container, Query_141db49e0* query)
{
    int64_t count = container->count;
    bool found = false;
    int64_t i = 0;
    if (count > 0)
    {
        do
        {
            if (found)
                return;
            found = container->entries[i].key == query->key;
            ++i;
        } while (i < count);
    }
    if (!found)
        hknpAllHitsCollector_addHit(container);
}
}   // namespace f4m_141db49e0

// @f4 0x141db4a20
// hknpUniqueBodyIdHitCollector::registerAsLatentCollector   hknpuniquebodyidhitcollector.cpp:32
namespace f4m_141db4a30 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x3f0];
    Object2* m3f0; // +0x3f0
};

struct Object2
{
    uint8_t pad0[0x4e8];
    unsigned char m4e8; // +0x4e8
};

struct Object3
{
    uint8_t pad0[0x4e8];
    unsigned char m4e8; // +0x4e8
};


void hkSignal_unsubscribeAll(void*, void*);
void hknpUniqueBodyIdHitCollector_onBodyDestroyedSignal();
void hkSignal2_subscribe(void*, void*, void (*)(), int);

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

void hknpUniqueBodyIdHitCollector_registerAsLatentCollector(Object* apArg1, Object3* apArg2)
{
    if (apArg1->m3f0 != 0)
    {
        hkSignal_unsubscribeAll(&apArg1->m3f0->m4e8, apArg1);
    }
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    if (apArg1->m3f0 != 0)
    {
        HkRemoveReference(apArg1->m3f0);
    }
    apArg1->m3f0 = (Object2*)apArg2;
    hkSignal2_subscribe(&apArg2->m4e8, apArg1, hknpUniqueBodyIdHitCollector_onBodyDestroyedSignal, 0);
}
}   // namespace f4m_141db4a30

// @f4 0x141db4af0
// hknpUniqueBodyIdHitCollector::onBodyDestroyedSignal   hknpuniquebodyidhitcollector.cpp:43
namespace f4m_141db4b00 {
class hknpWorld;
struct hknpBodyId
{
    unsigned int m_value;
};
struct HitRecord
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    unsigned int m_bodyId;      // 0x40
    uint32_t unk44;
    uint64_t unk48, unk50, unk58;
};
class hknpUniqueBodyIdHitCollector
{
public:
    void hknpUniqueBodyIdHitCollector_onBodyDestroyedSignal(hknpWorld* world, hknpBodyId removedId);

    uint64_t unk00, unk08, unk10, unk18;
    hkArray<HitRecord> m_hits;          // 0x20
};

// Subscribed to the signal that a body is destroyed: removes the hit of that body from the collected hits.
void hknpUniqueBodyIdHitCollector::hknpUniqueBodyIdHitCollector_onBodyDestroyedSignal(hknpWorld*, hknpBodyId removedId)
{
    const int notFound = 0x7fffffff;
    int found = notFound;
    for (int i = 0; i < m_hits.getSize() && found == notFound; ++i)
    {
        if (m_hits[i].m_bodyId == removedId.m_value)
            found = i;
    }
    if (found != notFound)
        m_hits.removeAt(found);
}
}   // namespace f4m_141db4b00

// @f4 0x141db4b80
// hknpClosestUniqueBodyIdHitCollector::hknpClosestUniqueBodyIdHitCollector   hknpuniquebodyidhitcollector.cpp:60
namespace f4m_141db4b90 {
// src: PC_PDB_2019 0x141db4b90 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern char DAT_142e43358[];

extern __m128 DAT_143828470;
void* hknpUniqueBodyIdHitCollector_ctor(void* self);

class hknpClosestUniqueBodyIdHitCollector
{
public:
    hknpClosestUniqueBodyIdHitCollector();

    uint8_t base00[0x400];   // hknpUniqueBodyIdHitCollector (constructor 0x140237b50)
    struct { __m128 unk00; } Center;   // 400 hkVector4f
};

hknpClosestUniqueBodyIdHitCollector::hknpClosestUniqueBodyIdHitCollector()
{
    hknpUniqueBodyIdHitCollector_ctor(this);
    ((void**)this)[0] = (void*)DAT_142e43358;
    Center.unk00 = DAT_143828470;
}
}   // namespace f4m_141db4b90

// @f4 0x141db4bc0
// hknpClosestUniqueBodyIdHitCollector::hknpClosestUniqueBodyIdHitCollector   hknpuniquebodyidhitcollector.cpp:66
namespace f4m_141db4bd0 {
// src: PC_PDB_2019 0x141db4bd0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hknpUniqueBodyIdHitCollector
{
public:
    hknpUniqueBodyIdHitCollector();
    virtual ~hknpUniqueBodyIdHitCollector();
    uint8_t pad08[0x3f8];
};

struct hkVector4f
{
    hkVector4f(__m128 aunk00) : unk00(aunk00) {}

    __m128 unk00;   // 00
};

class hknpClosestUniqueBodyIdHitCollector : public hknpUniqueBodyIdHitCollector
{
public:
    hknpClosestUniqueBodyIdHitCollector(hkVector4f const&);

    hkVector4f Center;   // 400 hkVector4f
};

hknpClosestUniqueBodyIdHitCollector::hknpClosestUniqueBodyIdHitCollector(hkVector4f const& arCenter)
    : hknpUniqueBodyIdHitCollector(), Center(*(const __m128*)((const uint8_t*)&arCenter + 0x0))
{
}
}   // namespace f4m_141db4bd0
