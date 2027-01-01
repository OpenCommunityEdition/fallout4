// The inline functions and templates of headers that the original's compiler wrote out for hkbBehaviorQueryUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkbAssetBundleStringData;

#include "havok/behavior/utilities/utils/hkbbehaviorqueryutils.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hklocalpointermap.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/character/hkbanimationbindingset.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/utils/hkbutils.h"
#include "havok/source/behavior/utilities/utils/hkbassetloader.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkrefptr.h"

int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
template void hkArrayUtil::construct<hkbUtils::NodeBehaviorPair>(hkbUtils::NodeBehaviorPair *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkbAssetBundleStringData>(hkbAssetBundleStringData *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkbFootIkTransforms>(hkbFootIkTransforms *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkbHandIkTransforms>(hkbHandIkTransforms *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkbAnimationBindingWithTriggers const *>(hkbAnimationBindingWithTriggers const **, int, hkbAnimationBindingWithTriggers const *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkbAssetBundle const *>(hkbAssetBundle const **, int, hkbAssetBundle const *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbAnimationBindingWithTriggers const *>(hkbAnimationBindingWithTriggers const **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbAssetBundle const *>(hkbAssetBundle const **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbFootIkTransforms>(hkbFootIkTransforms *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbHandIkTransforms>(hkbHandIkTransforms *, int, hkTrait::TraitBool<0>);
template hkLocalPointerMap<int, bool, hkContainerHeapAllocator>::hkLocalPointerMap(int);
template hkPointerMap<int, bool, hkContainerHeapAllocator>::hkPointerMap(hkPointerMap<int, bool, hkContainerHeapAllocator>::InternalInitializer);
template hkPointerMap<int, bool, hkContainerHeapAllocator>::hkPointerMap();
template hkPointerMap<hkbNode *, bool, hkContainerHeapAllocator>::hkPointerMap();
template hkStringMap<bool, hkContainerHeapAllocator>::hkStringMap();
template hkLocalPointerMap<int, bool, hkContainerHeapAllocator>::~hkLocalPointerMap();
template hkPointerMap<int, bool, hkContainerHeapAllocator>::~hkPointerMap();
template hkPointerMap<hkbNode *, bool, hkContainerHeapAllocator>::~hkPointerMap();
template hkbAssetBundleStringData & hkArrayBase<hkbAssetBundleStringData>::operator[](int);
template hkRefPtr<hkbAssetBundle> const & hkArrayBase<hkRefPtr<hkbAssetBundle>>::operator[](int) const;
template hkbUtils::NodeBehaviorPair & hkArrayBase<hkbUtils::NodeBehaviorPair>::_expandOne(hkMemoryAllocator &);
template hkbAssetBundleStringData & hkArrayBase<hkbAssetBundleStringData>::_expandOne(hkMemoryAllocator &);
template hkbFootIkTransforms & hkArrayBase<hkbFootIkTransforms>::_expandOne(hkMemoryAllocator &);
template hkbHandIkTransforms & hkArrayBase<hkbHandIkTransforms>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkbAnimationBindingWithTriggers const *>::_pushBack(hkMemoryAllocator &, hkbAnimationBindingWithTriggers const *const &);
template void hkArrayBase<hkbAssetBundle const *>::_pushBack(hkMemoryAllocator &, hkbAssetBundle const *const &);
template hkResult hkArrayBase<hkbAssetBundleStringData>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkbFootIkTransforms>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkbHandIkTransforms>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkbAnimationBindingWithTriggers const *>::_reserveExactly(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkbAssetBundle const *>::_reserveExactly(hkMemoryAllocator &, int);
template void hkArrayBase<hkbAssetBundleStringData>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkbAnimationBindingWithTriggers const *>::clear();
template void hkArrayBase<hkbAssetBundle const *>::clear();
template void hkArrayBase<hkbFootIkTransforms>::clear();
template void hkArrayBase<hkbHandIkTransforms>::clear();
template void hkPointerMap<int, bool, hkContainerHeapAllocator>::clear();
template hkbUtils::NodeBehaviorPair & hkArray<hkbUtils::NodeBehaviorPair, hkContainerHeapAllocator>::expandOne();
template hkbAssetBundleStringData & hkArray<hkbAssetBundleStringData, hkContainerHeapAllocator>::expandOne();
template hkbFootIkTransforms & hkArray<hkbFootIkTransforms, hkContainerHeapAllocator>::expandOne();
template hkbHandIkTransforms & hkArray<hkbHandIkTransforms, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkbAnimationBindingWithTriggers const *>::getCapacity() const;
template int hkArrayBase<hkbAssetBundle const *>::getCapacity() const;
template int hkArrayBase<hkbFootIkTransforms>::getCapacity() const;
template int hkArrayBase<hkbHandIkTransforms>::getCapacity() const;
template int hkArrayBase<hkbAnimationBindingWithTriggers const *>::getSize() const;
template int hkArrayBase<hkbAssetBundle const *>::getSize() const;
template int hkArrayBase<hkbFootIkTransforms>::getSize() const;
template int hkArrayBase<hkbHandIkTransforms>::getSize() const;
template hkBool hkStringMap<bool, hkContainerHeapAllocator>::hasKey(char const *) const;
template void hkStringMap<bool, hkContainerHeapAllocator>::insert(char const *, bool);
template void hkArray<hkbAnimationBindingWithTriggers const *, hkContainerHeapAllocator>::pushBack(hkbAnimationBindingWithTriggers const *const &);
template void hkArray<hkbAssetBundle const *, hkContainerHeapAllocator>::pushBack(hkbAssetBundle const *const &);
template void hkArrayBase<hkbAssetBundleStringData>::removeAt(int);
template hkResult hkArray<short, hkContainerHeapAllocator>::reserve(int);
template hkResult hkArray<hkbFootIkTransforms, hkContainerHeapAllocator>::reserve(int);
template hkResult hkArray<hkbHandIkTransforms, hkContainerHeapAllocator>::reserve(int);
template void hkPointerMap<int, bool, hkContainerHeapAllocator>::reserve(int);
template hkResult hkArray<hkbAnimationBindingWithTriggers const *, hkContainerHeapAllocator>::reserveExactly(int);
template hkResult hkArray<hkbAssetBundle const *, hkContainerHeapAllocator>::reserveExactly(int);
template void hkArray<hkbAssetBundleStringData, hkContainerHeapAllocator>::setSize(int);
