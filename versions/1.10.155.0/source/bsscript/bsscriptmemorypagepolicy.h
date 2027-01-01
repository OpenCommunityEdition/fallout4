#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/memorycontexttracker.h"
#include "bssystem/bstsmartpointer.h"

template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerAutoPtr;

namespace BSScript {
class MemoryPage;
class SimpleAllocMemoryPagePolicy;
struct IMemoryPagePolicy;
}

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\bsscript\\BSScriptMemoryPagePolicy.h"

namespace BSScript {

class MemoryPage {
    friend struct IMemoryPagePolicy;

    MemoryPage(const MemoryPage &auiSizeInBytes);
public:
    MemoryPage(unsigned int auiSizeInBytes) : uiPageSize(auiSizeInBytes) {
        memset(QPageMemory(), 0, uiPageSize);
    }

    ~MemoryPage() {
        BSASSERT(41, uiPageSize == 0, "Attempted to destroy a VM memory page without properly disposing of it first");
    }

    static void *operator new(unsigned __int64 auiObjectSize, unsigned int auiPageSizeInBytes) {
        return ourMalloc(auiObjectSize + auiPageSizeInBytes);
    }

    static void operator delete(void *apObject) {
        if (apObject)
            ourFree(apObject);
    }

    static void operator delete(void *, unsigned int);
    unsigned int QSize() const { return uiPageSize; }
    unsigned char *QPageMemory() { return reinterpret_cast<unsigned char *>(this + 1); }
    const unsigned char *QPageMemory() const { return reinterpret_cast<const unsigned char *>(this + 1); }
    bool QPtrInPage(const unsigned char *apPtr) const { return apPtr >= QPageMemory() && apPtr < QPageMemory() + uiPageSize; }
private:
    MemoryPage &operator=(const MemoryPage &);
    unsigned int uiPageSize;
};

struct IMemoryPagePolicy {
    enum AllocationStatus {
        ALLOC_SUCCESS,
        ALLOC_FAILED,
        ALLOC_WAIT,
    };
    enum NewPageStrategy {
        STRATEGY_ALLOC_CAN_WAIT,
        STRATEGY_ALLOC_IF_NEEDED,
    };
    virtual ~IMemoryPagePolicy() {}
    virtual unsigned int MaximumPageSize() const = 0;
    virtual unsigned int MaximumStackDepth() const = 0;
    virtual AllocationStatus AllocatePage(unsigned int, NewPageStrategy, BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr> &) = 0;
    virtual AllocationStatus GetLargestAvailablePage(BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr> &) = 0;
    virtual void DisposePage(BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr> &) = 0;
protected:
    IMemoryPagePolicy(const IMemoryPagePolicy &);
public:
    IMemoryPagePolicy() {}
protected:
    IMemoryPagePolicy &operator=(const IMemoryPagePolicy &);

    static bool CreatePage(unsigned int uiSizeInBytes, BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr> &apNewPage) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 135);
        apNewPage = new (uiSizeInBytes) MemoryPage(uiSizeInBytes);
        return apNewPage != 0;
    }

    static void PreparePageForDestruction(const BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr> &apPage) {
        if (apPage)
            apPage->uiPageSize = 0;
    }
};

class SimpleAllocMemoryPagePolicy : public IMemoryPagePolicy {
    SimpleAllocMemoryPagePolicy(const SimpleAllocMemoryPagePolicy &);
public:
    SimpleAllocMemoryPagePolicy(unsigned int aMinPageSize, unsigned int aMaxPageSize, unsigned int aMaxAllocatedMemory,
                                unsigned int aMaxStackDepth);
    virtual ~SimpleAllocMemoryPagePolicy();
    unsigned int GetCurrentMemorySize() const { return uiCurrentMemorySize; }
    bool OutOfMemory() const { return bOutOfMemory; }
    unsigned int GetMaxAdditionalAllocations() const;
    void IgnoreUpperMemoryLimit(bool abIgnoreLimit) { bIgnoreMemoryLimit = abIgnoreLimit; }
    unsigned int QMinPageSize() const { return uiMinPageSizeC; }
    unsigned int QMaxPageSize() const { return uiMaxPageSizeC; }
    unsigned int QMaxAllocatedMemory() const { return uiMaxAllocatedMemoryC; }
    unsigned int QMaxStackDepth() const { return MaxStackDepthC; }
    virtual unsigned int MaximumPageSize() const;
    virtual unsigned int MaximumStackDepth() const;
    virtual IMemoryPagePolicy::AllocationStatus AllocatePage(unsigned int auiSizeInBytes, IMemoryPagePolicy::NewPageStrategy aeStrategy,
                                                             BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr> &apNewPage);
    virtual IMemoryPagePolicy::AllocationStatus GetLargestAvailablePage(BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr> &apNewPage);
    virtual void DisposePage(BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr> &apOldPage);
private:
    SimpleAllocMemoryPagePolicy &operator=(const SimpleAllocMemoryPagePolicy &);
    const unsigned int uiMinPageSizeC;
    const unsigned int uiMaxPageSizeC;
    const unsigned int uiMaxAllocatedMemoryC;
    const unsigned int MaxStackDepthC;
    bool bIgnoreMemoryLimit;
    bool bOutOfMemory;
    BSSpinLock kDataLock;
    unsigned int uiCurrentMemorySize;
    unsigned int uiMaxAdditionalAllocations;
};

}  // namespace BSScript
