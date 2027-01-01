#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <cstdlib>
#include <cstring>
#include <new>

// @f4 0x140fa1660
// FootIKUtils::SetPositionUsingCastResults   footikutils.cpp:268
namespace f4m_140fa1670 {
struct FUN_140fa1670_Point {
    float x;
    float y;
    float z;
};

struct FUN_140fa1670_Reference {
    char unknown0[0x300];
    uint32_t flags;
};

struct FUN_140fa1670_Object {
    char unknown0[0xd8];
    float height;

    void FootIKUtils_SetPositionUsingCastResults(const FUN_140fa1670_Point* position);
};

FUN_140fa1670_Reference* Actor_GetCharController(FUN_140fa1670_Object* object);
void BGSFootIkRaycastInterfaceDB_GetCastResults(void* manager, FUN_140fa1670_Object* object, bool* result);
void TESObjectREFR_SetLocationOnReference(FUN_140fa1670_Object* object, FUN_140fa1670_Point* position);

extern void* DAT_1459d7600;

// Applies the position, replacing its height with the object's own unless the reference opts out.
void FUN_140fa1670_Object::FootIKUtils_SetPositionUsingCastResults(const FUN_140fa1670_Point* position)
{
    FUN_140fa1670_Point point;
    point.x = position->x;
    point.y = position->y;
    point.z = position->z;
    FUN_140fa1670_Reference* reference = Actor_GetCharController(this);
    bool opted = reference ? ((reference->flags >> 0x11) & 1) != 0 : false;
    if (!opted) {
        bool found = false;
        BGSFootIkRaycastInterfaceDB_GetCastResults(DAT_1459d7600, this, &found);
        if (found) {
            point.z = height;
        }
    }
    TESObjectREFR_SetLocationOnReference(this, &point);
}
}   // namespace f4m_140fa1670

// @f4 0x142ab42b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ab42c0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142ab42c0

// @f4 0x142ab42e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ab42f0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ab42f0

// @f4 0x142be8140
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be8150 {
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
void DestroyNiPtrArray_142be8150() {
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
}   // namespace f4m_142be8150
