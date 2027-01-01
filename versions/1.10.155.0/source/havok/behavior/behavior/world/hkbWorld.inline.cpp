// The inline functions and templates of headers that the original's compiler wrote out for hkbWorld.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbAttachmentFixupSceneModifier;
class __declspec(dllexport) hkbAttachmentSceneModifier;
class __declspec(dllexport) hkbCharacterControllerSceneModifier;
class __declspec(dllexport) hkbDockingSceneModifier;
class __declspec(dllexport) hkbFootIkSceneModifier;
class __declspec(dllexport) hkbHandIkFixupSceneModifier;
class __declspec(dllexport) hkbHandIkSceneModifier;
class __declspec(dllexport) hkbRagdollSceneModifier;
class __declspec(dllexport) hkbSharedEventQueue;
class __declspec(dllexport) hkbSceneModifier;
#ifdef BETAVERSION
class __declspec(dllexport) hkbBehaviorGraph;
#endif

#include "havok/behavior/behavior/event/hkbeventqueue.h"
#include "havok/behavior/behavior/event/hkbsharedeventqueue.h"
#include "havok/behavior/behavior/utils/hkbgenerateutils.h"
#include "havok/behavior/behavior/utils/hkbscenemodifierutils.h"
#include "havok/behavior/behavior/world/hkbworldlistener.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/generator/clip/hkbunloadedanimationlistener.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/thread/jobqueue/hkjobqueue.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#ifdef BETAVERSION
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#endif

