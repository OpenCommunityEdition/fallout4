// The inline functions and templates of headers that the original's compiler wrote out for hclStretchLinkConstraintSet.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/cloth/cloth/constraint/stretchlink/hclstretchlinkconstraintset.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkArray<hclStretchLinkConstraintSet::Link, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclStretchLinkConstraintSet::Link>::hkArrayBase();
template hclStretchLinkConstraintSet::Link const * hkArrayBase<hclStretchLinkConstraintSet::Link>::begin() const;
template int hkArrayBase<hclStretchLinkConstraintSet::Link>::getSize() const;
