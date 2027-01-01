// The inline functions and templates of headers that the original's compiler wrote out for hclCompressibleLinkConstraintSet.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/cloth/cloth/constraint/compressiblelink/hclcompressiblelinkconstraintset.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkArray<hclCompressibleLinkConstraintSet::Link, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclCompressibleLinkConstraintSet::Link>::hkArrayBase();
template hclCompressibleLinkConstraintSet::Link const * hkArrayBase<hclCompressibleLinkConstraintSet::Link>::begin() const;
template int hkArrayBase<hclCompressibleLinkConstraintSet::Link>::getSize() const;
