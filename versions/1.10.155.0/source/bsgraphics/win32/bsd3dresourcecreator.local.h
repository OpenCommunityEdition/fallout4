#pragma once
#include <d3d11.h>
#include "bscore/bssmallblockallocator.h"
#include "bsgraphics/win32/bsd3dresourcecreator.h"

class BSNonReentrantSpinLock;
namespace BSGraphics { struct ResourceCacheAllocator; }

namespace {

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
    static const unsigned __int64 uiBlackBitMaskC;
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
