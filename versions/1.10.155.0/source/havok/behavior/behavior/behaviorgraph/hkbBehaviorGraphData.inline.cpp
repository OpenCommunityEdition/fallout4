// The inline functions and templates of headers that the original's compiler wrote out for hkbBehaviorGraphData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbBehaviorGraphData;
class __declspec(dllexport) hkbVariableValueSet;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/util/hkmemutil.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hkrefvariant.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphdata.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphstringdata.h"
#include "havok/source/behavior/behavior/event/hkbeventinfo.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalue.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalueset.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

template void hkArrayUtil::destruct<hkbEventInfo>(hkbEventInfo *, int, hkTrait::TraitBool<0>);
template void hkMemUtil::memCpyOneAligned<6, 2>(void *, void const *);
template hkArray<hkbVariableBounds, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbEventInfo, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkbVariableBounds>::hkArrayBase();
template hkArrayBase<hkbEventInfo>::hkArrayBase();
template hkRefPtr<hkbBehaviorGraphStringData>::hkRefPtr(hkbBehaviorGraphStringData *);
template hkArray<hkbVariableBounds, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbEventInfo, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbVariableBounds>::~hkArrayBase();
template hkArrayBase<hkbEventInfo>::~hkArrayBase();
template hkRefPtr<hkbBehaviorGraphStringData>::~hkRefPtr();
template void hkRefPtr<hkbBehaviorGraphStringData>::operator=(hkbBehaviorGraphStringData *);
template hkbBehaviorGraphStringData * hkRefPtr<hkbBehaviorGraphStringData>::operator->() const;
template void hkArrayBase<hkbVariableBounds>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbEventInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbEventInfo>::clear();
template void hkArray<hkbVariableBounds, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbEventInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<hkRefVariant>::removeAt(int);
template void hkArrayBase<hkStringPtr>::removeAt(int);
template void hkArrayBase<hkbVariableInfo>::removeAt(int);
template void hkArrayBase<hkbVariableValue>::removeAt(int);
