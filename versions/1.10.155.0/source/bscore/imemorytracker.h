#pragma once
#include "bscore/memorydefs.h"

class IMemoryStoreBase;

class IMemoryTracker {
public:
    virtual ~IMemoryTracker();
    virtual void OnAllocate(IMemoryStoreBase *, void *, unsigned __int64, MEM_CATEGORY) = 0;
    virtual void OnDeallocate(IMemoryStoreBase *, void *, unsigned __int64, MEM_CATEGORY) = 0;
    virtual void OnCommit(IMemoryStoreBase *, void *, unsigned __int64) = 0;
    virtual void OnDecommit(IMemoryStoreBase *, void *, unsigned __int64) = 0;
    virtual bool IsBeingWatched(char *, unsigned int) = 0;
    virtual void AddWatchedAddress(char *, unsigned int) = 0;
    virtual void RemoveWatchedAddress(char *) = 0;
};
