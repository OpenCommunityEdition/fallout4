#include "f4_common.h"
#include <cstdint>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"


// 1.10.163: 0x1416a9a50
namespace f4m_1416a9a50 {
extern unsigned DAT_1467347b4;                     // _tls_index
extern "C" __declspec(thread) int DAT_146a8c9c0;   // thread-local load marker

extern "C" void FUN_1400244d0(BSSpinLock* apLock, const void* apName);   // BSSpinLock::Lock  // src: PDB 1.10.155
extern "C" bool FUN_1416216e0(void* apGraph, const void* apEvent, void* apUnused); // BShkbAnimationGraph::ReceiveRequestImpl  // src: PDB 1.10.155

struct SendEventData {
    uint8_t pad0[0x18];
    void* spAnimGraph;
};

struct SendEventFunctor {
    SendEventData* arSendEvent;
    bool* bSent;
};

struct GraphArray {
    uint32_t flags;      // 0x00
    uint32_t pad;        // 0x04
    union {
        void** pExternal;   // 0x08
        void* internal[1];  // 0x08
    } buffer;
    uint32_t size;       // 0x10
};

struct BSAnimationGraphManager {       // src: PDB 1.10.155
    uint8_t pad0[0x40];
    GraphArray spGraphA;               // 0x40
    uint8_t pad1[0x70];                // 0x58 .. 0xc8
    BSSpinLock slUpdateLock;           // 0xc8
    BSSpinLock slDependentManagerLock; // 0xd0
    uint32_t uiActiveGraph;            // 0xd8
};

// Saves the thread-local marker on entry.
struct MarkerGuard {
    int saved;
    MarkerGuard() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x73; }
};

// Holds the manager's update lock.
struct LockHolder {
    BSSpinLock* lock;
    LockHolder(BSAnimationGraphManager* manager) : lock(&manager->slUpdateLock) {}
};

// Visits the active graph under the manager's update lock.
// BSAnimationGraphManager::VisitActiveGraph<SendEventForLoadedIdles lambda>  // src: PDB 1.10.155
void FUN_1416a9a50(BSAnimationGraphManager* apManager, const SendEventFunctor* apFunctor)
{
    MarkerGuard guard;
    LockHolder holder(apManager);
    FUN_1400244d0(holder.lock, nullptr);

    uint32_t uiActiveGraph = apManager->uiActiveGraph;
    if (uiActiveGraph < apManager->spGraphA.size)
    {
        void** graphs = (apManager->spGraphA.flags & 0x80000000u)
            ? (void**)((uint8_t*)apManager + 0x48)
            : apManager->spGraphA.buffer.pExternal;
        void* pGraph = apFunctor->arSendEvent->spAnimGraph;
        if (graphs[uiActiveGraph] == pGraph)
            *apFunctor->bSent = FUN_1416216e0(pGraph, apFunctor->arSendEvent, nullptr);
    }

    if (holder.lock != nullptr)
    {
        unsigned int uiLockCount = holder.lock->lockCount;
        unsigned int uiDecremented = uiLockCount - 1;
        if (uiDecremented == 0)
        {
            holder.lock->owningThread = uiDecremented;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&holder.lock->lockCount, uiDecremented, uiLockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&holder.lock->lockCount);
        }
    }

    DAT_146a8c9c0 = guard.saved;
}
}   // namespace f4m_1416a9a50
