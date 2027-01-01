#pragma once
#include "bscore/bsspinlock.h"

template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerAutoPtr;
namespace BSScript { class MemoryPage; class SimpleAllocMemoryPagePolicy; struct IMemoryPagePolicy; }

namespace BSScript {

class MemoryPage {
    MemoryPage(const BSScript::MemoryPage & auiSizeInBytes);
public:
    MemoryPage(unsigned int auiSizeInBytes);
    ~MemoryPage();
    static void * operator new(unsigned __int64 auiObjectSize, unsigned int auiPageSizeInBytes);
    static void operator delete(void * apObject);
    static void operator delete(void *, unsigned int);
    unsigned int QSize() const;
    unsigned char * QPageMemory();
    const unsigned char * QPageMemory() const;
    bool QPtrInPage(const unsigned char * apPtr) const;
private:
    BSScript::MemoryPage & operator=(const BSScript::MemoryPage &);
    unsigned int uiPageSize;  // 0x0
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
    virtual ~IMemoryPagePolicy();
    virtual unsigned int MaximumPageSize() const = 0;
    virtual unsigned int MaximumStackDepth() const = 0;
    virtual BSScript::IMemoryPagePolicy::AllocationStatus AllocatePage(unsigned int, BSScript::IMemoryPagePolicy::NewPageStrategy, BSTSmartPointer<BSScript::MemoryPage, BSTSmartPointerAutoPtr> &) = 0;
    virtual BSScript::IMemoryPagePolicy::AllocationStatus GetLargestAvailablePage(BSTSmartPointer<BSScript::MemoryPage, BSTSmartPointerAutoPtr> &) = 0;
    virtual void DisposePage(BSTSmartPointer<BSScript::MemoryPage, BSTSmartPointerAutoPtr> &) = 0;
protected:
    IMemoryPagePolicy(const BSScript::IMemoryPagePolicy &);
public:
    IMemoryPagePolicy();
protected:
    BSScript::IMemoryPagePolicy & operator=(const BSScript::IMemoryPagePolicy &);
    static bool CreatePage(unsigned int uiSizeInBytes, BSTSmartPointer<BSScript::MemoryPage, BSTSmartPointerAutoPtr> & apNewPage);
    static void PreparePageForDestruction(const BSTSmartPointer<BSScript::MemoryPage, BSTSmartPointerAutoPtr> & apPage);
};

class SimpleAllocMemoryPagePolicy : public BSScript::IMemoryPagePolicy {
    SimpleAllocMemoryPagePolicy(const BSScript::SimpleAllocMemoryPagePolicy &);
public:
    SimpleAllocMemoryPagePolicy(unsigned int aMinPageSize, unsigned int aMaxPageSize, unsigned int aMaxAllocatedMemory, unsigned int aMaxStackDepth);
    virtual ~SimpleAllocMemoryPagePolicy();
    unsigned int GetCurrentMemorySize() const;
    bool OutOfMemory() const;
    unsigned int GetMaxAdditionalAllocations() const;
    void IgnoreUpperMemoryLimit(bool abIgnoreLimit);
    unsigned int QMinPageSize() const;
    unsigned int QMaxPageSize() const;
    unsigned int QMaxAllocatedMemory() const;
    unsigned int QMaxStackDepth() const;
    virtual unsigned int MaximumPageSize() const;
    virtual unsigned int MaximumStackDepth() const;
    virtual BSScript::IMemoryPagePolicy::AllocationStatus AllocatePage(unsigned int auiSizeInBytes, BSScript::IMemoryPagePolicy::NewPageStrategy aeStrategy, BSTSmartPointer<BSScript::MemoryPage, BSTSmartPointerAutoPtr> & apNewPage);
    virtual BSScript::IMemoryPagePolicy::AllocationStatus GetLargestAvailablePage(BSTSmartPointer<BSScript::MemoryPage, BSTSmartPointerAutoPtr> & apNewPage);
    virtual void DisposePage(BSTSmartPointer<BSScript::MemoryPage, BSTSmartPointerAutoPtr> & apOldPage);
private:
    BSScript::SimpleAllocMemoryPagePolicy & operator=(const BSScript::SimpleAllocMemoryPagePolicy &);
    const unsigned int uiMinPageSizeC;  // 0x8
    const unsigned int uiMaxPageSizeC;  // 0xc
    const unsigned int uiMaxAllocatedMemoryC;  // 0x10
    const unsigned int MaxStackDepthC;  // 0x14
    bool bIgnoreMemoryLimit;  // 0x18
    bool bOutOfMemory;  // 0x19
    BSSpinLock kDataLock;  // 0x1c
    unsigned int uiCurrentMemorySize;  // 0x24
    unsigned int uiMaxAdditionalAllocations;  // 0x28
};

}  // namespace BSScript
