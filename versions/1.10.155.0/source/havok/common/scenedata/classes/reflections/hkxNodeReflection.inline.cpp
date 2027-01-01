// The inline functions and templates of headers that the original's compiler wrote out for hkxNodeReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkxNode;

#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"


template void hkArrayUtil::destruct<hkRefPtr<hkxNode>>(hkRefPtr<hkxNode> *, int, hkTrait::TraitBool<0>);

template hkArray<hkRefPtr<hkxNode>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);

template hkArrayBase<hkRefPtr<hkxNode>>::hkArrayBase(hkFinishLoadedObjectFlag);

template hkArray<hkRefPtr<hkxNode>, hkContainerHeapAllocator>::~hkArray();

template hkArrayBase<hkRefPtr<hkxNode>>::~hkArrayBase();
template hkRefPtr<hkxNode>::~hkRefPtr();
template void hkRefPtr<hkxNode>::operator delete(void *, unsigned __int64);

template void hkArrayBase<hkRefPtr<hkxNode>>::_clearAndDeallocate(hkMemoryAllocator &);

template void hkArrayBase<hkRefPtr<hkxNode>>::clear();

template void hkArray<hkRefPtr<hkxNode>, hkContainerHeapAllocator>::clearAndDeallocate();

template int hkArrayBase<hkRefPtr<hkxNode>>::getCapacity() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkxNode::AnnotationData(a0); }
#pragma inline_depth()
