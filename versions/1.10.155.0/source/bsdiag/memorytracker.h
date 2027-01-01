#pragma once
#include "bscore/bstsingleton.h"
#include "bscore/imemorytracker.h"
#include "bscore/memorydefs.h"

class IMemoryStoreBase;
namespace StackTrace { class MemoryTracker; }

namespace StackTrace {

struct WatchedAddress {
    WatchedAddress() : pHead(0), pTail(0) {}
    WatchedAddress(char *apMem, unsigned int auiRange);
    char *pHead;
    char *pTail;
};

class MemoryTracker : public IMemoryTracker, public BSTSingletonSDM<StackTrace::MemoryTracker, BSTSingletonSDMOpStaticBuffer> {
public:
    MemoryTracker();
    virtual ~MemoryTracker();
    virtual void OnAllocate(IMemoryStoreBase *pStore, void *pmem, unsigned __int64 auiSize, MEM_CATEGORY aeCategory);
    virtual void OnDeallocate(IMemoryStoreBase *pStore, void *pmem, unsigned __int64 auiSize, MEM_CATEGORY aeCategory);
    virtual void OnCommit(IMemoryStoreBase *apStore, void *apAddress, unsigned __int64 auiSize);
    virtual void OnDecommit(IMemoryStoreBase *apStore, void *apAddress, unsigned __int64 auiSize);
    virtual bool IsBeingWatched(char *pAddress, unsigned int uiSize);
    virtual void AddWatchedAddress(char *pAddress, unsigned int uiRange);
    virtual void RemoveWatchedAddress(char *pAddress);
private:
    bool AddressInRange(const StackTrace::WatchedAddress *pwaIs, const StackTrace::WatchedAddress *pwaContainedIn);
public:
    static const unsigned int MAX_WATCHED_ADDRESSES;
private:
    unsigned int uiWatchedCount;
    StackTrace::WatchedAddress WatchedAddressList[20];
};

}  // namespace StackTrace
