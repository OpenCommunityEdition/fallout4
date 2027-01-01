// The inline functions and templates of headers that the original's compiler wrote out for TextureManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) IMovementState;
class __declspec(dllexport) NiTexture;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) BSFadeNode;
class __declspec(dllexport) ProcessObjectsCheck;
class __declspec(dllexport) MemoryLevelManager;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/imovementstate.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourcecachedrive.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/misc/main.h"
#include "game/misc/memorylevelmanager.h"
#include "game/misc/texturemanager.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSTArray<BSTEventSink<BSResource::CacheEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSResource::CacheEvent> *const &>(unsigned int, unsigned int, BSTEventSink<BSResource::CacheEvent> *const &);
template unsigned int Find<BSTEventSink<BSResource::CacheEvent> *, ArrayEqualFunctor<BSTEventSink<BSResource::CacheEvent> *, BSTEventSink<BSResource::CacheEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSResource::CacheEvent> *>(BSTArray<BSTEventSink<BSResource::CacheEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSResource::CacheEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSResource::CacheEvent> *, BSTEventSink<BSResource::CacheEvent> *> const &);
template unsigned int Find<BSTEventSink<BSResource::CacheEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSResource::CacheEvent> *>(BSTArray<BSTEventSink<BSResource::CacheEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSResource::CacheEvent> *const &);
template bool IsInArray<BSTEventSink<BSResource::CacheEvent> *, ArrayEqualFunctor<BSTEventSink<BSResource::CacheEvent> *, BSTEventSink<BSResource::CacheEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSResource::CacheEvent> *>(BSTArray<BSTEventSink<BSResource::CacheEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSResource::CacheEvent> *const &, ArrayEqualFunctor<BSTEventSink<BSResource::CacheEvent> *, BSTEventSink<BSResource::CacheEvent> *> const &);
template bool IsInArray<BSTEventSink<BSResource::CacheEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSResource::CacheEvent> *>(BSTArray<BSTEventSink<BSResource::CacheEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSResource::CacheEvent> *const &);
template BSTSingletonSDM<ArchiveCacheEvent, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<ArchiveCacheEvent, BSTSingletonSDMOpStaticBuffer<ArchiveCacheEvent>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<ArchiveCacheEvent>::BSTSingletonSDMOpStaticBuffer();
template BSTEventSink<BSResource::CacheEvent>::~BSTEventSink();
template BSTSingletonSDM<ArchiveCacheEvent, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<ArchiveCacheEvent, BSTSingletonSDMOpStaticBuffer<ArchiveCacheEvent>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<ArchiveCacheEvent>::~BSTSingletonSDMOpStaticBuffer();
template BSTEventSink<BSResource::CacheEvent> *const & BSTArray<BSTEventSink<BSResource::CacheEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template NiBound const & BSTArray<NiBound, BSTAlignedHeapArrayAllocator<16>::Allocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<BSTEventSink<BSResource::CacheEvent> *, BSTEventSink<BSResource::CacheEvent> *>::operator()(BSTEventSink<BSResource::CacheEvent> *const &, BSTEventSink<BSResource::CacheEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<BSResource::CacheEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSResource::CacheEvent> *const &);
template unsigned int BSTArray<BSTEventSink<BSResource::CacheEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template struct Emit<void (*)(unsigned int &, unsigned int, unsigned int), &BSWrap>;
template void BSTSingletonSDMOpStaticBuffer<ArchiveCacheEvent>::Destroy(ArchiveCacheEvent *);
template void BSTArray<BSTEventSink<BSResource::CacheEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTSingletonSDM<ArchiveCacheEvent, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<ArchiveCacheEvent, BSTSingletonSDMOpStaticBuffer<ArchiveCacheEvent>>>::KillSDM();
template void BSTArray<BSTEventSink<BSResource::CacheEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void * BSTSingletonSDMOpStaticBuffer<ArchiveCacheEvent>::QBuffer();
template ArchiveCacheEvent *& BSTSingletonSDMBase<BSTSDMTraits<ArchiveCacheEvent, BSTSingletonSDMOpStaticBuffer<ArchiveCacheEvent>>>::QInstancePtr();
template struct Emit<const BSTArray<NiBound, BSTAlignedHeapArrayAllocator<16>::Allocator> & (BSFadeNode::*)(), &BSFadeNode::QMergedGeomBounds>;
template void BSTEventSource<BSResource::CacheEvent>::RegisterSink(BSTEventSink<BSResource::CacheEvent> *);
template void BSTArray<BSTEventSink<BSResource::CacheEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<BSResource::CacheEvent>::UnregisterSink(BSTEventSink<BSResource::CacheEvent> *);

#ifdef BETAVERSION
template ArchiveCacheEvent * BSTSingletonSDMOpStaticBuffer<ArchiveCacheEvent>::Create();
template void BSTSingletonSDM<ArchiveCacheEvent, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<ArchiveCacheEvent, BSTSingletonSDMOpStaticBuffer<ArchiveCacheEvent>>>::InitSDM();
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(BSShaderProperty::ForEachVisitor *p) { p->BSShaderProperty::ForEachVisitor::~ForEachVisitor(); }
#pragma inline_depth()
