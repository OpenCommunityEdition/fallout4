// The inline functions and templates of headers that the original's compiler wrote out for hkbBehaviorLinkingUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefvariant.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/event/hkbeventinfo.h"
#include "havok/source/behavior/behavior/utils/hkbutils.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalue.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkArrayUtil::constructWithCopy<hkbVariableBounds>(hkbVariableBounds *, int, hkbVariableBounds const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkbEventInfo>(hkbEventInfo *, int, hkbEventInfo const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkbVariableInfo>(hkbVariableInfo *, int, hkbVariableInfo const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkbVariableValue>(hkbVariableValue *, int, hkbVariableValue const &, hkTrait::TraitBool<1>);
template hkbEventInfo const * hkAddByteOffsetConst<hkbEventInfo>(hkbEventInfo const *, __int64);
template hkbVariableInfo const * hkAddByteOffsetConst<hkbVariableInfo>(hkbVariableInfo const *, __int64);
template hkArray<hkbUtils::NodeBehaviorPair, hkContainerHeapAllocator>::hkArray<hkbUtils::NodeBehaviorPair, hkContainerHeapAllocator>();
template hkArray<hkbUtils::NodeBehaviorPair, hkContainerHeapAllocator>::~hkArray<hkbUtils::NodeBehaviorPair, hkContainerHeapAllocator>();
template hkBool hkEnum<hkbVariableInfo::VariableType, signed char>::operator==(hkbVariableInfo::VariableType) const;
template hkbVariableBounds const & hkArrayBase<hkbVariableBounds>::operator[](int) const;
template hkBool const & hkArrayBase<hkBool>::operator[](int) const;
template hkRefVariant const & hkArrayBase<hkRefVariant>::operator[](int) const;
template void hkArrayBase<float>::_pushBack(hkMemoryAllocator &, float const &);
template void hkArrayBase<hkbVariableBounds>::_pushBack(hkMemoryAllocator &, hkbVariableBounds const &);
template void hkArrayBase<hkbEventInfo>::_pushBack(hkMemoryAllocator &, hkbEventInfo const &);
template void hkArrayBase<hkbVariableInfo>::_pushBack(hkMemoryAllocator &, hkbVariableInfo const &);
template void hkArrayBase<hkbVariableValue>::_pushBack(hkMemoryAllocator &, hkbVariableValue const &);
template hkResult hkArrayBase<hkbUtils::NodeBehaviorPair>::_reserve(hkMemoryAllocator &, int);
template void hkArray<hkbUtils::NodeBehaviorPair, hkContainerHeapAllocator>::clearAndDeallocate();
template Dummy * hkStringMap<int, hkContainerHeapAllocator>::findOrInsertKey(char const *, int);
template int hkArrayBase<hkbVariableBounds>::getCapacity() const;
template int hkArrayBase<hkbEventInfo>::getCapacity() const;
template int hkArrayBase<hkbVariableInfo>::getCapacity() const;
template int hkArrayBase<hkbVariableBounds>::getSize() const;
template void hkArray<float, hkContainerHeapAllocator>::pushBack(float const &);
template void hkArray<hkbUtils::NodeBehaviorPair, hkContainerHeapAllocator>::pushBack(hkbUtils::NodeBehaviorPair const &);
template void hkArray<hkbVariableBounds, hkContainerHeapAllocator>::pushBack(hkbVariableBounds const &);
template void hkArray<hkbEventInfo, hkContainerHeapAllocator>::pushBack(hkbEventInfo const &);
template void hkArray<hkbVariableInfo, hkContainerHeapAllocator>::pushBack(hkbVariableInfo const &);
template void hkArray<hkbVariableValue, hkContainerHeapAllocator>::pushBack(hkbVariableValue const &);
template hkResult hkArray<hkbUtils::NodeBehaviorPair, hkContainerHeapAllocator>::reserve(int);