template void hkArrayUtil::constructWithCopy<hkbSceneCharacters::SceneCharacterInfo *>(hkbSceneCharacters::SceneCharacterInfo **, int, hkbSceneCharacters::SceneCharacterInfo *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkbWorldListener *>(hkbWorldListener **, int, hkbWorldListener *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkRefPtr<hkbSceneModifier>>(hkRefPtr<hkbSceneModifier> *, int, hkRefPtr<hkbSceneModifier> const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbSceneCharacters::SceneCharacterInfo *>(hkbSceneCharacters::SceneCharacterInfo **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbWorldListener *>(hkbWorldListener **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbSharedEventQueue::QueueEntry>(hkbSharedEventQueue::QueueEntry *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRefPtr<hkbSceneModifier>>(hkRefPtr<hkbSceneModifier> *, int, hkTrait::TraitBool<0>);
template hkRefPtr<hkbSceneModifier> const * hkAddByteOffsetConst<hkRefPtr<hkbSceneModifier>>(hkRefPtr<hkbSceneModifier> const *, __int64);
template hkbSceneModifier ** hkAllocateStack<hkbSceneModifier *>(int, char const *);
template hkbSceneCharacters::SceneCharacterInfo * hkAllocateStack<hkbSceneCharacters::SceneCharacterInfo>(int, char const *);
template void hkDeallocateStack<hkbSceneModifier *>(hkbSceneModifier **, int);
template void hkDeallocateStack<hkbSceneCharacters::SceneCharacterInfo>(hkbSceneCharacters::SceneCharacterInfo *, int);
template hkArray<hkbWorldListener *, hkContainerHeapAllocator>::hkArray<hkbWorldListener *, hkContainerHeapAllocator>();
template hkArray<hkbSharedEventQueue::QueueEntry, hkContainerHeapAllocator>::hkArray<hkbSharedEventQueue::QueueEntry, hkContainerHeapAllocator>();
template hkArray<hkRefPtr<hkbSceneModifier>, hkContainerHeapAllocator>::hkArray<hkRefPtr<hkbSceneModifier>, hkContainerHeapAllocator>();
template hkArrayBase<hkbWorldListener *>::hkArrayBase<hkbWorldListener *>();
template hkArrayBase<hkbSharedEventQueue::QueueEntry>::hkArrayBase<hkbSharedEventQueue::QueueEntry>();
template hkArrayBase<hkRefPtr<hkbSceneModifier>>::hkArrayBase<hkRefPtr<hkbSceneModifier>>();
template hkEnum<hkJobSpuType, unsigned char>::hkEnum(hkJobSpuType);
template hkEnum<hkJobType, unsigned char>::hkEnum(hkJobType);
template hkFixedArray<hkbSceneModifier *>::hkFixedArray<hkbSceneModifier *>();
template hkFixedArray<hkbSceneCharacters::SceneCharacterInfo>::hkFixedArray<hkbSceneCharacters::SceneCharacterInfo>();
template hkLocalBuffer<hkbSceneModifier *>::hkLocalBuffer(int, char const *);
template hkLocalBuffer<hkbSceneCharacters::SceneCharacterInfo>::hkLocalBuffer(int, char const *);
template hkPadSpu<hkbSceneModifier **>::hkPadSpu<hkbSceneModifier **>();
template hkPadSpu<hkbSceneCharacters::SceneCharacterInfo *>::hkPadSpu<hkbSceneCharacters::SceneCharacterInfo *>();
template hkRefPtr<hkbSceneModifier>::hkRefPtr(hkRefPtr<hkbSceneModifier> const &);
template hkRefPtr<hkbSceneModifier>::hkRefPtr(hkbSceneModifier *);
template hkRefPtr<hkbUnloadedAnimationListener>::hkRefPtr<hkbUnloadedAnimationListener>();
template hkArray<hkbSceneCharacters::SceneCharacterInfo *, hkContainerHeapAllocator>::~hkArray<hkbSceneCharacters::SceneCharacterInfo *, hkContainerHeapAllocator>();
template hkArray<hkbWorldListener *, hkContainerHeapAllocator>::~hkArray<hkbWorldListener *, hkContainerHeapAllocator>();
template hkArray<hkbSharedEventQueue::QueueEntry, hkContainerHeapAllocator>::~hkArray<hkbSharedEventQueue::QueueEntry, hkContainerHeapAllocator>();
template hkArray<hkRefPtr<hkbSceneModifier>, hkContainerHeapAllocator>::~hkArray<hkRefPtr<hkbSceneModifier>, hkContainerHeapAllocator>();
template hkArrayBase<hkbSceneCharacters::SceneCharacterInfo *>::~hkArrayBase<hkbSceneCharacters::SceneCharacterInfo *>();
template hkArrayBase<hkbWorldListener *>::~hkArrayBase<hkbWorldListener *>();
template hkArrayBase<hkbSharedEventQueue::QueueEntry>::~hkArrayBase<hkbSharedEventQueue::QueueEntry>();
template hkArrayBase<hkRefPtr<hkbSceneModifier>>::~hkArrayBase<hkRefPtr<hkbSceneModifier>>();
template hkLocalBuffer<hkbSceneModifier *>::~hkLocalBuffer<hkbSceneModifier *>();
template hkLocalBuffer<hkbSceneCharacters::SceneCharacterInfo>::~hkLocalBuffer<hkbSceneCharacters::SceneCharacterInfo>();
template hkRefPtr<hkbSceneModifier>::~hkRefPtr<hkbSceneModifier>();
template hkRefPtr<hkbUnloadedAnimationListener>::~hkRefPtr<hkbUnloadedAnimationListener>();
template void hkRefPtr<hkbSceneModifier>::operator delete(void *, unsigned __int64);
template void hkPadSpu<hkbSceneModifier **>::operator=(hkbSceneModifier **);
template void hkPadSpu<hkbSceneCharacters::SceneCharacterInfo *>::operator=(hkbSceneCharacters::SceneCharacterInfo *);
template hkbWorldListener *& hkArrayBase<hkbWorldListener *>::operator[](int);
template hkRefPtr<hkbSceneModifier> & hkArrayBase<hkRefPtr<hkbSceneModifier>>::operator[](int);
template hkbSceneModifier *& hkFixedArray<hkbSceneModifier *>::operator[](int);
template hkbSceneCharacters::SceneCharacterInfo & hkFixedArray<hkbSceneCharacters::SceneCharacterInfo>::operator[](int);
template hkPadSpu<hkbSceneModifier **>::operator hkbSceneModifier **() const;
template hkPadSpu<hkbSceneCharacters::SceneCharacterInfo *>::operator hkbSceneCharacters::SceneCharacterInfo *() const;
template unsigned __int64 hkPointerMapCast<hkbEventQueue *, unsigned __int64>::StoreCast(hkbEventQueue *);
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
template int hkArrayBase<hkbWorldListener *>::indexOf(hkbWorldListener *const &, int, int) const;
template void hkArray<hkbSceneCharacters::SceneCharacterInfo *, hkContainerHeapAllocator>::pushBack(hkbSceneCharacters::SceneCharacterInfo *const &);
template void hkArray<hkbWorldListener *, hkContainerHeapAllocator>::pushBack(hkbWorldListener *const &);
template void hkArray<hkRefPtr<hkbSceneModifier>, hkContainerHeapAllocator>::pushBack(hkRefPtr<hkbSceneModifier> const &);
template void hkArrayBase<hkbWorldListener *>::removeAt(int);
template hkbSceneModifier ** hkPadSpu<hkbSceneModifier **>::val() const;
template hkbSceneCharacters::SceneCharacterInfo * hkPadSpu<hkbSceneCharacters::SceneCharacterInfo *>::val() const;
template hkbSceneModifier * hkRefPtr<hkbSceneModifier>::val() const;

#ifdef BETAVERSION
template int hkStringMap<int, hkContainerHeapAllocator>::getWithDefault(char const *, int) const;
#endif
