// The inline functions and templates of headers that the original's compiler wrote out for hclObjectSpaceSkinPNOperatorCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformer.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkArray<hclObjectSpaceDeformer::LocalBlockPN, hkContainerHeapAllocator>::hkArray();
template hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPN, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclObjectSpaceDeformer::LocalBlockPN>::hkArrayBase();
template hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPN>::hkArrayBase();
template hclObjectSpaceDeformer::LocalBlockPN const * hkArrayBase<hclObjectSpaceDeformer::LocalBlockPN>::begin() const;
template hclObjectSpaceDeformer::LocalBlockUnpackedPN const * hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPN>::begin() const;
template int hkArrayBase<hclObjectSpaceDeformer::LocalBlockPN>::getSize() const;
