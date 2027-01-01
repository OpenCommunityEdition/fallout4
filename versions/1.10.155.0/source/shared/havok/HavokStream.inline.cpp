// The inline functions and templates of headers that the original's compiler wrote out for HavokStream.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkStreamWriter;
class __declspec(dllexport) hknpModifier;
class __declspec(dllexport) RagdollFurnitureModifier;
class __declspec(dllexport) hkError;
class __declspec(dllexport) hkFileSystem;
class __declspec(dllexport) hkStreamReader;
struct __declspec(dllexport) hkResult;
class __declspec(dllexport) BGSCollisionLayer;
class __declspec(dllexport) bhkCharacterController;
class __declspec(dllexport) bhkCollisionFilter;
class __declspec(dllexport) HavokError;

#include "bsanimation/animationfilemanagersingleton.h"
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkcollisionfilter.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhkmultithreadedsystem.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/aiprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/system/error/hkerror.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/base/system/io/filesystem/hkfilesystem.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/modifier/hknpmodifier.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/havok/havokerror.h"
#include "shared/havok/havokstream.local.h"
#include "shared/havok/ragdollfurniturelistener.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/gameplay/bgscollisionlayer.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bspathfinding/movementdefines.h"
#include "game/ai/bgsplayerevents.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/physics/physics/collide/shape/hknpshapekeyiterator.h"
#endif

