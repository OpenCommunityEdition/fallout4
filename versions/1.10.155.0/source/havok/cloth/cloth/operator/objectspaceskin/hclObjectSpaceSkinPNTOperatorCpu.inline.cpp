// The inline functions and templates of headers that the original's compiler wrote out for hclObjectSpaceSkinPNTOperatorCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformer.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkArray<hclObjectSpaceDeformer::LocalBlockPNT, hkContainerHeapAllocator>::hkArray();
template hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNT, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclObjectSpaceDeformer::LocalBlockPNT>::hkArrayBase();
template hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPNT>::hkArrayBase();
template hclObjectSpaceDeformer::LocalBlockPNT const * hkArrayBase<hclObjectSpaceDeformer::LocalBlockPNT>::begin() const;
template hclObjectSpaceDeformer::LocalBlockUnpackedPNT const * hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPNT>::begin() const;
template int hkArrayBase<hclObjectSpaceDeformer::LocalBlockPNT>::getSize() const;
