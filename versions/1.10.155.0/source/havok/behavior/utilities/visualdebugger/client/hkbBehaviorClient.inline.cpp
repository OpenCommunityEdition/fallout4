// The inline functions and templates of headers that the original's compiler wrote out for hkbBehaviorClient.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkRemoteObjectClientSideListener;

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/visualize/process/hkremoteobjectprocess.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphdata.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkReferencedObject * hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator>::LoadCast<hkReferencedObject *>(unsigned __int64);
template unsigned __int64 hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator>::StoreCast<unsigned short>(unsigned short);
template unsigned __int64 hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator>::StoreCast<hkReferencedObject *>(hkReferencedObject *);
template void hkArrayUtil::constructWithCopy<hkRefPtr<hkbBehaviorGraph>>(hkRefPtr<hkbBehaviorGraph> *, int, hkRefPtr<hkbBehaviorGraph> const &, hkTrait::TraitBool<0>);
template hkRefPtr<hkbBehaviorGraph> const * hkAddByteOffsetConst<hkRefPtr<hkbBehaviorGraph>>(hkRefPtr<hkbBehaviorGraph> const *, __int64);
template hkArray<hkRefPtr<hkbBehaviorGraph>, hkContainerHeapAllocator>::hkArray<hkRefPtr<hkbBehaviorGraph>, hkContainerHeapAllocator>();
template hkArrayBase<hkRefPtr<hkbBehaviorGraph>>::hkArrayBase<hkRefPtr<hkbBehaviorGraph>>();
template hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator>::hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator>();
template hkRefPtr<hkbBehaviorGraphData>::hkRefPtr<hkbBehaviorGraphData>();
template hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator>::~hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator>();
template void * hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator>::operator new(unsigned __int64);
template void hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator>::operator delete(void *, unsigned __int64);
template void hkEnum<hkbVariableInfo::VariableType, unsigned char>::operator=(hkbVariableInfo::VariableType);
template void hkRefPtr<hkbBehaviorGraphData>::operator=(hkRefPtr<hkbBehaviorGraphData> const &);
template hkReferencedObject * hkPointerMapCast<hkReferencedObject *, unsigned __int64>::LoadCast(unsigned __int64);
template void hkArrayBase<hkStringPtr>::_append(hkMemoryAllocator &, hkStringPtr const *, int);
template void hkArrayBase<hkRefPtr<hkbBehaviorGraph>>::_pushBack(hkMemoryAllocator &, hkRefPtr<hkbBehaviorGraph> const &);
template void hkArray<hkStringPtr, hkContainerHeapAllocator>::append(hkStringPtr const *, int);
template void hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator>::clear();
template hkReferencedObject * hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator>::getWithDefault(unsigned short, hkReferencedObject *) const;
template unsigned int hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator>::insert(unsigned short, hkReferencedObject *);
template void hkArray<hkRefPtr<hkbBehaviorGraph>, hkContainerHeapAllocator>::pushBack(hkRefPtr<hkbBehaviorGraph> const &);
