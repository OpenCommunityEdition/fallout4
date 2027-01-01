// The inline functions and templates of headers that the original's compiler wrote out for BSGraphicsRenderer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSGraphics { class __declspec(dllexport) Buffer; }
namespace BSGraphics { class __declspec(dllexport) DynamicLineShape; }
namespace BSGraphics { class __declspec(dllexport) DynamicTriShape; }
struct __declspec(dllexport) GFSDK_SSAO_BackgroundAO;
struct __declspec(dllexport) GFSDK_SSAO_BlurParameters;
struct __declspec(dllexport) GFSDK_SSAO_BlurSharpnessProfile;
struct __declspec(dllexport) GFSDK_SSAO_CustomBlendState_D3D11;
struct __declspec(dllexport) GFSDK_SSAO_DepthThreshold;
struct __declspec(dllexport) GFSDK_SSAO_OutputParameters;
struct __declspec(dllexport) GFSDK_SSAO_OutputParameters_D3D11;
struct __declspec(dllexport) GFSDK_SSAO_Parameters;
struct __declspec(dllexport) GFSDK_SSAO_Version;
namespace BSGraphics { class __declspec(dllexport) LineShape; }
class __declspec(dllexport) NiPoint4;
namespace BSGraphics { class __declspec(dllexport) OcclusionQuery; }
namespace DirectX { struct __declspec(dllexport) Rect; }
namespace BSGraphics { struct __declspec(dllexport) RenderTargetProperties; }
namespace BSGraphics { struct __declspec(dllexport) RendererData; }
namespace BSGraphics { struct __declspec(dllexport) RendererShadowState; }
namespace BSGraphics { struct __declspec(dllexport) RendererWindow; }
namespace DirectX { class __declspec(dllexport) ScratchImage; }
namespace BSGraphics { class __declspec(dllexport) Texture; }
namespace BSGraphics { class __declspec(dllexport) TriShape; }
namespace BSGraphics { struct __declspec(dllexport) ViewData; }
namespace BSGraphics { struct __declspec(dllexport) ResourceCacheAllocator; }
namespace BSGraphics { class __declspec(dllexport) Renderer; }
namespace BSGraphics { class __declspec(dllexport) ComputeShader; }
namespace BSGraphics { class __declspec(dllexport) DomainShader; }
namespace BSGraphics { class __declspec(dllexport) HullShader; }
namespace BSGraphics { class __declspec(dllexport) VertexShader; }
class __declspec(dllexport) BSGeometrySegmentData;
namespace BSGraphics { struct __declspec(dllexport) TextureStreamData; }
class __declspec(dllexport) BSDynamicTriShape;
class __declspec(dllexport) BSMergeInstancedTriShape;
class __declspec(dllexport) BSSubIndexTriShape;
namespace BSGraphics { class __declspec(dllexport) RenderTargetManager; }
namespace BSGraphics { struct __declspec(dllexport) TextureHeader; }
class __declspec(dllexport) BSCriticalSection;

