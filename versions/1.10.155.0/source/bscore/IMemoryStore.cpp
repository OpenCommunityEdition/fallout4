#include "bscore/imemorystore.h"

IMemoryStoreBase::IMemoryStoreBase() {}

IMemoryStoreBase::~IMemoryStoreBase() {}

IMemoryStore::IMemoryStore() {}

IMemoryStore::~IMemoryStore() {}

void *IMemoryStore::TryAllocateImpl(unsigned __int64 auiSize, unsigned int auiAlignment) {
    return 0;
}
