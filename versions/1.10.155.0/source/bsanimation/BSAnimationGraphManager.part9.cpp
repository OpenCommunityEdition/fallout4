#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x141609150
// BSAnimationGraphManager::RevertManager   bsanimationgraphmanager.cpp:448
namespace f4m_141609160 {
template <class T>
class BSScrapArray {
public:
    void* allocator;
    T* data;
    uint32_t capacity;
    uint32_t size;
};

template <class K, class V>
struct BSTTuple {
    K first;
    V second;
};

struct Obj_141609160;
bool __fastcall TargetFunc(Obj_141609160* self);

class BShkbAnimationGraph {
    friend bool __fastcall TargetFunc(Obj_141609160* self);
    bool DeactivateImpl(BSScrapArray<BSTTuple<BSFixedString, BSFixedString> >* out);
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    T* ptr;
};

class BSAnimationGraphVariableCache {
public:
    void SetAnimationGraph(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& graph);
};

template <class T, uint32_t N>
struct BSTSmallArray {
    uint32_t capacity : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        T* ptr;
        uint64_t inlineBuf[N];
    };                         // 0x08
    uint32_t size;             // 0x10
    uint32_t pad14;

    T& operator[](uint32_t i) {
        T* p = local ? (T*)inlineBuf : ptr;
        return p[i];
    }
};

struct Obj_141609160 {
    uint64_t unk00[8];
    BSTSmallArray<BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>, 1> arr_40; // 0x40
    uint64_t unk58[6];
    BSAnimationGraphVariableCache cache_88; // 0x88
    uint64_t unk90[7];
    BSSpinLock lock_c8; // 0xc8
    uint64_t unkD0;
    uint32_t idx_d8;    // 0xd8
};

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

bool __fastcall TargetFunc(Obj_141609160* self) {
    bool ok = true;
    LockGuard guard(&self->lock_c8);
    for (uint32_t i = 0; i < self->arr_40.size; ++i) {
        ok = self->arr_40[i].ptr && self->arr_40[i].ptr->DeactivateImpl(0) && ok;
    }
    if (self->idx_d8 < self->arr_40.size) {
        self->cache_88.SetAnimationGraph(self->arr_40[self->idx_d8]);
    }
    return ok;
}
}   // namespace f4m_141609160
