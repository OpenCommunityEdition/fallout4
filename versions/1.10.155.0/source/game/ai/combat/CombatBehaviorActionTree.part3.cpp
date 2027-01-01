#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stddef.h>
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <windows.h>
#include <emmintrin.h>

// @f4 0x1410d99d0
// GetWeaponType   combatbehavioractiontree.cpp:53
namespace f4m_1410d99e0 {
struct RefObject {
    virtual void Destroy(int flags);
    volatile long refCount;
};

struct Node {
    char pad[0x1a];
    unsigned char kind;
};

struct Handle {
    Node* node;
    RefObject* ref;
};

struct CleanupFlags {
    volatile int value;
};

void BGSObjectInstance_ctor(Handle* out, int node, int ref);
void BGSObjectInstance_ctor_2(Handle* out, const Handle* source);
int TESObjectWEAP_GetCombatWeaponType(Node* node, RefObject* ref);

static inline void Release(RefObject* ref)
{
    if (ref && _InterlockedDecrement(&ref->refCount) == 0)
        ref->Destroy(1);
}

int GetWeaponType_f(char* owner)
{
    Handle result;
    Handle empty;
    Handle copy;
    Handle found;
    Handle current;
    CleanupFlags cleanup;
    const Handle* source = (const Handle*)(owner + 0x10);
    cleanup.value = 0;
    BGSObjectInstance_ctor_2(&current, source);
    const Handle* chosen;
    unsigned int live;
    if (current.node->kind == 43) {
        live = 3;
        BGSObjectInstance_ctor_2(&found, source);
        BGSObjectInstance_ctor_2(&copy, &found);
        chosen = &copy;
    } else {
        live = 4;
        BGSObjectInstance_ctor(&empty, 0, 0);
        chosen = &empty;
    }
    BGSObjectInstance_ctor_2(&result, chosen);
    if (live & 4) {
        live &= ~4u;
        Release(empty.ref);
    }
    if (live & 2) {
        live &= ~2u;
        Release(copy.ref);
    }
    if (live & 1)
        Release(found.ref);
    Release(current.ref);
    int status = result.node ? TESObjectWEAP_GetCombatWeaponType(result.node, result.ref) : 7;
    Release(result.ref);
    return status;
}
}   // namespace f4m_1410d99e0

// @f4 0x1410dd7b0
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext,CombatBehaviorContextBase> >::CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext,   combatblackboard.inl:580
namespace f4m_1410dd7c0 {
// src: reasoned name. One field of a data layout: it constructs its part of the block (virtual slot 3).
class LayoutField {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Construct(void* part);  // 03 (reasoned name)

    char unk08[8];
    uint32_t offset;  // 10
};

// src: reasoned name. A data layout: its fields and the size of the block they describe.
struct DataLayout {
    LayoutField** fields;  // 00
    uint32_t capacity;     // 08
    char unk0C[4];
    uint32_t count;        // 10
    char unk14[4];
    uint32_t size;         // 18
};

// src: reasoned name. An object whose data block at +0x18 is described by a layout.
struct LayoutData18 {
    char unk00[0x18];
    char block[1];  // 18
};

DataLayout* BSTSingletonImplicit_QInstance();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData18* CombatStaticBlackboard_ctor(LayoutData18* object)
{
    DataLayout* layout = BSTSingletonImplicit_QInstance();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace f4m_1410dd7c0

// @f4 0x142abc7f0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142abc800 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void destroy_HandleEntries();
void atexit_f(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry DAT_1438cd038[];

void init_HandleEntries()
{
    int count = 0x1fffff;
    Entry* entry = DAT_1438cd038;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142abc800

// @f4 0x142abc820
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142abc830 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142abc830

// @f4 0x142beb930
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142beb940 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142beb940() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142beb940
