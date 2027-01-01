#include "bscore/imemorystore.h"
#ifdef BETAVERSION
#include "bscore/imemorytracker.h"
#include "bscore/memorydefs.h"
#endif

IMemoryStoreBase::IMemoryStoreBase() {}

IMemoryStoreBase::~IMemoryStoreBase() {}

IMemoryStore::IMemoryStore() {}

IMemoryStore::~IMemoryStore() {}

void *IMemoryStore::TryAllocateImpl(unsigned __int64 auiSize, unsigned int auiAlignment) {
    return 0;
}

#ifdef BETAVERSION
IMemoryStoreBase::IBlockWalker::~IBlockWalker() {}

void IMemoryStoreBase::WalkBlocks(IMemoryStoreBase::IBlockWalker &arIBlockWalker) {}

void IMemoryStoreBase::SetBlockAllocContext(const void *apBuffer, MEM_CONTEXT aeMEM_CONTEXT) {}

bool IMemoryStoreBase::GetBlockAllocContext(const void *apBuffer, MEM_CONTEXT &arMEM_CONTEXT) const {
    arMEM_CONTEXT = MC_CORE_UNKNOWN;
    return false;
}

void IMemoryStoreBase::SetBlockFreeContext(void *apBuffer, MEM_CONTEXT aeMEM_CONTEXT) {}

void IMemoryStoreBase::SetBlockAllocCheckPoint(const void *apBuffer, unsigned int auiValue) {}

unsigned int IMemoryStoreBase::GetBlockAllocCheckPoint(const void *apBuffer) const {
    return 0;
}

void IMemoryStoreBase::SetBlockFreeCheckPoint(void *apBuffer, unsigned int auiValue) {}

void IMemoryStoreBase::SetBlockAllocStackTrace(const void *apBuffer, unsigned int auiValue) {}

unsigned int IMemoryStoreBase::GetBlockAllocStackTrace(const void *apBuffer) const {
    return 0;
}

void IMemoryStoreBase::SetBlockFreeStackTrace(void *apBuffer, unsigned int auiValue) {}

IMemoryTracker::~IMemoryTracker() {}
#endif
