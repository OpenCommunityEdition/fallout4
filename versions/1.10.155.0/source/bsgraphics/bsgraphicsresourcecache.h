#pragma once
#include <new>
#include "bscore/bsassert.h"
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bssmallblockallocator.h"
#include "bscore/memorymanager.h"

#undef BS_FILE
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSGraphics\\BSGraphicsResourceCache.h"

namespace BSGraphics {

struct ResourceCacheAllocator {
    static void *Allocate(unsigned __int64 aiSize) { return ourMalloc(aiSize); }
    static void Deallocate(void *apPtr) { MemoryManager::Instance().Deallocate(apPtr); }
};

// Memory for the resources of a class, which any thread may take and give back.
template <class T>
class ResourceCache {
    typedef BSSmallBlockAllocatorUtil::TLockingUserPool<sizeof(T), ResourceCacheAllocator, BSNonReentrantSpinLock> AllocType;

public:
    ResourceCache() : pAlloc(nullptr) {}

    void Init(unsigned int auiSize) {
        if (!pAlloc)
            pAlloc = new (cAllocInstanceBuffer) AllocType(MemoryManager::Instance().QSmallBlockAllocator(), auiSize);
    }

    void Shutdown() {
        pAlloc->~AllocType();
        pAlloc = nullptr;
    }

    T *Get() const {
        BSASSERT(79, pAlloc, "Cache not initialized.");
        return new (pAlloc->Allocate()) T;
    }

    void Free(T *apObject) const {
        BSASSERT(85, pAlloc, "Cache not initialized.");
        pAlloc->Deallocate(apObject);
    }

protected:
    char cAllocInstanceBuffer[sizeof(AllocType)];
    AllocType *pAlloc;
};

}  // namespace BSGraphics
