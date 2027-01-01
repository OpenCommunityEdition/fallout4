// The inline functions and templates of headers that the original's compiler wrote out for hclObjectSpaceSkinPNTBOperatorCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformer.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkArray<hclObjectSpaceDeformer::LocalBlockPNTB, hkContainerHeapAllocator>::hkArray();
template hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclObjectSpaceDeformer::LocalBlockPNTB>::hkArrayBase();
template hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB>::hkArrayBase();
template hclObjectSpaceDeformer::LocalBlockPNTB const * hkArrayBase<hclObjectSpaceDeformer::LocalBlockPNTB>::begin() const;
template hclObjectSpaceDeformer::LocalBlockUnpackedPNTB const * hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB>::begin() const;
template int hkArrayBase<hclObjectSpaceDeformer::LocalBlockPNTB>::getSize() const;
