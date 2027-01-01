// The inline functions and templates of headers that the original's compiler wrote out for hclCompressibleLinkConstraintSetReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclCompressibleLinkConstraintSet;

#include "havok/cloth/cloth/constraint/compressiblelink/hclcompressiblelinkconstraintset.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hclCompressibleLinkConstraintSet::Link>(hclCompressibleLinkConstraintSet::Link *, int, hkTrait::TraitBool<0>);
template hkArray<hclCompressibleLinkConstraintSet::Link, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclCompressibleLinkConstraintSet::Link>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hclCompressibleLinkConstraintSet::Link, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclCompressibleLinkConstraintSet::Link>::~hkArrayBase();
template void hkArrayBase<hclCompressibleLinkConstraintSet::Link>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclCompressibleLinkConstraintSet::Link>::clear();
template void hkArray<hclCompressibleLinkConstraintSet::Link, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclCompressibleLinkConstraintSet::Link>::getCapacity() const;
