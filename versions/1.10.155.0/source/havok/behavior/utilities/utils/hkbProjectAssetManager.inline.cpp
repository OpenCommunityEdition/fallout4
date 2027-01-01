// The inline functions and templates of headers that the original's compiler wrote out for hkbProjectAssetManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbScriptAssetLoader;

#include "havok/behavior/utilities/utils/hkbscriptassetloader.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/stringmap/hkstoragestringmap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbanimationbindingset.h"
#include "havok/source/behavior/utilities/physics/interface/hkbragdollinterface.h"
#include "havok/source/behavior/utilities/utils/hkbassetloader.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkrefptr.h"
#ifdef BETAVERSION
#include "havok/source/behavior/behavior/utils/hkbutils.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

template hkRefPtr<hkbAssetLoader>::hkRefPtr<hkbAssetLoader>();
template hkRefPtr<hkbRagdollInterface>::hkRefPtr(hkbRagdollInterface *);
template hkRefPtr<hkbScriptAssetLoader>::hkRefPtr<hkbScriptAssetLoader>();
template hkStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>::hkStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>();
template hkRefPtr<hkbAssetLoader>::~hkRefPtr<hkbAssetLoader>();
template hkRefPtr<hkbScriptAssetLoader>::~hkRefPtr<hkbScriptAssetLoader>();
template hkStorageStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>::~hkStorageStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>();
template hkStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>::~hkStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>();
template void hkRefPtr<hkbAssetLoader>::operator=(hkbAssetLoader *);
template void hkRefPtr<hkbScriptAssetLoader>::operator=(hkbScriptAssetLoader *);
template hkbAssetLoader * hkRefPtr<hkbAssetLoader>::operator->() const;
template hkbScriptAssetLoader * hkRefPtr<hkbScriptAssetLoader>::operator->() const;
template hkbAnimationBindingSet const * hkPointerMapCast<hkbAnimationBindingSet const *, unsigned __int64>::LoadCast(unsigned __int64);
template unsigned __int64 hkPointerMapCast<hkbAnimationBindingSet const *, unsigned __int64>::StoreCast(hkbAnimationBindingSet const *);
template void hkStorageStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>::clear();
template void hkStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>::clear();
template Dummy * hkStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>::findKey(char const *) const;
template Dummy * hkStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>::getIterator() const;
template char const * hkStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>::getKey(Dummy *) const;
template Dummy * hkStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>::getNext(Dummy *) const;
template hkbBehaviorGraph * hkStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>::getValue(Dummy *) const;
template char const * hkStorageStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>::insert(char const *, hkbBehaviorGraph *);
template hkBool hkStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>::isValid(Dummy *) const;
template void hkRefPtr<hkbRagdollInterface>::setAndDontIncrementRefCount(hkbRagdollInterface *);
template void hkRefPtr<hkbScriptAssetLoader>::setAndDontIncrementRefCount(hkbScriptAssetLoader *);
template void hkStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>::setValue(Dummy *, hkbBehaviorGraph *);
template hkbAssetLoader * hkRefPtr<hkbAssetLoader>::val() const;
template hkbScriptAssetLoader * hkRefPtr<hkbScriptAssetLoader>::val() const;

#ifdef BETAVERSION
template hkArray<hkbUtils::NodeBehaviorPair, hkContainerHeapAllocator>::hkArray<hkbUtils::NodeBehaviorPair, hkContainerHeapAllocator>();
template hkPointerMap<void *, int, hkContainerHeapAllocator>::hkPointerMap<void *, int, hkContainerHeapAllocator>();
template hkArray<hkbUtils::NodeBehaviorPair, hkContainerHeapAllocator>::~hkArray<hkbUtils::NodeBehaviorPair, hkContainerHeapAllocator>();
template hkPointerMap<void *, int, hkContainerHeapAllocator>::~hkPointerMap<void *, int, hkContainerHeapAllocator>();
template void hkArray<hkbUtils::NodeBehaviorPair, hkContainerHeapAllocator>::clearAndDeallocate();
template hkbBehaviorGraph * hkStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>::getWithDefault(char const *, hkbBehaviorGraph *) const;
template void hkStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>::insert(char const *, hkbBehaviorGraph *);
#endif
