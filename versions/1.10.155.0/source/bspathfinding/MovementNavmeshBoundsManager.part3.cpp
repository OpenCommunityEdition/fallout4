#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <cstdint>
#include "MemoryManager.h"
#include <new>
#include <string.h>

// @f4 0x142531d50
// MovementNavmeshBoundsManager::MovementNavmeshBoundsManager   movementnavmeshboundsmanager.cpp:28
namespace f4m_142531d60 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }
};


class MovementNavmeshBoundsManager;
// The one MovementNavmeshBoundsManager.  src: reasoned (.data)
extern MovementNavmeshBoundsManager* DAT_145a6bdb0;

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// Keeps the bounds of loaded navmeshes.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class MovementNavmeshBoundsManager : public BSTSingletonSDM<MovementNavmeshBoundsManager, &DAT_145a6bdb0> {
public:
    MovementNavmeshBoundsManager();

    uint32_t unknown00;
    BSReadWriteLock lock;
    BSTArray bounds;
};

// src: modding community (Buffout 4 PDB)
MovementNavmeshBoundsManager::MovementNavmeshBoundsManager()
{
}
}   // namespace f4m_142531d60

// @f4 0x142531ea0
// MovementNavmeshBoundsManager::RemoveAllPendingOperations   movementnavmeshboundsmanager.cpp:56
namespace f4m_142531eb0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Node {
    volatile long refCount;
    uint32_t unk0;
    uint8_t m_08[0x2b0];
    uint32_t m_2b8;
    uint32_t unk1;
    uint8_t m_2c0[0x20];
};

extern "C" {
    void __fastcall BSPathingLocation_dtor(void* p);
    void __fastcall BSTArray_dtor(void* p);
    void __fastcall MemoryManager_UpdateInitState(void* a, int* b);
    void __fastcall MemoryManager_Deallocate(void* a, Node* p, int c);
    extern int DAT_1438cce00;
    extern uint8_t DAT_1438cc980;
}

struct Obj {
    uint32_t unk0;
    BSSpinLock m_04;
    uint32_t unk1;
    Node** m_data;
    uint32_t m_cap;
    uint32_t unk2;
    uint32_t m_size;

    void target();
};

void Obj::target() {
    LockGuard guard(&m_04);
    for (uint32_t i = 0; i < m_size; ++i) {
        m_data[i]->m_2b8 = 1;
    }
    Node** cur = m_data;
    if (cur) {
        uint32_t n = m_size;
        if (n) {
            uint64_t count = n;
            do {
                Node* p = *cur;
                if (p && _InterlockedDecrement(&p->refCount) == 0) {
                    BSPathingLocation_dtor(p->m_2c0);
                    BSTArray_dtor(p->m_08);
                    if (DAT_1438cce00 != 2) {
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    }
                    MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
                }
                ++cur;
            } while (--count);
        }
        m_size = 0;
    }
}
}   // namespace f4m_142531eb0
