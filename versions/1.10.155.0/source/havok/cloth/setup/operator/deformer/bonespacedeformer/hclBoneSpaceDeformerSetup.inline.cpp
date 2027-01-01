// The inline functions and templates of headers that the original's compiler wrote out for hclBoneSpaceDeformerSetup.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/cloth/cloth/operator/deformer/bonespacedeformer/hclbonespacedeformer.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template void hkArrayUtil::constructWithCopy<hclBoneSpaceDeformer::FourBlendEntryBlock>(hclBoneSpaceDeformer::FourBlendEntryBlock *, int, hclBoneSpaceDeformer::FourBlendEntryBlock const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hclBoneSpaceDeformer::LocalBlockPNTB>(hclBoneSpaceDeformer::LocalBlockPNTB *, int, hclBoneSpaceDeformer::LocalBlockPNTB const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB>(hclBoneSpaceDeformer::LocalBlockUnpackedPNTB *, int, hclBoneSpaceDeformer::LocalBlockUnpackedPNTB const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hclBoneSpaceDeformer::OneBlendEntryBlock>(hclBoneSpaceDeformer::OneBlendEntryBlock *, int, hclBoneSpaceDeformer::OneBlendEntryBlock const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hclBoneSpaceDeformer::ThreeBlendEntryBlock>(hclBoneSpaceDeformer::ThreeBlendEntryBlock *, int, hclBoneSpaceDeformer::ThreeBlendEntryBlock const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hclBoneSpaceDeformer::TwoBlendEntryBlock>(hclBoneSpaceDeformer::TwoBlendEntryBlock *, int, hclBoneSpaceDeformer::TwoBlendEntryBlock const &, hkTrait::TraitBool<0>);
template hclBoneSpaceDeformer::FourBlendEntryBlock const * hkAddByteOffsetConst<hclBoneSpaceDeformer::FourBlendEntryBlock>(hclBoneSpaceDeformer::FourBlendEntryBlock const *, __int64);
template hclBoneSpaceDeformer::LocalBlockPNTB const * hkAddByteOffsetConst<hclBoneSpaceDeformer::LocalBlockPNTB>(hclBoneSpaceDeformer::LocalBlockPNTB const *, __int64);
template hclBoneSpaceDeformer::LocalBlockUnpackedPNTB const * hkAddByteOffsetConst<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB>(hclBoneSpaceDeformer::LocalBlockUnpackedPNTB const *, __int64);
template hclBoneSpaceDeformer::OneBlendEntryBlock const * hkAddByteOffsetConst<hclBoneSpaceDeformer::OneBlendEntryBlock>(hclBoneSpaceDeformer::OneBlendEntryBlock const *, __int64);
template hclBoneSpaceDeformer::ThreeBlendEntryBlock const * hkAddByteOffsetConst<hclBoneSpaceDeformer::ThreeBlendEntryBlock>(hclBoneSpaceDeformer::ThreeBlendEntryBlock const *, __int64);
template hclBoneSpaceDeformer::TwoBlendEntryBlock const * hkAddByteOffsetConst<hclBoneSpaceDeformer::TwoBlendEntryBlock>(hclBoneSpaceDeformer::TwoBlendEntryBlock const *, __int64);




template hclBoneSpaceDeformer::FourBlendEntryBlock & hkArrayBase<hclBoneSpaceDeformer::FourBlendEntryBlock>::operator[](int);
template hclBoneSpaceDeformer::OneBlendEntryBlock & hkArrayBase<hclBoneSpaceDeformer::OneBlendEntryBlock>::operator[](int);
template hclBoneSpaceDeformer::ThreeBlendEntryBlock & hkArrayBase<hclBoneSpaceDeformer::ThreeBlendEntryBlock>::operator[](int);
template hclBoneSpaceDeformer::TwoBlendEntryBlock & hkArrayBase<hclBoneSpaceDeformer::TwoBlendEntryBlock>::operator[](int);

template void hkArrayBase<hclBoneSpaceDeformer::FourBlendEntryBlock>::_pushBack(hkMemoryAllocator &, hclBoneSpaceDeformer::FourBlendEntryBlock const &);
template void hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNTB>::_pushBack(hkMemoryAllocator &, hclBoneSpaceDeformer::LocalBlockPNTB const &);
template void hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB>::_pushBack(hkMemoryAllocator &, hclBoneSpaceDeformer::LocalBlockUnpackedPNTB const &);
template void hkArrayBase<hclBoneSpaceDeformer::OneBlendEntryBlock>::_pushBack(hkMemoryAllocator &, hclBoneSpaceDeformer::OneBlendEntryBlock const &);
template void hkArrayBase<hclBoneSpaceDeformer::ThreeBlendEntryBlock>::_pushBack(hkMemoryAllocator &, hclBoneSpaceDeformer::ThreeBlendEntryBlock const &);
template void hkArrayBase<hclBoneSpaceDeformer::TwoBlendEntryBlock>::_pushBack(hkMemoryAllocator &, hclBoneSpaceDeformer::TwoBlendEntryBlock const &);


template void hkArray<hclBoneSpaceDeformer::FourBlendEntryBlock, hkContainerHeapAllocator>::pushBack(hclBoneSpaceDeformer::FourBlendEntryBlock const &);
template void hkArray<hclBoneSpaceDeformer::LocalBlockPNTB, hkContainerHeapAllocator>::pushBack(hclBoneSpaceDeformer::LocalBlockPNTB const &);
template void hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, hkContainerHeapAllocator>::pushBack(hclBoneSpaceDeformer::LocalBlockUnpackedPNTB const &);
template void hkArray<hclBoneSpaceDeformer::OneBlendEntryBlock, hkContainerHeapAllocator>::pushBack(hclBoneSpaceDeformer::OneBlendEntryBlock const &);
template void hkArray<hclBoneSpaceDeformer::ThreeBlendEntryBlock, hkContainerHeapAllocator>::pushBack(hclBoneSpaceDeformer::ThreeBlendEntryBlock const &);
template void hkArray<hclBoneSpaceDeformer::TwoBlendEntryBlock, hkContainerHeapAllocator>::pushBack(hclBoneSpaceDeformer::TwoBlendEntryBlock const &);
