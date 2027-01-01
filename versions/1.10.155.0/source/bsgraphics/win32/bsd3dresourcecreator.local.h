#pragma once
#include <d3d11.h>
#include "bscore/bssmallblockallocator.h"
#include "bsgraphics/win32/bsd3dresourcecreator.h"

class BSNonReentrantSpinLock;
namespace BSGraphics { struct ResourceCacheAllocator; }

namespace `anonymous-namespace' {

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
    `anonymous-namespace'::StoreBlock * QParent() const;
    void SetParent(`anonymous-namespace'::StoreBlock *);
    `anonymous-namespace'::StoreBlock * QLeftChild() const;
    `anonymous-namespace'::StoreBlock * QRightChild() const;
    void SetLeftChild(`anonymous-namespace'::StoreBlock *);
    void SetRightChild(`anonymous-namespace'::StoreBlock *);
    `anonymous-namespace'::StoreBlock ** QRootPtr() const;
    void SetRootPtr(`anonymous-namespace'::StoreBlock **);
    static const unsigned __int64 uiBlackBitMaskC;
    `anonymous-namespace'::StoreBlock * pLeft;  // 0x0
    `anonymous-namespace'::StoreBlock * pRight;  // 0x8
    `anonymous-namespace'::StoreBlock ** ppRoot;  // 0x10
    unsigned __int64 uiParentAndBlack;  // 0x18
};

struct StoreBlock {
    `anonymous-namespace'::RBTNode Addr;  // 0x0
    `anonymous-namespace'::RBTNode Free;  // 0x20
    `anonymous-namespace'::StoreBlock * pLeft;  // 0x40
    `anonymous-namespace'::StoreBlock * pRight;  // 0x48
    unsigned int Address;  // 0x50
    unsigned int Size;  // 0x54
};

template <class T>
struct TAccess {
    static bool IsBlack(const `anonymous-namespace'::StoreBlock *);
    static bool IsRed(const `anonymous-namespace'::StoreBlock *);
    static void SetBlack(`anonymous-namespace'::StoreBlock *, bool);
    static void SetRed(`anonymous-namespace'::StoreBlock *, bool);
    static `anonymous-namespace'::StoreBlock * QParent(const `anonymous-namespace'::StoreBlock *);
    static void SetParent(`anonymous-namespace'::StoreBlock *, `anonymous-namespace'::StoreBlock *);
    static `anonymous-namespace'::StoreBlock * QLeftChild(const `anonymous-namespace'::StoreBlock *);
    static void SetLeftChild(`anonymous-namespace'::StoreBlock *, `anonymous-namespace'::StoreBlock *);
    static `anonymous-namespace'::StoreBlock * QRightChild(const `anonymous-namespace'::StoreBlock *);
    static void SetRightChild(`anonymous-namespace'::StoreBlock *, `anonymous-namespace'::StoreBlock *);
    static `anonymous-namespace'::StoreBlock ** QRootPtr(const `anonymous-namespace'::StoreBlock *);
    static void SetRootPtr(`anonymous-namespace'::StoreBlock *, `anonymous-namespace'::StoreBlock **);
};

struct AddrAccessNode {
    static `anonymous-namespace'::RBTNode & QNode(`anonymous-namespace'::StoreBlock *);
    static const `anonymous-namespace'::RBTNode & QNode(const `anonymous-namespace'::StoreBlock *);
};

struct AddrAccess : public `anonymous-namespace'::TAccess<AddrAccessNode> {
    static unsigned int QKey(const `anonymous-namespace'::StoreBlock *);
    static unsigned int QMaxKeyValue();
};

struct FreeAccessNode {
    static `anonymous-namespace'::RBTNode & QNode(`anonymous-namespace'::StoreBlock *);
    static const `anonymous-namespace'::RBTNode & QNode(const `anonymous-namespace'::StoreBlock *);
};

struct FreeAccess : public `anonymous-namespace'::TAccess<FreeAccessNode> {
    static unsigned int QKey(const `anonymous-namespace'::StoreBlock *);
    static unsigned int QMaxKeyValue();
};

class StoreBlockAlloc {
public:
    typedef BSSmallBlockAllocatorUtil::TLockingUserPool<88, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock> StoreBlockAllocType;
    StoreBlockAlloc();
    `anonymous-namespace'::StoreBlock * Allocate();
    void Deallocate(`anonymous-namespace'::StoreBlock *);
private:
    BSSmallBlockAllocatorUtil::TLockingUserPool<88, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock> Alloc;  // 0x0
};

}  // namespace `anonymous-namespace'

struct DeferredRequestQueue {
    BSD3DResourceCreator::Request * pdeferredRequestHead;  // 0x0
    BSD3DResourceCreator::Request ** ppdeferredRequestTail;  // 0x8
};
