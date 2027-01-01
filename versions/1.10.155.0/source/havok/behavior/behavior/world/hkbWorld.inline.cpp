// The inline functions and templates of headers that the original's compiler wrote out for hkbWorld.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkJob;
class __declspec(dllexport) hkbBehaviorJob;
class __declspec(dllexport) hkbGenerateBehaviorGraphJob;
class __declspec(dllexport) hkbUpdateCharacterJob;
class __declspec(dllexport) hkbAttachmentFixupSceneModifier;
class __declspec(dllexport) hkbAttachmentManager;
class __declspec(dllexport) hkbAttachmentSceneModifier;
class __declspec(dllexport) hkbCharacterControllerSceneModifier;
class __declspec(dllexport) hkbContext;
class __declspec(dllexport) hkbDockingSceneModifier;
class __declspec(dllexport) hkbFootIkSceneModifier;
class __declspec(dllexport) hkbHandIkFixupSceneModifier;
class __declspec(dllexport) hkbHandIkSceneModifier;
class __declspec(dllexport) hkbRagdollSceneModifier;
class __declspec(dllexport) hkbSharedEventQueue;
class __declspec(dllexport) hkbSceneModifier;
class __declspec(dllexport) hkbWorld;
class __declspec(dllexport) hkbBehaviorGraph;

