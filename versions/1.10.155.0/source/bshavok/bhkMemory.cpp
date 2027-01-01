#include <windows.h>
#include "bscore/bsspinlock.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavok/bhkmemory.h"
#include "bshavok/bhkmemory.local.h"
#include "bshavok/bhkthreadmemorysource.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/system/io/ostream/hkostream.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/memory/system/hkmemorysystem.h"

namespace { extern unsigned int uibhkSystemMainThreadInitCalled; }

BSSpinLock bhkThreadMemoryRouter::LockS;

namespace {

BSFixedString AllocNameC("bhkMemorySystem");

bhkLifoAllocator::bhkLifoAllocator() {}

bhkLifoAllocator::~bhkLifoAllocator() {}

void *bhkLifoAllocator::blockAlloc(int ainBytes) {
    return MemoryManager::Instance().GetThreadScrapHeap()->Allocate(ainBytes, 16);
}

void bhkLifoAllocator::blockFree(void *apBuffer, int aiValue) {
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(apBuffer);
}

void bhkLifoAllocator::getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &arMemoryStatistics) const {}

int bhkLifoAllocator::getAllocatedSize(const void *apBuffer, int aiValue) const {
    return MemoryManager::Instance().GetThreadScrapHeap()->Size(apBuffer);
}

}  // namespace

void bhkThreadMemoryRouter::WaitMainInit() {
    while (uibhkSystemMainThreadInitCalled == 0)
        Sleep(1);
}

void bhkThreadMemoryRouter::SetMainInit() {
    uibhkSystemMainThreadInitCalled = 1;
}

bhkThreadMemoryRouter::bhkThreadMemoryRouter(const BSFixedString &arName, unsigned int auiStackSize, bool abPostponeInit,
                                             hkMemorySystem::FlagBits aeMemFlags) : eMemFlags(aeMemFlags), Name(arName),
                                             uiStackSize(auiStackSize), iThreadID(0), bInit(false) {
    if (!abPostponeInit)
        Init();
}

void *bhkMemoryAllocator::bufAlloc(int &aiReqNumInOut) {
    void *p = MemoryManager::Instance().AllocateAligned(aiReqNumInOut, 16);
    aiReqNumInOut = static_cast<unsigned int>(MemoryManager::Instance().Size(p));
    return p;
}

void bhkMemoryAllocator::blockAllocBatch(void **apPtrsOut, int aiNumPtrs, int aiBlockSize) {
    if (!aiNumPtrs)
        return;
    int n = aiNumPtrs;
    __int64 sz = aiBlockSize;
    do {
        --n;
        void *pData = MemoryManager::Instance().AllocateAligned(sz, 16);
        *apPtrsOut = pData;
        ++apPtrsOut;
    } while (n);
}

void *bhkMemoryAllocator::blockAlloc(int ainBytes) {
    return MemoryManager::Instance().AllocateAligned(ainBytes, 16);
}

void bhkMemoryAllocator::blockFree(void *apPtr, int) {
    MemoryManager::Instance().DeallocateAligned(apPtr);
}

void bhkMemoryAllocator::getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &arMemoryStatistics) const {}

int bhkMemoryAllocator::getAllocatedSize(const void *apBuffer, int aiValue) const {
    return MemoryManager::Instance().Size(apBuffer);
}

bhkMemorySystem::bhkMemorySystem() : ThreadMemorySource(0x20000000), FrameInfoData(0) {}

hkResult bhkMemorySystem::walkMemory(void (*apValue)(void *, unsigned __int64, bool, int, void *), void *apBuffer) {
    return hkResult(HK_FAILURE);
}

void bhkMemorySystem::printStatistics(hkOstream &arOstream) const {}

void bhkMemorySystem::getMemoryStatistics(hkMemorySystem::MemoryStatistics &arMemoryStatistics) {}

hkMemoryAllocator *bhkMemorySystem::getUncachedLockedHeapAllocator() {
    return &ThreadMemorySource;
}

bool bhkMemorySystem::solverCanAllocSingleBlock(int aiNumBytes) {
    return SolverAllocator.canAllocSingleBlock(aiNumBytes);
}

bool bhkMemorySystem::heapCanAllocTotal(int aiValue) {
    return true;
}

void bhkMemorySystem::garbageCollectShared() {
    ThreadMemorySource.AttemptMergeAndDecommit();
}
