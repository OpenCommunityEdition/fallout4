#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <windows.h>
#include <stdint.h>

// @f4 0x1408348d0
// BSLookAtModifierInterface::BSLookAtModifierInterface   bslookatmodifierinterface.cpp:179
namespace f4m_1408348e0 {
extern "C" void BSILookAtModifierSingleton_ctor(void* self);
extern "C" void* DAT_142d074f8;
extern "C" void* DAT_145a590b0;

struct BSLookAtModifierInterface_1408348e0 {
    void* vtable;
    uint64_t unk08;
};

extern "C" BSLookAtModifierInterface_1408348e0* BSLookAtModifierInterface_ctor(BSLookAtModifierInterface_1408348e0* self)
{
    BSILookAtModifierSingleton_ctor(self);
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 8;
    if (p != nullptr) {
        DAT_145a590b0 = p - 8;
    } else {
        DAT_145a590b0 = nullptr;
    }
    self->vtable = &DAT_142d074f8;
    return self;
}
}   // namespace f4m_1408348e0

// @f4 0x140834950
// BSLookAtModifierInterface::GetTargetInfoImpl   bslookatmodifierinterface.cpp:194
namespace f4m_140834960 {
extern "C" bool Actor_GetLookAt(void* self);
extern "C" float* Actor_GetLookAtLocation(void* self);

struct Cls_140834960_b {
    void* unk00;
    void* unk08;
};

struct Cls_140834960_c {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
    uint8_t unk1b[0x300 - 0x1b];
    void* unk300;
    uint8_t unk308[0x380 - 0x308];
    void* unk380;
};

extern "C" void BSLookAtModifierInterface_GetTargetInfoImpl(Cls_140834960_c* self, Cls_140834960_b* b, uint8_t* outFlag, float* outVec)
{
    *outFlag = 0;
    void* rax = b->unk08;
    if (rax == nullptr) {
        rax = b->unk00;
        rax = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x80);
        if (rax == nullptr) {
            return;
        }
    }
    void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x30);
    if (rbx == nullptr) {
        return;
    }
    rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x380);
    if (rbx == nullptr) {
        return;
    }
    Cls_140834960_c* c = static_cast<Cls_140834960_c*>(rbx);
    if (c->unk1a != 0x41) {
        return;
    }
    if (c->unk300 == nullptr) {
        return;
    }
    bool r = Actor_GetLookAt(c);
    *outFlag = r;
    float* v = Actor_GetLookAtLocation(c);
    float x = v[0];
    float y = v[1];
    float z = v[2];
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(outVec) + 0xc) = 0;
    outVec[0] = x;
    outVec[1] = y;
    outVec[2] = z;
}
}   // namespace f4m_140834960

// @f4 0x142a6e2f0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a6e300 {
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
}   // namespace f4m_142a6e300

// @f4 0x142a6e320
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a6e330 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a6e330

// @f4 0x142bc3600
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc3610 {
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
void DestroyNiPtrArray_142bc3610() {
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
}   // namespace f4m_142bc3610