#include <d3d11.h>
#include <windows.h>
#include "bscore/bscoretypes.h"
#include "bscore/bscriticalsection.h"
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bsscraparray.h"
#include "bscore/bssmallblockallocator.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bsthashmaputils.h"
#include "bscore/bstlocklessqueue.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsgraphics/bsgraphicsresourcecache.h"
#include "bsgraphics/bsgraphicstypes.h"
#include "bsgraphics/win32/bsd3dresourcecreator.h"
#include "bsgraphics/win32/bsgraphicsrenderer.local.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsgraphics/win32/directxtex/directxtex.h"
#include "bsmain/bsiostream.h"
#include "bsmain/bsmergeinstancedtrishape.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bssubindextrishape.h"
#include "bsmain/bstexturedb.h"
#include "bsmain/bstiostream.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "gamebryo/corelibs/nimain/bsdynamictrishape.h"
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/nipoint4.h"
#include "sdk/nvidia/include/gfsdk_ssao.h"
#ifdef BETAVERSION
#include <comdef.h>
#include <new>
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSTHashMapBase<BSTHashMapTraits<unsigned __int64, ID3D11InputLayout *, BSTDefaultScatterTable<unsigned __int64, ID3D11InputLayout *>>>::ClearEach<BSContainer::HashMapDeleter<unsigned __int64, ID3D11InputLayout *>>(BSContainer::HashMapDeleter<unsigned __int64, ID3D11InputLayout *> &, bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearEachImpl<BSContainer::HashMapDeleter<unsigned __int64, ID3D11InputLayout *>>(BSContainer::HashMapDeleter<unsigned __int64, ID3D11InputLayout *> &, bool);
template void BSContainer::ClearHashMap<BSTHashMapTraits<unsigned __int64, ID3D11InputLayout *, BSTDefaultScatterTable<unsigned __int64, ID3D11InputLayout *>>>(BSTHashMapBase<BSTHashMapTraits<unsigned __int64, ID3D11InputLayout *, BSTDefaultScatterTable<unsigned __int64, ID3D11InputLayout *>>> &, bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<ID3D11InputLayout *>(BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned __int64 const &, ID3D11InputLayout *&) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned __int64 const &, ID3D11InputLayout *const &)>(void (&)(unsigned __int64 const &, ID3D11InputLayout *const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned __int64 const &, ID3D11InputLayout *const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned __int64 const &, ID3D11InputLayout *const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSTDefaultScatterTable<unsigned __int64, ID3D11InputLayout *>::BSTDefaultScatterTable();
template BSTHashMap<unsigned __int64, ID3D11InputLayout *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, ID3D11InputLayout *, BSTDefaultScatterTable<unsigned __int64, ID3D11InputLayout *>>>::BSTHashMapBase();
template BSTObjectArena<BSGraphics::StructuredBuffer *, BSTObjectArenaHeapAlloc, 128>::BSTObjectArena();
template BSTScatterTable<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<unsigned __int64, ID3D11InputLayout *>::BSTScatterTableDefaultKVStorage(unsigned __int64 const &, ID3D11InputLayout *const &);
template BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage> *, unsigned __int64 const &, ID3D11InputLayout *const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<unsigned int, 4, 0>, unsigned int, 2, 0>::ObjQueueBase();
template BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<unsigned int, 256, 0>, unsigned int, 128, 0>::ObjQueueBase();
template BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<unsigned int, 32, 0>, unsigned int, 16, 0>::ObjQueueBase();
template BSTLocklessQueue::PtrMultiProdCons<unsigned int, 4, 0>::PtrMultiProdCons();
template BSTLocklessQueue::PtrMultiProdCons<unsigned int, 256, 0>::PtrMultiProdCons();
template BSTLocklessQueue::PtrMultiProdCons<unsigned int, 32, 0>::PtrMultiProdCons();
template BSTLocklessQueue::PtrMultiProdCons<ID3D11Query, 256, 0>::PtrMultiProdCons();
template BSTLocklessQueue::PtrMultiProdCons<BSGraphics::OcclusionQuery, 512, 0>::PtrMultiProdCons();
template BSGraphics::ResourceCache<BSGraphics::DynamicLineShape>::ResourceCache();
template BSGraphics::ResourceCache<BSGraphics::DynamicTriShape>::ResourceCache();
template BSGraphics::ResourceCache<BSGraphics::LineShape>::ResourceCache();
template BSGraphics::ResourceCache<BSGraphics::TriShape>::ResourceCache();
template BSGraphics::ResourceCache<BSGraphics::TriShapeDataAccess>::ResourceCache();
template BSSmallBlockAllocatorUtil::TLockingUserPool<32, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::TLockingUserPool(BSSmallBlockAllocator *, unsigned int);
template BSSmallBlockAllocatorUtil::TLockingUserPool<40, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::TLockingUserPool(BSSmallBlockAllocator *, unsigned int);
template BSSmallBlockAllocatorUtil::TLockingUserPool<48, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::TLockingUserPool(BSSmallBlockAllocator *, unsigned int);
template BSSmallBlockAllocatorUtil::TLockingUserPool<56, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::TLockingUserPool(BSSmallBlockAllocator *, unsigned int);
template BSTObjectArena<BSGraphics::StructuredBuffer *, BSTObjectArenaHeapAlloc, 128>::Iterator::Iterator(BSGraphics::StructuredBuffer **, BSTObjectArena<BSGraphics::StructuredBuffer *, BSTObjectArenaHeapAlloc, 128>::Page *);
template BSTObjectArena<BSGraphics::StructuredBuffer *, BSTObjectArenaHeapAlloc, 128>::Iterator::Iterator(BSTObjectArena<BSGraphics::StructuredBuffer *, BSTObjectArenaHeapAlloc, 128>::Iterator const &);
template BSTObjectArena<BSGraphics::StructuredBuffer *, BSTObjectArenaHeapAlloc, 128>::Page::Page(BSTObjectArena<BSGraphics::StructuredBuffer *, BSTObjectArenaHeapAlloc, 128>::Page **&);
template BSTDefaultScatterTable<unsigned __int64, ID3D11InputLayout *>::~BSTDefaultScatterTable();
template BSTHashMap<unsigned __int64, ID3D11InputLayout *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, ID3D11InputLayout *, BSTDefaultScatterTable<unsigned __int64, ID3D11InputLayout *>>>::~BSTHashMapBase();
template BSTObjectArena<BSGraphics::StructuredBuffer *, BSTObjectArenaHeapAlloc, 128>::~BSTObjectArena();
template BSTScatterTable<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSSmallBlockAllocatorUtil::TLockingUserPool<32, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::~TLockingUserPool();
template BSSmallBlockAllocatorUtil::TLockingUserPool<40, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::~TLockingUserPool();
template BSSmallBlockAllocatorUtil::TLockingUserPool<48, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::~TLockingUserPool();
template BSSmallBlockAllocatorUtil::TLockingUserPool<56, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::~TLockingUserPool();
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(ID3D11InputLayout *const &);
template BSTIOStream::TIStream<BSIOStreamTraits> & BSTIOStream::TIStream<BSIOStreamTraits>::operator>>(unsigned __int64 &);
template bool BSTObjectArena<BSGraphics::StructuredBuffer *, BSTObjectArenaHeapAlloc, 128>::Iterator::operator==(BSTObjectArena<BSGraphics::StructuredBuffer *, BSTObjectArenaHeapAlloc, 128>::Iterator const &) const;
template bool BSTObjectArena<BSGraphics::StructuredBuffer *, BSTObjectArenaHeapAlloc, 128>::Iterator::operator!=(BSTObjectArena<BSGraphics::StructuredBuffer *, BSTObjectArenaHeapAlloc, 128>::Iterator const &) const;
template BSGraphics::TriShape *const & BSTArray<BSGraphics::TriShape *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSGraphics::StructuredBuffer *& BSTObjectArena<BSGraphics::StructuredBuffer *, BSTObjectArenaHeapAlloc, 128>::Iterator::operator*();
template BSTObjectArena<BSGraphics::StructuredBuffer *, BSTObjectArenaHeapAlloc, 128>::Iterator & BSTObjectArena<BSGraphics::StructuredBuffer *, BSTObjectArenaHeapAlloc, 128>::Iterator::operator++();
template unsigned int BSTObjectArena<BSGraphics::StructuredBuffer *, BSTObjectArenaHeapAlloc, 128>::Add(BSGraphics::StructuredBuffer *const &);
template void BSTLocklessQueue::PtrMultiProdCons<unsigned int, 4, 0>::Add(unsigned int *);
template void BSTLocklessQueue::PtrMultiProdCons<unsigned int, 256, 0>::Add(unsigned int *);
template void BSTLocklessQueue::PtrMultiProdCons<unsigned int, 32, 0>::Add(unsigned int *);
template void BSTLocklessQueue::PtrMultiProdCons<ID3D11Query, 256, 0>::Add(ID3D11Query *);
template void BSTLocklessQueue::PtrMultiProdCons<BSGraphics::OcclusionQuery, 512, 0>::Add(BSGraphics::OcclusionQuery *);
template bool BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<unsigned int, 4, 0>, unsigned int, 2, 0>::AllocAndProduce(unsigned int const &);
template bool BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<unsigned int, 256, 0>, unsigned int, 128, 0>::AllocAndProduce(unsigned int const &);
template bool BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<unsigned int, 32, 0>, unsigned int, 16, 0>::AllocAndProduce(unsigned int const &);
template unsigned int * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<unsigned int, 4, 0>, unsigned int, 2, 0>::AllocObject();
template unsigned int * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<unsigned int, 256, 0>, unsigned int, 128, 0>::AllocObject();
template unsigned int * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<unsigned int, 32, 0>, unsigned int, 16, 0>::AllocObject();
template BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void * BSSmallBlockAllocatorUtil::TLockingUserPool<32, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Allocate();
template void * BSSmallBlockAllocatorUtil::TLockingUserPool<40, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Allocate();
template void * BSSmallBlockAllocatorUtil::TLockingUserPool<48, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Allocate();
template void * BSSmallBlockAllocatorUtil::TLockingUserPool<56, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Allocate();
template void * BSSmallBlockAllocatorUtil::TLockingUserPool<64, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Allocate();
template struct Emit<HWND__ * (*)(const char *, const char *, unsigned long, int, int, int, int, HWND__ *, HMENU__ *, HINSTANCE__ *, void *), &BSCreateWindow>;
template struct Emit<unsigned short (*)(tagWNDCLASSA *), &BSRegisterClass>;
template struct Emit<int (*)(const char *, HINSTANCE__ *), &BSUnregisterClass>;
template BSTObjectArena<BSGraphics::StructuredBuffer *, BSTObjectArenaHeapAlloc, 128>::Iterator BSTObjectArena<BSGraphics::StructuredBuffer *, BSTObjectArenaHeapAlloc, 128>::Begin() const;
template void BSTObjectArena<BSGraphics::StructuredBuffer *, BSTObjectArenaHeapAlloc, 128>::Clear(bool);
template void BSTLocklessQueue::PtrMultiProdCons<unsigned int, 4, 0>::Clear();
template void BSTLocklessQueue::PtrMultiProdCons<unsigned int, 256, 0>::Clear();
template void BSTLocklessQueue::PtrMultiProdCons<unsigned int, 32, 0>::Clear();
template void BSTLocklessQueue::PtrMultiProdCons<ID3D11Query, 256, 0>::Clear();
template void BSTLocklessQueue::PtrMultiProdCons<BSGraphics::OcclusionQuery, 512, 0>::Clear();
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage> *, unsigned __int64 const &, ID3D11InputLayout *const &);
template unsigned int * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<unsigned int, 4, 0>, unsigned int, 2, 0>::Consume();
template unsigned int * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<unsigned int, 256, 0>, unsigned int, 128, 0>::Consume();
template unsigned int * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<unsigned int, 32, 0>, unsigned int, 16, 0>::Consume();
template struct Emit<unsigned int (*)(unsigned int, unsigned int, unsigned int), &D3D11CalcSubresource>;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSSmallBlockAllocatorUtil::TLockingUserPool<32, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Deallocate(void *);
template void BSSmallBlockAllocatorUtil::TLockingUserPool<40, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Deallocate(void *);
template void BSSmallBlockAllocatorUtil::TLockingUserPool<48, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Deallocate(void *);
template void BSSmallBlockAllocatorUtil::TLockingUserPool<56, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Deallocate(void *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage> *);
template BSTObjectArena<BSGraphics::StructuredBuffer *, BSTObjectArenaHeapAlloc, 128>::Iterator BSTObjectArena<BSGraphics::StructuredBuffer *, BSTObjectArenaHeapAlloc, 128>::End() const;
template void * BSSmallBlockAllocatorUtil::ExternalAllocHelper<BSGraphics::ResourceCacheAllocator>::ExternalAlloc(BSSmallBlockAllocatorUtil::Pool &);
template void BSGraphics::ResourceCache<BSGraphics::DynamicLineShape>::Free(BSGraphics::DynamicLineShape *) const;
template void BSGraphics::ResourceCache<BSGraphics::DynamicTriShape>::Free(BSGraphics::DynamicTriShape *) const;
template void BSGraphics::ResourceCache<BSGraphics::LineShape>::Free(BSGraphics::LineShape *) const;
template void BSGraphics::ResourceCache<BSGraphics::TriShape>::Free(BSGraphics::TriShape *) const;
template void BSGraphics::ResourceCache<BSGraphics::TriShapeDataAccess>::Free(BSGraphics::TriShapeDataAccess *) const;
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<unsigned int, 4, 0>, unsigned int, 2, 0>::FreeObject(unsigned int *);
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<unsigned int, 256, 0>, unsigned int, 128, 0>::FreeObject(unsigned int *);
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<unsigned int, 32, 0>, unsigned int, 16, 0>::FreeObject(unsigned int *);
template BSGraphics::DynamicLineShape * BSGraphics::ResourceCache<BSGraphics::DynamicLineShape>::Get() const;
template BSGraphics::DynamicTriShape * BSGraphics::ResourceCache<BSGraphics::DynamicTriShape>::Get() const;
template BSGraphics::LineShape * BSGraphics::ResourceCache<BSGraphics::LineShape>::Get() const;
template BSGraphics::Texture * BSGraphics::ResourceCache<BSGraphics::Texture>::Get() const;
template BSGraphics::TriShape * BSGraphics::ResourceCache<BSGraphics::TriShape>::Get() const;
template BSGraphics::TriShapeDataAccess * BSGraphics::ResourceCache<BSGraphics::TriShapeDataAccess>::Get() const;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned __int64, ID3D11InputLayout *, BSTDefaultScatterTable<unsigned __int64, ID3D11InputLayout *>>>::GetAt(unsigned __int64 const &, ID3D11InputLayout *&) const;
template BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned __int64 const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned __int64 const &, ID3D11InputLayout *&) const;
template BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSGraphics::ResourceCache<BSGraphics::DynamicLineShape>::Init(unsigned int);
template void BSGraphics::ResourceCache<BSGraphics::DynamicTriShape>::Init(unsigned int);
template void BSGraphics::ResourceCache<BSGraphics::LineShape>::Init(unsigned int);
template void BSGraphics::ResourceCache<BSGraphics::TriShape>::Init(unsigned int);
template void BSGraphics::ResourceCache<BSGraphics::TriShapeDataAccess>::Init(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage> *);
template unsigned int * BSTLocklessQueue::PtrMultiProdCons<unsigned int, 4, 0>::Next();
template unsigned int * BSTLocklessQueue::PtrMultiProdCons<unsigned int, 256, 0>::Next();
template unsigned int * BSTLocklessQueue::PtrMultiProdCons<unsigned int, 32, 0>::Next();
template ID3D11Query * BSTLocklessQueue::PtrMultiProdCons<ID3D11Query, 256, 0>::Next();
template BSGraphics::OcclusionQuery * BSTLocklessQueue::PtrMultiProdCons<BSGraphics::OcclusionQuery, 512, 0>::Next();
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned __int64 const &, ID3D11InputLayout *const &);
template char const * BSTObjectArena<BSGraphics::StructuredBuffer *, BSTObjectArenaHeapAlloc, 128>::PageEnd(BSTObjectArena<BSGraphics::StructuredBuffer *, BSTObjectArenaHeapAlloc, 128>::Page const *);
template BSGraphics::StructuredBuffer *const * BSTObjectArena<BSGraphics::StructuredBuffer *, BSTObjectArenaHeapAlloc, 128>::PageEndT(BSTObjectArena<BSGraphics::StructuredBuffer *, BSTObjectArenaHeapAlloc, 128>::Page const *);
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<unsigned int, 4, 0>, unsigned int, 2, 0>::Produce(unsigned int *);
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<unsigned int, 256, 0>, unsigned int, 128, 0>::Produce(unsigned int *);
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<unsigned int, 32, 0>, unsigned int, 16, 0>::Produce(unsigned int *);
template bool BSTObjectArena<BSGraphics::StructuredBuffer *, BSTObjectArenaHeapAlloc, 128>::QEmpty() const;
template unsigned __int64 const & BSTScatterTableDefaultKVStorage<unsigned __int64, ID3D11InputLayout *>::QKey() const;
template unsigned __int64 const & BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTObjectArena<BSGraphics::StructuredBuffer *, BSTObjectArenaHeapAlloc, 128>::QSize() const;
template BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template ID3D11InputLayout *const & BSTScatterTableDefaultKVStorage<unsigned __int64, ID3D11InputLayout *>::QValue() const;
template ID3D11InputLayout *const & BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTObjectArena<BSGraphics::StructuredBuffer *, BSTObjectArenaHeapAlloc, 128>::RemoveHeadPage(bool);
template void * BSTObjectArena<BSGraphics::StructuredBuffer *, BSTObjectArenaHeapAlloc, 128>::Reserve();
template bool BSTHashMapBase<BSTHashMapTraits<unsigned __int64, ID3D11InputLayout *, BSTDefaultScatterTable<unsigned __int64, ID3D11InputLayout *>>>::SetAt(unsigned __int64 const &, ID3D11InputLayout *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned __int64 const &, ID3D11InputLayout *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned __int64, ID3D11InputLayout *>::SetValue(ID3D11InputLayout *const &);
template void BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout *, ::BSTScatterTableDefaultKVStorage>::SetValue(ID3D11InputLayout *const &);
template struct Emit<void (BSD3DResourceCreator::BufferCreationRequest::*)(BSD3DResourceCreator::ResourceType, unsigned int), &BSD3DResourceCreator::BufferCreationRequest::Setup>;
template struct Emit<void (BSD3DResourceCreator::StructuredBufferCreationRequest::*)(unsigned int, unsigned int, bool, bool, bool), &BSD3DResourceCreator::StructuredBufferCreationRequest::Setup>;
template void BSGraphics::ResourceCache<BSGraphics::DynamicLineShape>::Shutdown();
template void BSGraphics::ResourceCache<BSGraphics::DynamicTriShape>::Shutdown();
template void BSGraphics::ResourceCache<BSGraphics::LineShape>::Shutdown();
template void BSGraphics::ResourceCache<BSGraphics::TriShape>::Shutdown();
template void BSGraphics::ResourceCache<BSGraphics::TriShapeDataAccess>::Shutdown();
template void BSTLocklessQueue::PtrMultiProdCons<unsigned int, 4, 0>::Sync(BSIntToType<0>);
template void BSTLocklessQueue::PtrMultiProdCons<unsigned int, 256, 0>::Sync(BSIntToType<0>);
template void BSTLocklessQueue::PtrMultiProdCons<unsigned int, 32, 0>::Sync(BSIntToType<0>);
template void BSTLocklessQueue::PtrMultiProdCons<ID3D11Query, 256, 0>::Sync(BSIntToType<0>);
template void BSTLocklessQueue::PtrMultiProdCons<BSGraphics::OcclusionQuery, 512, 0>::Sync(BSIntToType<0>);
template bool BSTLocklessQueue::PtrMultiProdCons<ID3D11Query, 256, 0>::TryAdd(ID3D11Query *);
template BSTObjectArena<BSGraphics::StructuredBuffer *, BSTObjectArenaHeapAlloc, 128>::Iterator BSTObjectArena<BSGraphics::StructuredBuffer *, BSTObjectArenaHeapAlloc, 128>::begin() const;
template BSTObjectArena<BSGraphics::StructuredBuffer *, BSTObjectArenaHeapAlloc, 128>::Iterator BSTObjectArena<BSGraphics::StructuredBuffer *, BSTObjectArenaHeapAlloc, 128>::end() const;

#ifdef BETAVERSION
template void BSTObjectArena<BSGraphics::StructuredBuffer *, BSTObjectArenaHeapAlloc, 128>::ClearFront(bool);
template void BSSmallBlockAllocatorUtil::TLockingUserPool<32, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Lock();
template void BSSmallBlockAllocatorUtil::TLockingUserPool<40, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Lock();
template void BSSmallBlockAllocatorUtil::TLockingUserPool<48, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Lock();
template void BSSmallBlockAllocatorUtil::TLockingUserPool<56, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Lock();
template void BSSmallBlockAllocatorUtil::TLockingUserPool<32, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Unlock();
template void BSSmallBlockAllocatorUtil::TLockingUserPool<40, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Unlock();
template void BSSmallBlockAllocatorUtil::TLockingUserPool<48, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Unlock();
template void BSSmallBlockAllocatorUtil::TLockingUserPool<56, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Unlock();
template struct Emit<const char * (_com_error::*)() const, &_com_error::ErrorMessage>;
template struct Emit<unsigned short (*)(long), &_com_error::HRESULTToWCode>;
template struct Emit<unsigned short (_com_error::*)() const, &_com_error::WCode>;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
#ifdef BETAVERSION
void EmitCall1(void *p, long a0, IErrorInfo * a1, bool a2) { ::new (p) _com_error(a0, a1, a2); }
void EmitCall2(_com_error *p) { p->_com_error::~_com_error(); }
#endif
#pragma inline_depth()
