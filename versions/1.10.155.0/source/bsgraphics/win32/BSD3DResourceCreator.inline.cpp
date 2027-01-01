// The inline functions and templates of headers that the original's compiler wrote out for BSD3DResourceCreator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) CD3D11_BUFFER_DESC;
namespace BSGraphics { struct __declspec(dllexport) ImmutableConstantBuffer; }
namespace BSGraphics { class __declspec(dllexport) StructuredBuffer; }

#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bssmallblockallocator.h"
#include "bscore/bstlocklessqueue.h"
#include "bsgraphics/bsgraphicsresourcecache.h"
#include "bsgraphics/win32/bsd3dresourcecreator.h"
#include "bsgraphics/win32/bsd3dresourcecreator.local.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSSwap<StoreBlock *>(StoreBlock *&, StoreBlock *&);
template BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSD3DResourceCreator::Request, 8192, 1>, BSD3DResourceCreator::Request, 4096, 1>::ObjQueueBase();
template BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSD3DResourceCreator::ResourceToEscalatePriority, 64, 1>, BSD3DResourceCreator::ResourceToEscalatePriority, 32, 1>::ObjQueueBase();
template BSTLocklessQueue::PtrMultiProdCons<BSD3DResourceCreator::Request, 8192, 1>::PtrMultiProdCons();
template BSTLocklessQueue::PtrMultiProdCons<BSD3DResourceCreator::ResourceToEscalatePriority, 64, 1>::PtrMultiProdCons();
template BSTLocklessQueue::PtrSingleProdCons<BSGraphics::DeferredTextureCopyInfo, 32768>::PtrSingleProdCons();
template BSGraphics::ResourceCache<BSGraphics::DeferredTextureCopyInfo>::ResourceCache();
template BSGraphics::ResourceCache<BSGraphics::ImmutableConstantBuffer>::ResourceCache();
template BSGraphics::ResourceCache<BSGraphics::Buffer>::ResourceCache();
template BSGraphics::ResourceCache<BSGraphics::StructuredBuffer>::ResourceCache();
template BSGraphics::ResourceCache<BSGraphics::Texture>::ResourceCache();
template BSSmallBlockAllocatorUtil::TLockingUserPool<64, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::TLockingUserPool(BSSmallBlockAllocator *, unsigned int);
template BSSmallBlockAllocatorUtil::TLockingUserPool<80, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::TLockingUserPool(BSSmallBlockAllocator *, unsigned int);
template BSSmallBlockAllocatorUtil::TLockingUserPool<88, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::TLockingUserPool(BSSmallBlockAllocator *, unsigned int);
template BSSmallBlockAllocatorUtil::TLockingUserPool<64, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::~TLockingUserPool();
template BSSmallBlockAllocatorUtil::TLockingUserPool<80, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::~TLockingUserPool();
template BSSmallBlockAllocatorUtil::TLockingUserPool<88, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::~TLockingUserPool();
template void BSTLocklessQueue::PtrMultiProdCons<BSD3DResourceCreator::Request, 8192, 1>::Add(BSD3DResourceCreator::Request *);
template void BSTLocklessQueue::PtrMultiProdCons<BSD3DResourceCreator::ResourceToEscalatePriority, 64, 1>::Add(BSD3DResourceCreator::ResourceToEscalatePriority *);
template void BSTLocklessQueue::PtrSingleProdCons<BSGraphics::DeferredTextureCopyInfo, 32768>::Add(BSGraphics::DeferredTextureCopyInfo *);
template BSD3DResourceCreator::Request * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSD3DResourceCreator::Request, 8192, 1>, BSD3DResourceCreator::Request, 4096, 1>::AllocObject();
template BSD3DResourceCreator::ResourceToEscalatePriority * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSD3DResourceCreator::ResourceToEscalatePriority, 64, 1>, BSD3DResourceCreator::ResourceToEscalatePriority, 32, 1>::AllocObject();
template void * BSSmallBlockAllocatorUtil::TLockingUserPool<80, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Allocate();
template void * BSSmallBlockAllocatorUtil::TLockingUserPool<88, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Allocate();
template void BSTLocklessQueue::PtrMultiProdCons<BSD3DResourceCreator::Request, 8192, 1>::Clear();
template void BSTLocklessQueue::PtrMultiProdCons<BSD3DResourceCreator::ResourceToEscalatePriority, 64, 1>::Clear();
template void BSTLocklessQueue::PtrSingleProdCons<BSGraphics::DeferredTextureCopyInfo, 32768>::Clear();
template BSD3DResourceCreator::Request * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSD3DResourceCreator::Request, 8192, 1>, BSD3DResourceCreator::Request, 4096, 1>::Consume();
template BSD3DResourceCreator::ResourceToEscalatePriority * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSD3DResourceCreator::ResourceToEscalatePriority, 64, 1>, BSD3DResourceCreator::ResourceToEscalatePriority, 32, 1>::Consume();
template void BSSmallBlockAllocatorUtil::TLockingUserPool<64, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Deallocate(void *);
template void BSSmallBlockAllocatorUtil::TLockingUserPool<80, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Deallocate(void *);
template void BSSmallBlockAllocatorUtil::TLockingUserPool<88, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Deallocate(void *);
template void BSGraphics::ResourceCache<BSGraphics::DeferredTextureCopyInfo>::Free(BSGraphics::DeferredTextureCopyInfo *) const;
template void BSGraphics::ResourceCache<BSGraphics::ImmutableConstantBuffer>::Free(BSGraphics::ImmutableConstantBuffer *) const;
template void BSGraphics::ResourceCache<BSGraphics::Buffer>::Free(BSGraphics::Buffer *) const;
template void BSGraphics::ResourceCache<BSGraphics::StructuredBuffer>::Free(BSGraphics::StructuredBuffer *) const;
template void BSGraphics::ResourceCache<BSGraphics::Texture>::Free(BSGraphics::Texture *) const;
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSD3DResourceCreator::Request, 8192, 1>, BSD3DResourceCreator::Request, 4096, 1>::FreeObject(BSD3DResourceCreator::Request *);
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSD3DResourceCreator::ResourceToEscalatePriority, 64, 1>, BSD3DResourceCreator::ResourceToEscalatePriority, 32, 1>::FreeObject(BSD3DResourceCreator::ResourceToEscalatePriority *);
template BSGraphics::DeferredTextureCopyInfo * BSGraphics::ResourceCache<BSGraphics::DeferredTextureCopyInfo>::Get() const;
template BSGraphics::ImmutableConstantBuffer * BSGraphics::ResourceCache<BSGraphics::ImmutableConstantBuffer>::Get() const;
template BSGraphics::Buffer * BSGraphics::ResourceCache<BSGraphics::Buffer>::Get() const;
template BSGraphics::StructuredBuffer * BSGraphics::ResourceCache<BSGraphics::StructuredBuffer>::Get() const;
template void BSGraphics::ResourceCache<BSGraphics::DeferredTextureCopyInfo>::Init(unsigned int);
template void BSGraphics::ResourceCache<BSGraphics::ImmutableConstantBuffer>::Init(unsigned int);
template void BSGraphics::ResourceCache<BSGraphics::Buffer>::Init(unsigned int);
template void BSGraphics::ResourceCache<BSGraphics::StructuredBuffer>::Init(unsigned int);
template void BSGraphics::ResourceCache<BSGraphics::Texture>::Init(unsigned int);
template BSD3DResourceCreator::Request * BSTLocklessQueue::PtrMultiProdCons<BSD3DResourceCreator::Request, 8192, 1>::Next();
template BSD3DResourceCreator::ResourceToEscalatePriority * BSTLocklessQueue::PtrMultiProdCons<BSD3DResourceCreator::ResourceToEscalatePriority, 64, 1>::Next();
template BSGraphics::DeferredTextureCopyInfo * BSTLocklessQueue::PtrSingleProdCons<BSGraphics::DeferredTextureCopyInfo, 32768>::Next();
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSD3DResourceCreator::Request, 8192, 1>, BSD3DResourceCreator::Request, 4096, 1>::Produce(BSD3DResourceCreator::Request *);
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSD3DResourceCreator::ResourceToEscalatePriority, 64, 1>, BSD3DResourceCreator::ResourceToEscalatePriority, 32, 1>::Produce(BSD3DResourceCreator::ResourceToEscalatePriority *);
template struct Emit<void (BSD3DResourceCreator::BufferCreationRequest::*)(const BSD3DResourceCreator::BufferCreationRequest &), &BSD3DResourceCreator::BufferCreationRequest::Setup>;
template struct Emit<void (BSD3DResourceCreator::StructuredBufferCreationRequest::*)(const BSD3DResourceCreator::StructuredBufferCreationRequest &), &BSD3DResourceCreator::StructuredBufferCreationRequest::Setup>;
template struct Emit<void (BSD3DResourceCreator::TextureCreationRequest::*)(const BSD3DResourceCreator::TextureCreationRequest &), &BSD3DResourceCreator::TextureCreationRequest::Setup>;
template void BSGraphics::ResourceCache<BSGraphics::DeferredTextureCopyInfo>::Shutdown();
template void BSGraphics::ResourceCache<BSGraphics::ImmutableConstantBuffer>::Shutdown();
template void BSGraphics::ResourceCache<BSGraphics::Buffer>::Shutdown();
template void BSGraphics::ResourceCache<BSGraphics::StructuredBuffer>::Shutdown();
template void BSGraphics::ResourceCache<BSGraphics::Texture>::Shutdown();
template void BSTLocklessQueue::PtrMultiProdCons<BSD3DResourceCreator::Request, 8192, 1>::Sync(BSIntToType<1>);
template void BSTLocklessQueue::PtrMultiProdCons<BSD3DResourceCreator::ResourceToEscalatePriority, 64, 1>::Sync(BSIntToType<1>);

#ifdef BETAVERSION
template void BSSmallBlockAllocatorUtil::TLockingUserPool<64, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Lock();
template void BSSmallBlockAllocatorUtil::TLockingUserPool<80, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Lock();
template void BSSmallBlockAllocatorUtil::TLockingUserPool<88, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Lock();
template void BSSmallBlockAllocatorUtil::TLockingUserPool<64, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Unlock();
template void BSSmallBlockAllocatorUtil::TLockingUserPool<80, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Unlock();
template void BSSmallBlockAllocatorUtil::TLockingUserPool<88, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Unlock();
#endif
