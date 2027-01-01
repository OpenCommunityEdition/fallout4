// The inline functions and templates of headers that the original's compiler wrote out for hkbBehaviorLoadingUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hkrefvariant.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/animation/mapper/hkaskeletonmapper.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/utilities/utils/hkbassetloader.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template int hkPointerMap<void *, int, hkContainerHeapAllocator>::LoadCast<int>(unsigned __int64);
template unsigned __int64 hkPointerMap<void *, int, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<void *, int, hkContainerHeapAllocator>::StoreCast<void *>(void *);
template void hkArrayUtil::constructWithCopy<hkRefPtr<hkaSkeletonMapper const>>(hkRefPtr<hkaSkeletonMapper const> *, int, hkRefPtr<hkaSkeletonMapper const> const &, hkTrait::TraitBool<0>);
template hkRefPtr<hkaSkeletonMapper const> const * hkAddByteOffsetConst<hkRefPtr<hkaSkeletonMapper const>>(hkRefPtr<hkaSkeletonMapper const> const *, __int64);
template hkRefPtr<hkaSkeletonMapper const>::hkRefPtr(hkRefPtr<hkaSkeletonMapper const> const &);
template hkRefPtr<hkaSkeletonMapper const>::hkRefPtr(hkaSkeletonMapper const *);
template char const *const & hkArrayBase<char const *>::operator[](int) const;
template hkRefVariant & hkArrayBase<hkRefVariant>::operator[](int);
template struct EmitConversion<hkRefPtr<hkbAssetBundle>, hkbAssetBundle *>;
template void hkArrayBase<hkRefPtr<hkaSkeletonMapper const>>::_pushBack(hkMemoryAllocator &, hkRefPtr<hkaSkeletonMapper const> const &);
template int hkArrayBase<hkRefVariant>::getSize() const;
template int hkPointerMap<void *, int, hkContainerHeapAllocator>::getWithDefault(void *, int) const;
template hkBool hkStringMap<int, hkContainerHeapAllocator>::hasKey(char const *) const;
template hkBool hkStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>::hasKey(char const *) const;
template unsigned int hkPointerMap<void *, int, hkContainerHeapAllocator>::insert(void *, int);
template void hkStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>::insert(char const *, hkbBehaviorGraph *);
template void hkArray<hkRefPtr<hkaSkeletonMapper const>, hkContainerHeapAllocator>::pushBack(hkRefPtr<hkaSkeletonMapper const> const &);
template hkResult hkPointerMap<void *, int, hkContainerHeapAllocator>::remove(void *);
template void hkStringMap<int, hkContainerHeapAllocator>::reserve(int);
template void hkRefPtr<hkbAssetBundle>::setAndDontIncrementRefCount(hkbAssetBundle *);
template hkbAssetBundle * hkRefPtr<hkbAssetBundle>::val() const;
