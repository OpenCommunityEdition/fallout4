// The inline functions and templates of headers that the original's compiler wrote out for hclObjectSpaceSkinPOperatorCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformer.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkArray<hclObjectSpaceDeformer::LocalBlockP, hkContainerHeapAllocator>::hkArray();
template hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedP, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclObjectSpaceDeformer::LocalBlockP>::hkArrayBase();
template hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedP>::hkArrayBase();
template hclObjectSpaceDeformer::FourBlendEntryBlock const * hkArrayBase<hclObjectSpaceDeformer::FourBlendEntryBlock>::begin() const;
template hclObjectSpaceDeformer::LocalBlockP const * hkArrayBase<hclObjectSpaceDeformer::LocalBlockP>::begin() const;
template hclObjectSpaceDeformer::LocalBlockUnpackedP const * hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedP>::begin() const;
template hclObjectSpaceDeformer::OneBlendEntryBlock const * hkArrayBase<hclObjectSpaceDeformer::OneBlendEntryBlock>::begin() const;
template hclObjectSpaceDeformer::ThreeBlendEntryBlock const * hkArrayBase<hclObjectSpaceDeformer::ThreeBlendEntryBlock>::begin() const;
template hclObjectSpaceDeformer::TwoBlendEntryBlock const * hkArrayBase<hclObjectSpaceDeformer::TwoBlendEntryBlock>::begin() const;
template int hkArrayBase<hclObjectSpaceDeformer::LocalBlockP>::getSize() const;