#include <xmmintrin.h>
#include "havok/behavior/behavior/attachment/hkbattachmentmanager.h"
#include "havok/behavior/behavior/event/hkbeventqueue.h"
#include "havok/behavior/behavior/event/hkbsharedeventqueue.h"
#include "havok/behavior/behavior/utils/hkbgenerateutils.h"
#include "havok/behavior/behavior/utils/hkbscenemodifierutils.h"
#include "havok/behavior/behavior/world/hkbworldlistener.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/container/pointermap/hklocalpointermap.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/debugutil/determinismutil/hkcheckdeterminismutil.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/thread/jobqueue/hkjobqueue.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/clip/hkbunloadedanimationlistener.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/multithreaded/hkbbehaviorjob.h"
#include "havok/source/behavior/behavior/world/hkbworld.h"
#include "havok/source/behavior/utilities/physics/interface/hkbphysicsinterface.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/debugutil/determinismutil/hkcheckdeterminismutil.h"
#include "havok/source/common/base/thread/jobqueue/hkjobqueue.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template unsigned __int64 hkPointerMap<hkbCharacter const *, int, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<hkbCharacter const *, hkbEventQueue *, hkContainerHeapAllocator>::StoreCast<hkbEventQueue *>(hkbEventQueue *);
template unsigned __int64 hkPointerMap<hkbCharacter const *, int, hkContainerHeapAllocator>::StoreCast<hkbCharacter const *>(hkbCharacter const *);
template unsigned __int64 hkPointerMap<hkbCharacter const *, hkbEventQueue *, hkContainerHeapAllocator>::StoreCast<hkbCharacter const *>(hkbCharacter const *);
template void hkCheckDeterminismUtil::checkMt<hkQsTransformf>(int, hkQsTransformf const &);
template void hkArrayUtil::constructWithCopy<hkbSceneCharacters::SceneCharacterInfo *>(hkbSceneCharacters::SceneCharacterInfo **, int, hkbSceneCharacters::SceneCharacterInfo *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkbWorldListener *>(hkbWorldListener **, int, hkbWorldListener *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkRefPtr<hkbSceneModifier>>(hkRefPtr<hkbSceneModifier> *, int, hkRefPtr<hkbSceneModifier> const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbSceneCharacters::SceneCharacterInfo *>(hkbSceneCharacters::SceneCharacterInfo **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbWorldListener *>(hkbWorldListener **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbSharedEventQueue::QueueEntry>(hkbSharedEventQueue::QueueEntry *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRefPtr<hkbSceneModifier>>(hkRefPtr<hkbSceneModifier> *, int, hkTrait::TraitBool<0>);
template hkRefPtr<hkbSceneModifier> const * hkAddByteOffsetConst<hkRefPtr<hkbSceneModifier>>(hkRefPtr<hkbSceneModifier> const *, __int64);
template hkbWorld::StepWorkingData * hkAllocateChunk<hkbWorld::StepWorkingData>(int, int);
template hkbContext * hkAllocateChunk<hkbContext>(int, int);
template hkbGeneratorOutput * hkAllocateChunk<hkbGeneratorOutput>(int, int);
template hkbCharacter ** hkAllocateStack<hkbCharacter *>(int, char const *);
template hkbSceneModifier ** hkAllocateStack<hkbSceneModifier *>(int, char const *);
template hkbSceneCharacters::SceneCharacterInfo * hkAllocateStack<hkbSceneCharacters::SceneCharacterInfo>(int, char const *);
template void hkDeallocateChunk<hkbWorld::StepWorkingData>(hkbWorld::StepWorkingData *, int, int);
template void hkDeallocateChunk<hkbContext>(hkbContext *, int, int);
template void hkDeallocateChunk<hkbGeneratorOutput>(hkbGeneratorOutput *, int, int);
template void hkDeallocateStack<hkbCharacter *>(hkbCharacter **, int);
template void hkDeallocateStack<hkbSceneModifier *>(hkbSceneModifier **, int);
template void hkDeallocateStack<hkbSceneCharacters::SceneCharacterInfo>(hkbSceneCharacters::SceneCharacterInfo *, int);
template hkArray<hkbWorldListener *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbSharedEventQueue::QueueEntry, hkContainerHeapAllocator>::hkArray();
template hkArray<hkRefPtr<hkbSceneModifier>, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkbWorldListener *>::hkArrayBase();
template hkArrayBase<hkbSharedEventQueue::QueueEntry>::hkArrayBase();
template hkArrayBase<hkRefPtr<hkbSceneModifier>>::hkArrayBase();
template hkEnum<hkbWorldEnums::AccumulateMotionState, unsigned char>::hkEnum(hkbWorldEnums::AccumulateMotionState);
template hkEnum<hkbWorld::MultithreadingStage, signed char>::hkEnum(hkbWorld::MultithreadingStage);
template hkEnum<hkbWorldEnums::SimulationState, unsigned char>::hkEnum(hkbWorldEnums::SimulationState);
template hkEnum<hkJobSpuType, unsigned char>::hkEnum(hkJobSpuType);
template hkEnum<hkJobType, unsigned char>::hkEnum(hkJobType);
template hkFixedArray<hkbSceneModifier *>::hkFixedArray();
template hkFixedArray<hkbSceneCharacters::SceneCharacterInfo>::hkFixedArray();
template hkLocalArray<hkbCharacter *>::hkLocalArray(int);
template hkLocalBuffer<hkbSceneModifier *>::hkLocalBuffer(int, char const *);
template hkLocalBuffer<hkbSceneCharacters::SceneCharacterInfo>::hkLocalBuffer(int, char const *);
template hkLocalPointerMap<hkbCharacter const *, int, hkContainerHeapAllocator>::hkLocalPointerMap(int);
template hkLocalPointerMap<hkbCharacter const *, hkbEventQueue *, hkContainerHeapAllocator>::hkLocalPointerMap(int);
template hkPadSpu<hkbSceneModifier **>::hkPadSpu();
template hkPadSpu<hkbSceneCharacters::SceneCharacterInfo *>::hkPadSpu();
template hkPointerMap<hkbCharacter const *, int, hkContainerHeapAllocator>::hkPointerMap(hkPointerMap<hkbCharacter const *, int, hkContainerHeapAllocator>::InternalInitializer);
template hkPointerMap<hkbCharacter const *, hkbEventQueue *, hkContainerHeapAllocator>::hkPointerMap(hkPointerMap<hkbCharacter const *, hkbEventQueue *, hkContainerHeapAllocator>::InternalInitializer);
template hkRefPtr<hkbSceneModifier>::hkRefPtr(hkRefPtr<hkbSceneModifier> const &);
template hkRefPtr<hkbSceneModifier>::hkRefPtr(hkbSceneModifier *);
template hkRefPtr<hkbUnloadedAnimationListener>::hkRefPtr();
template hkArray<hkbSceneCharacters::SceneCharacterInfo *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbWorldListener *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbSharedEventQueue::QueueEntry, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkRefPtr<hkbSceneModifier>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbSceneCharacters::SceneCharacterInfo *>::~hkArrayBase();
template hkArrayBase<hkbWorldListener *>::~hkArrayBase();
template hkArrayBase<hkbSharedEventQueue::QueueEntry>::~hkArrayBase();
template hkArrayBase<hkRefPtr<hkbSceneModifier>>::~hkArrayBase();
template hkLocalArray<hkbCharacter *>::~hkLocalArray();
template hkLocalBuffer<hkbSceneModifier *>::~hkLocalBuffer();
template hkLocalBuffer<hkbSceneCharacters::SceneCharacterInfo>::~hkLocalBuffer();
template hkLocalPointerMap<hkbCharacter const *, int, hkContainerHeapAllocator>::~hkLocalPointerMap();
template hkLocalPointerMap<hkbCharacter const *, hkbEventQueue *, hkContainerHeapAllocator>::~hkLocalPointerMap();
template hkPointerMap<hkbCharacter const *, int, hkContainerHeapAllocator>::~hkPointerMap();
template hkPointerMap<hkbCharacter const *, hkbEventQueue *, hkContainerHeapAllocator>::~hkPointerMap();
template hkRefPtr<hkbSceneModifier>::~hkRefPtr();
template hkRefPtr<hkbUnloadedAnimationListener>::~hkRefPtr();
template void hkRefPtr<hkbSceneModifier>::operator delete(void *, unsigned __int64);
template void hkEnum<hkbWorld::MultithreadingStage, signed char>::operator=(hkbWorld::MultithreadingStage);
template void hkEnum<hkbWorldEnums::SimulationState, unsigned char>::operator=(hkbWorldEnums::SimulationState);
template void hkPadSpu<hkbSceneModifier **>::operator=(hkbSceneModifier **);
template void hkPadSpu<hkbSceneCharacters::SceneCharacterInfo *>::operator=(hkbSceneCharacters::SceneCharacterInfo *);
template hkBool hkEnum<hkbWorldEnums::AccumulateMotionState, unsigned char>::operator==(hkbWorldEnums::AccumulateMotionState) const;
template hkBool hkEnum<hkbWorldEnums::SimulationState, unsigned char>::operator==(hkbWorldEnums::SimulationState) const;
template hkBool hkEnum<hkbWorldEnums::SimulationState, unsigned char>::operator!=(hkbWorldEnums::SimulationState) const;
template hkbWorldListener *& hkArrayBase<hkbWorldListener *>::operator[](int);
template hkRefPtr<hkbSceneModifier> & hkArrayBase<hkRefPtr<hkbSceneModifier>>::operator[](int);
template hkbSceneModifier *& hkFixedArray<hkbSceneModifier *>::operator[](int);
template hkbSceneCharacters::SceneCharacterInfo & hkFixedArray<hkbSceneCharacters::SceneCharacterInfo>::operator[](int);
template struct EmitConversion<hkEnum<hkbWorld::MultithreadingStage, signed char>, hkbWorld::MultithreadingStage>;
template struct EmitConversion<hkPadSpu<hkbSceneModifier **>, hkbSceneModifier **>;
template struct EmitConversion<hkPadSpu<hkbSceneCharacters::SceneCharacterInfo *>, hkbSceneCharacters::SceneCharacterInfo *>;
template struct EmitConversion<hkRefPtr<hkbSceneModifier>, hkbSceneModifier *>;
template hkbPhysicsInterface * hkRefPtr<hkbPhysicsInterface>::operator->() const;
template unsigned __int64 hkPointerMapCast<hkbEventQueue *, unsigned __int64>::StoreCast(hkbEventQueue *);
template unsigned __int64 hkPointerMapCast<hkbCharacter const *, unsigned __int64>::StoreCast(hkbCharacter const *);
template void hkArrayBase<hkbSceneCharacters::SceneCharacterInfo *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbWorldListener *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbSharedEventQueue::QueueEntry>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkbSceneModifier>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbSceneCharacters::SceneCharacterInfo *>::_pushBack(hkMemoryAllocator &, hkbSceneCharacters::SceneCharacterInfo *const &);
template void hkArrayBase<hkbWorldListener *>::_pushBack(hkMemoryAllocator &, hkbWorldListener *const &);
template void hkArrayBase<hkRefPtr<hkbSceneModifier>>::_pushBack(hkMemoryAllocator &, hkRefPtr<hkbSceneModifier> const &);
template hkbSceneModifier ** hkFixedArray<hkbSceneModifier *>::begin();
template void hkArrayBase<hkbSceneCharacters::SceneCharacterInfo *>::clear();
template void hkArrayBase<hkbWorldListener *>::clear();
template void hkArrayBase<hkbSharedEventQueue::QueueEntry>::clear();
template void hkArrayBase<hkRefPtr<hkbSceneModifier>>::clear();
template void hkArray<hkbSceneCharacters::SceneCharacterInfo *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbWorldListener *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbSharedEventQueue::QueueEntry, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRefPtr<hkbSceneModifier>, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbSceneCharacters::SceneCharacterInfo *>::getCapacity() const;
template int hkArrayBase<hkbWorldListener *>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hkbSceneModifier>>::getCapacity() const;
template int hkArrayBase<hkbSharedEventQueue::QueueEntry>::getSize() const;
template int hkArrayBase<hkRefPtr<hkbSceneModifier>>::getSize() const;
template int hkArrayBase<hkbCharacter *>::indexOf(hkbCharacter *const &, int, int) const;
template int hkArrayBase<hkbWorldListener *>::indexOf(hkbWorldListener *const &, int, int) const;
template unsigned int hkLocalPointerMap<hkbCharacter const *, int, hkContainerHeapAllocator>::insert(hkbCharacter const *, int);
template unsigned int hkLocalPointerMap<hkbCharacter const *, hkbEventQueue *, hkContainerHeapAllocator>::insert(hkbCharacter const *, hkbEventQueue *);
template unsigned int hkPointerMap<hkbCharacter const *, int, hkContainerHeapAllocator>::insert(hkbCharacter const *, int);
template unsigned int hkPointerMap<hkbCharacter const *, hkbEventQueue *, hkContainerHeapAllocator>::insert(hkbCharacter const *, hkbEventQueue *);
template void hkArray<hkbSceneCharacters::SceneCharacterInfo *, hkContainerHeapAllocator>::pushBack(hkbSceneCharacters::SceneCharacterInfo *const &);
template void hkArray<hkbWorldListener *, hkContainerHeapAllocator>::pushBack(hkbWorldListener *const &);
template void hkArray<hkRefPtr<hkbSceneModifier>, hkContainerHeapAllocator>::pushBack(hkRefPtr<hkbSceneModifier> const &);
template void hkArrayBase<hkbCharacter *>::removeAt(int);
template void hkArrayBase<hkbWorldListener *>::removeAt(int);
template hkbSceneModifier ** hkPadSpu<hkbSceneModifier **>::val() const;
template hkbSceneCharacters::SceneCharacterInfo * hkPadSpu<hkbSceneCharacters::SceneCharacterInfo *>::val() const;
template hkbSceneModifier * hkRefPtr<hkbSceneModifier>::val() const;
template hkBool hkLocalArray<hkbCharacter *>::wasReallocated() const;

template hkbCharacter *const & hkArrayBase<hkbCharacter *>::operator[](int) const;
template int hkStringMap<int, hkContainerHeapAllocator>::getWithDefault(char const *, int) const;