template void TESDataHandler::ForEachFormOfType<HavokSystem::ApplyEditorDataFunctor>(ENUM_FORM_ID, HavokSystem::ApplyEditorDataFunctor &);
template int hkPointerMap<int, int, hkContainerHeapAllocator>::LoadCast<int>(unsigned __int64);
template unsigned __int64 hkPointerMap<int, int, hkContainerHeapAllocator>::StoreCast<int>(int);
template void hkArrayUtil::constructWithCopy<HavokError::hkFileLine>(HavokError::hkFileLine *, int, HavokError::hkFileLine const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<HavokError::hkFileLine>(HavokError::hkFileLine *, int, hkTrait::TraitBool<0>);
template HavokError::hkFileLine const * hkAddByteOffsetConst<HavokError::hkFileLine>(HavokError::hkFileLine const *, __int64);
template void hkDeallocate<char>(char *);
template void hkMemUtil::memCpyOneAligned<16, 8>(void *, void const *);
template BSTSingletonSDM<RagdollFurnitureModifier, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<RagdollFurnitureModifier, BSTSingletonSDMOpStaticBuffer<RagdollFurnitureModifier>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<RagdollFurnitureModifier>::BSTSingletonSDMOpStaticBuffer();
template hkArray<HavokError::hkFileLine, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<HavokError::hkFileLine>::hkArrayBase();
template hkMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>, hkContainerHeapAllocator>::hkMap(int);
template hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>>::hkMapBase();
template hkPointerMap<int, int, hkContainerHeapAllocator>::hkPointerMap();
template hkSingleton<hkError>::hkSingleton();
template hkSingleton<hkFileSystem>::hkSingleton();
template BSTSingletonSDM<RagdollFurnitureModifier, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<RagdollFurnitureModifier, BSTSingletonSDMOpStaticBuffer<RagdollFurnitureModifier>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<RagdollFurnitureModifier>::~BSTSingletonSDMOpStaticBuffer();
template hkArray<HavokError::hkFileLine, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<HavokError::hkFileLine>::~hkArrayBase();
template hkMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>, hkContainerHeapAllocator>::~hkMap();
template hkPointerMap<int, int, hkContainerHeapAllocator>::~hkPointerMap();
template bool NiPointer<NiObject>::operator!=(NiObject *) const;
template HavokError::hkFileLine & hkArrayBase<HavokError::hkFileLine>::operator[](int);
template RagdollFurnitureModifier * BSTSingletonSDMOpStaticBuffer<RagdollFurnitureModifier>::Create();
template void BSTSingletonSDMOpStaticBuffer<RagdollFurnitureModifier>::Destroy(RagdollFurnitureModifier *);
template void BSTSingletonSDM<RagdollFurnitureModifier, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<RagdollFurnitureModifier, BSTSingletonSDMOpStaticBuffer<RagdollFurnitureModifier>>>::InitSDM();
template void BSTSingletonSDM<RagdollFurnitureModifier, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<RagdollFurnitureModifier, BSTSingletonSDMOpStaticBuffer<RagdollFurnitureModifier>>>::KillSDM();
template int hkPointerMapCast<int, unsigned __int64>::LoadCast(unsigned __int64);
template void * BSTSingletonSDMOpStaticBuffer<RagdollFurnitureModifier>::QBuffer();
template bool BSTSingletonSDMBase<BSTSDMTraits<AnimationFileManagerSingleton, BSTSingletonSDMOpStaticBuffer<AnimationFileManagerSingleton>>>::QInitialized();
template bhkMultithreadedSystem & BSTSingletonSDM<bhkMultithreadedSystem, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template bhkMultithreadedSystem & BSTSingletonSDMBase<BSTSDMTraits<bhkMultithreadedSystem, BSTSingletonSDMOpStaticBuffer<bhkMultithreadedSystem>>>::QInstance();
template AnimationFileManagerSingleton *& BSTSingletonSDMBase<BSTSDMTraits<AnimationFileManagerSingleton, BSTSingletonSDMOpStaticBuffer<AnimationFileManagerSingleton>>>::QInstancePtr();
template bhkMultithreadedSystem *& BSTSingletonSDMBase<BSTSDMTraits<bhkMultithreadedSystem, BSTSingletonSDMOpStaticBuffer<bhkMultithreadedSystem>>>::QInstancePtr();
template unsigned __int64 hkPointerMapCast<int, unsigned __int64>::StoreCast(int);
template void hkArrayBase<HavokError::hkFileLine>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<HavokError::hkFileLine>::_pushBack(hkMemoryAllocator &, HavokError::hkFileLine const &);
template void hkArrayBase<HavokError::hkFileLine>::clear();
template void hkPointerMap<int, int, hkContainerHeapAllocator>::clear();
template void hkArray<HavokError::hkFileLine, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<HavokError::hkFileLine>::getCapacity() const;
template int hkArrayBase<HavokError::hkFileLine>::getSize() const;
template int hkPointerMap<int, int, hkContainerHeapAllocator>::getWithDefault(int, int) const;
template unsigned int hkMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>, hkContainerHeapAllocator>::insert(unsigned __int64, unsigned __int64);
template unsigned int hkPointerMap<int, int, hkContainerHeapAllocator>::insert(int, int);
template void hkArray<HavokError::hkFileLine, hkContainerHeapAllocator>::pushBack(HavokError::hkFileLine const &);
template hkResult hkPointerMap<int, int, hkContainerHeapAllocator>::remove(int);
template void hkArrayBase<HavokError::hkFileLine>::removeAt(int);
template void hkSingleton<hkError>::replaceInstance(hkError *);
template void hkSingleton<hkFileSystem>::replaceInstance(hkFileSystem *);
template void hkMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>, hkContainerHeapAllocator>::reserve(int);

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template void BSTArray<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<PositionPlayerEvent> *const &>(unsigned int, unsigned int, BSTEventSink<PositionPlayerEvent> *const &);
template unsigned int Find<BSTEventSink<PositionPlayerEvent> *, ArrayEqualFunctor<BSTEventSink<PositionPlayerEvent> *, BSTEventSink<PositionPlayerEvent> *>, BSTArrayHeapAllocator, BSTEventSink<PositionPlayerEvent> *>(BSTArray<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PositionPlayerEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<PositionPlayerEvent> *, BSTEventSink<PositionPlayerEvent> *> const &);
template unsigned int Find<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator, BSTEventSink<PositionPlayerEvent> *>(BSTArray<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PositionPlayerEvent> *const &);
template bool IsInArray<BSTEventSink<PositionPlayerEvent> *, ArrayEqualFunctor<BSTEventSink<PositionPlayerEvent> *, BSTEventSink<PositionPlayerEvent> *>, BSTArrayHeapAllocator, BSTEventSink<PositionPlayerEvent> *>(BSTArray<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PositionPlayerEvent> *const &, ArrayEqualFunctor<BSTEventSink<PositionPlayerEvent> *, BSTEventSink<PositionPlayerEvent> *> const &);
template bool IsInArray<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator, BSTEventSink<PositionPlayerEvent> *>(BSTArray<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PositionPlayerEvent> *const &);
template unsigned int hkVector4f::allExactlyEqual<3>(hkVector4f const &) const;
template void hkArrayUtil::constructWithCopy<hkVector4f>(hkVector4f *, int, hkVector4f const &, hkTrait::TraitBool<1>);
template BSTEventSink<PositionPlayerEvent> *const & BSTArray<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<BSTEventSink<PositionPlayerEvent> *, BSTEventSink<PositionPlayerEvent> *>::operator()(BSTEventSink<PositionPlayerEvent> *const &, BSTEventSink<PositionPlayerEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<PositionPlayerEvent> *const &);
template unsigned int BSTArray<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<PositionPlayerEvent>::RegisterSink(BSTEventSink<PositionPlayerEvent> *);
template void BSTArray<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void hkArrayBase<hkVector4f>::_pushBack(hkMemoryAllocator &, hkVector4f const &);
template hkError & hkSingleton<hkError>::getInstance();
template unsigned int const & hknpShapeKeyIterator<64>::getShapeKey() const;
template bool hknpShapeKeyIterator<64>::isValid() const;
template void hkArray<hkVector4f, hkContainerHeapAllocator>::pushBack(hkVector4f const &);
#endif
