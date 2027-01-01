// The inline functions and templates of headers that the original's compiler wrote out for hclBoneSpaceSkinPNTBOperatorCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/cloth/cloth/operator/deformer/bonespacedeformer/hclbonespacedeformer.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkArray<hclBoneSpaceDeformer::LocalBlockPNTB, hkContainerHeapAllocator>::hkArray();
template hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNTB>::hkArrayBase();
template hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB>::hkArrayBase();
template hclBoneSpaceDeformer::LocalBlockPNTB const * hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNTB>::begin() const;
template hclBoneSpaceDeformer::LocalBlockUnpackedPNTB const * hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB>::begin() const;
template int hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNTB>::getSize() const;
