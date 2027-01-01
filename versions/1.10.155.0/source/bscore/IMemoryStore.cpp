#include "bscore/imemorystore.h"

IMemoryStoreBase::IMemoryStoreBase() {}

IMemoryStoreBase::~IMemoryStoreBase() {}

void *IMemoryStore::TryAllocateImpl(unsigned __int64 auiSize, unsigned int auiAlignment) {
    return 0;
}
