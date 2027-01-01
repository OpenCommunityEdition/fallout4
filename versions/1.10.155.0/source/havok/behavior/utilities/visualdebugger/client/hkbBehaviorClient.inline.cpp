// The inline functions and templates of headers that the original's compiler wrote out for hkbBehaviorClient.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkRemoteObjectClientSideListener;

#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/visualize/process/hkremoteobjectprocess.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template hkReferencedObject * hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator>::LoadCast<hkReferencedObject *>(unsigned __int64);
template unsigned __int64 hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator>::StoreCast<unsigned short>(unsigned short);
template unsigned __int64 hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator>::StoreCast<hkReferencedObject *>(hkReferencedObject *);
template hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator>::hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator>();
template hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator>::~hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator>();
template void * hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator>::operator new(unsigned __int64);
template void hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator>::operator delete(void *, unsigned __int64);
template void hkEnum<hkbVariableInfo::VariableType, unsigned char>::operator=(hkbVariableInfo::VariableType);
template hkReferencedObject * hkPointerMapCast<hkReferencedObject *, unsigned __int64>::LoadCast(unsigned __int64);
template void hkArrayBase<hkStringPtr>::_append(hkMemoryAllocator &, hkStringPtr const *, int);
template void hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator>::clear();
template hkReferencedObject * hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator>::getWithDefault(unsigned short, hkReferencedObject *) const;
template unsigned int hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator>::insert(unsigned short, hkReferencedObject *);
