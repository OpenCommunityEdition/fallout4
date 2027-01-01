#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141f666f0
// BSDistTriggerModifier::BSDistTriggerModifier   bsdisttriggermodifier.cpp:54
namespace f4m_141f66700 {
// BSDistTriggerModifier copy constructor (src: RTTI vtable names stored). Copies the
// target position, distances and the trigger event.

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThisReferencedObject();
    union {
        uint32_t memSizeAndRefCount;  // +0x08
        struct {
            uint16_t refCount;        // +0x08
            uint16_t memSize;         // +0x0a
        };
    };
};

static inline void AddReference(hkReferencedObject* obj)
{
    if (obj->memSize != 0) {
        uint32_t old;
        uint32_t next;
        do {
            old = obj->memSizeAndRefCount;
            next = ((old + 1) ^ old) & 0xffff ^ old;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&obj->memSizeAndRefCount, next, old) != old);
    }
}

static inline void RemoveReference(hkReferencedObject* obj)
{
    if (obj->memSize != 0) {
        uint32_t old;
        uint32_t next;
        do {
            old = obj->memSizeAndRefCount;
            next = ((old - 1) ^ old) & 0xffff ^ old;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&obj->memSizeAndRefCount, next, old) != old);
        if ((uint16_t)next == 0)
            obj->DeleteThisReferencedObject();
    }
}

struct hkRefPtr {
    hkReferencedObject* pntr;
    void operator=(const hkRefPtr& o)
    {
        hkReferencedObject* e = o.pntr;
        if (e)
            AddReference(e);
        if (pntr)
            RemoveReference(pntr);
        pntr = e;
    }
};

struct hkbEventProperty {
    int32_t id;          // +0x00
    hkRefPtr payload;    // +0x08
};

class hkbNode_FUN_1418bb5a0 {
public:
    hkbNode_FUN_1418bb5a0(const hkbNode_FUN_1418bb5a0& o);
    virtual ~hkbNode_FUN_1418bb5a0();
    uint8_t unk08[0x28];
    struct Flags { uint64_t bits; void Or(uint64_t m) { bits |= m; } } flags; // +0x30
    uint8_t unk38[0x18];
};

class hkbModifier : public hkbNode_FUN_1418bb5a0 {
public:
    hkbModifier(const hkbModifier& o) : hkbNode_FUN_1418bb5a0(o) { enable = o.enable; }
    virtual ~hkbModifier();
    bool enable;         // +0x50
};

class BSDistTriggerModifier : public hkbModifier {
public:
    BSDistTriggerModifier(const BSDistTriggerModifier& o);
    virtual ~BSDistTriggerModifier();

    uint8_t unk58[0x8];
    __m128 targetPosition;           // +0x60
    float distance;                  // +0x70
    float distanceTrigger;           // +0x74
    hkbEventProperty triggerEvent;   // +0x78
};

BSDistTriggerModifier::BSDistTriggerModifier(const BSDistTriggerModifier& o)
    : hkbModifier(o)
{
    targetPosition = o.targetPosition;
    distance = o.distance;
    distanceTrigger = o.distanceTrigger;
    triggerEvent.id = o.triggerEvent.id;
    triggerEvent.payload.pntr = 0;
    {
        hkReferencedObject* e = o.triggerEvent.payload.pntr;
        if (e)
            AddReference(e);
        if (triggerEvent.payload.pntr)
            RemoveReference(triggerEvent.payload.pntr);
        triggerEvent.payload.pntr = e;
    }
    flags.Or(1);
}
}   // namespace f4m_141f66700
