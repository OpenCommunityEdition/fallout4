#pragma once
#ifndef D3D11_IGNORE_SDK_LAYERS
#define D3D11_IGNORE_SDK_LAYERS // only the debug layer; the compiler stops in it under wibo
#endif
#include <d3d11.h>
#include "bscore/bssmallblockallocator.h"
#include "bsgraphics/win32/bsd3dresourcecreator.h"

class BSNonReentrantSpinLock;
template <class T, class U, class V> class BSTIntrusiveRBTree;
namespace BSGraphics { struct ResourceCacheAllocator; }

namespace {

struct StoreBlock;

class DeviceProxy {
public:
    DeviceProxy();
    ~DeviceProxy();
    void SetDevice();
    ID3D11Device * operator->() const;
private:
    ID3D11Device * pDevice;  // 0x0
};

struct RBTNode {
    bool IsBlack() const;
    bool IsRed() const;
    void SetBlack(bool);
    void SetRed(bool);
    StoreBlock * QParent() const;
    void SetParent(StoreBlock *);
    StoreBlock * QLeftChild() const;
    StoreBlock * QRightChild() const;
    void SetLeftChild(StoreBlock *);
    void SetRightChild(StoreBlock *);
    StoreBlock ** QRootPtr() const;
    void SetRootPtr(StoreBlock **);
    static const unsigned __int64 uiBlackBitMaskC = 1;
    StoreBlock * pLeft;  // 0x0
    StoreBlock * pRight;  // 0x8
    StoreBlock ** ppRoot;  // 0x10
    unsigned __int64 uiParentAndBlack;  // 0x18
};

struct StoreBlock {
    RBTNode Addr;  // 0x0
    RBTNode Free;  // 0x20
    StoreBlock * pLeft;  // 0x40
    StoreBlock * pRight;  // 0x48
    unsigned int Address;  // 0x50
    unsigned int Size;  // 0x54
};

template <class T>
struct TAccess {
    static bool IsBlack(const StoreBlock *);
    static bool IsRed(const StoreBlock *);
    static void SetBlack(StoreBlock *, bool);
    static void SetRed(StoreBlock *, bool);
    static StoreBlock * QParent(const StoreBlock *);
    static void SetParent(StoreBlock *, StoreBlock *);
    static StoreBlock * QLeftChild(const StoreBlock *);
    static void SetLeftChild(StoreBlock *, StoreBlock *);
    static StoreBlock * QRightChild(const StoreBlock *);
    static void SetRightChild(StoreBlock *, StoreBlock *);
    static StoreBlock ** QRootPtr(const StoreBlock *);
    static void SetRootPtr(StoreBlock *, StoreBlock **);
};

struct AddrAccessNode {
    static RBTNode & QNode(StoreBlock *);
    static const RBTNode & QNode(const StoreBlock *);
};

struct AddrAccess : public TAccess<AddrAccessNode> {
    static unsigned int QKey(const StoreBlock *);
    static unsigned int QMaxKeyValue();
};

struct FreeAccessNode {
    static RBTNode & QNode(StoreBlock *);
    static const RBTNode & QNode(const StoreBlock *);
};

struct FreeAccess : public TAccess<FreeAccessNode> {
    static unsigned int QKey(const StoreBlock *);
    static unsigned int QMaxKeyValue();
};

class StoreBlockAlloc {
public:
    typedef BSSmallBlockAllocatorUtil::TLockingUserPool<88, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock> StoreBlockAllocType;
    StoreBlockAlloc();
    StoreBlock * Allocate();
    void Deallocate(StoreBlock *);
private:
    BSSmallBlockAllocatorUtil::TLockingUserPool<88, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock> Alloc;  // 0x0
};

}  // namespace

struct DeferredRequestQueue {
    BSD3DResourceCreator::Request * pdeferredRequestHead;  // 0x0
    BSD3DResourceCreator::Request ** ppdeferredRequestTail;  // 0x8
};

class BSD3DResourceCreator::BufferAllocator {
public:
    class D3DBufferHeap {
    public:
        typedef BSTIntrusiveRBTree<StoreBlock, unsigned int, AddrAccess> AddrTree;
        typedef BSTIntrusiveRBTree<StoreBlock, unsigned int, FreeAccess> FreeTree;
    private:
        StoreBlock * NewStoreBlock() const;
        void DeleteStoreBlock(StoreBlock * apBlock);
        void InsertActiveStoreBlock(StoreBlock * apBlock);
        void DeleteActiveStoreBlock(StoreBlock * apBlock);
        void InsertFreeBlock(StoreBlock * apBlock);
        void RemoveFreeBlock(StoreBlock * apFreeBlock);
        StoreBlock * FindAllocatedBlock(unsigned int aAddress) const;
        StoreBlock * FindBestBlock(unsigned int aAlignMask, unsigned int aAlignPadMask, unsigned int aSize);
        StoreBlock * AllocateBlock(unsigned __int64 aSize, unsigned int aAlignment);
        StoreBlock * DeallocateBlock(StoreBlock * apStoreBlock);
        D3DBufferHeap(const BSD3DResourceCreator::BufferAllocator::D3DBufferHeap &);
    public:
        D3DBufferHeap();
        ~D3DBufferHeap();
        void Init(StoreBlockAlloc * apAllocator);
        void AllocateD3DBuffer();
        bool TryAlloc(BSGraphics::Buffer * __restrict apBuffer);
        bool TryFree(BSGraphics::Buffer * __restrict apBuffer);
    private:
        BSD3DResourceCreator::BufferAllocator::D3DBufferHeap & operator=(const BSD3DResourceCreator::BufferAllocator::D3DBufferHeap &);
        static const unsigned int SmallBlockMinSizeC = 0x100;
        static const unsigned int SmallBlockMaxSizeC = 0x1000;
        static const unsigned int SmallBlockMinAlignShiftC = 8;
        static const unsigned int SmallBlockMinAlignC = 1 << SmallBlockMinAlignShiftC;
        static const unsigned int SmallBlockListTotalC = SmallBlockMaxSizeC / SmallBlockMinSizeC;
        static const unsigned int SmallBlockPageSizeC = 0x2000;
        StoreBlock * pSmallBlockA[SmallBlockListTotalC];  // 0x0
        unsigned int SmallBlockFreeeCountA[SmallBlockListTotalC];  // 0x80
        unsigned int SmallBlockMaxFreeCountA[SmallBlockListTotalC];  // 0xc0
        StoreBlockAlloc * pStoreBlockAllocator;  // 0x100
        StoreBlock * pFreeList;  // 0x108
        StoreBlock * pActiveList;  // 0x110
        StoreBlock * pLastBlock;  // 0x118
        ID3D11Buffer * pBuffer;  // 0x120
        unsigned int TotalFree;  // 0x128
        unsigned int TotalAllocated;  // 0x12c
    };
    BufferAllocator();
    ~BufferAllocator();
    bool AllocateFor(BSGraphics::Buffer * __restrict apBuffer);
    void DeallocateFor(BSGraphics::Buffer * __restrict apBuffer);
private:
    static const unsigned int MaxHeapC = 8;
    BSD3DResourceCreator::BufferAllocator::D3DBufferHeap HeapA[MaxHeapC];  // 0x0
    StoreBlockAlloc StoreBlockAllocator;  // 0x980
    unsigned int CurrAllocHeap;  // 0x9c0
    unsigned int HeapsInUse;  // 0x9c4
};
