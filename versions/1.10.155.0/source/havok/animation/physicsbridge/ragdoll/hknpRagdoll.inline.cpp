// The inline functions and templates of headers that the original's compiler wrote out for hknpRagdoll.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

template void hkMemoryAllocator::_bufFree<int>(void *, int);
template void hkArrayUtil::constructWithArray<hkRefPtr<hkReferencedObject const>>(hkRefPtr<hkReferencedObject const> *, int, hkRefPtr<hkReferencedObject const> const *, hkTrait::TraitBool<0>);
template hkArray<int, hkContainerHeapAllocator> & hkArray<int, hkContainerHeapAllocator>::operator=(hkArray<int, hkContainerHeapAllocator> const &);
template hkArray<int, hkContainerHeapAllocator> & hkArray<int, hkContainerHeapAllocator>::operator=(hkArrayBase<int> const &);
template void hkRefPtr<hkReferencedObject const>::operator=(hkRefPtr<hkReferencedObject const> const &);
template hkResult hkArrayBase<hkRefPtr<hkReferencedObject const>>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<int>::copy(int *, int const *, int);
template void hkArrayBase<hkRefPtr<hkReferencedObject const>>::copy(hkRefPtr<hkReferencedObject const> *, hkRefPtr<hkReferencedObject const> const *, int);
template hkArrayBase<int> & hkArrayBase<int>::copyFromArray(hkMemoryAllocator &, hkArrayBase<int> const &, hkTrait::TraitBool<1>);
