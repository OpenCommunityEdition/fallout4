#pragma once
#include "bscore/bstsingleton.h"
#include "bscore/imemorytracker.h"
#include "bscore/memorydefs.h"

class IMemoryStoreBase;
class NullMemoryTracker;

class NullMemoryTracker : public IMemoryTracker, public BSTSingletonExplicit<NullMemoryTracker> {
public:
    NullMemoryTracker();
    virtual ~NullMemoryTracker();
    virtual void OnAllocate(IMemoryStoreBase *, void *, unsigned __int64, MEM_CATEGORY);
    virtual void OnDeallocate(IMemoryStoreBase *, void *, unsigned __int64, MEM_CATEGORY);
    virtual void OnCommit(IMemoryStoreBase *, void *, unsigned __int64);
    virtual void OnDecommit(IMemoryStoreBase *, void *, unsigned __int64);
    bool QIsBeingDestroyed() const { return bIsBeingDestroyed; }
    virtual bool IsBeingWatched(char *, unsigned int);
    virtual void AddWatchedAddress(char *, unsigned int);
    virtual void RemoveWatchedAddress(char *);
private:
    bool bIsBeingDestroyed;
};
