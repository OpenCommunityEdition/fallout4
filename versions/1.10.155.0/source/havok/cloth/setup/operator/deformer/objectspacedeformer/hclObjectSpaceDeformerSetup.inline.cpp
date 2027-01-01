// The inline functions and templates of headers that the original's compiler wrote out for hclObjectSpaceDeformerSetup.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformer.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template void hkArrayUtil::constructWithCopy<hclObjectSpaceDeformer::FourBlendEntryBlock>(hclObjectSpaceDeformer::FourBlendEntryBlock *, int, hclObjectSpaceDeformer::FourBlendEntryBlock const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hclObjectSpaceDeformer::LocalBlockPNTB>(hclObjectSpaceDeformer::LocalBlockPNTB *, int, hclObjectSpaceDeformer::LocalBlockPNTB const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB>(hclObjectSpaceDeformer::LocalBlockUnpackedPNTB *, int, hclObjectSpaceDeformer::LocalBlockUnpackedPNTB const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hclObjectSpaceDeformer::OneBlendEntryBlock>(hclObjectSpaceDeformer::OneBlendEntryBlock *, int, hclObjectSpaceDeformer::OneBlendEntryBlock const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hclObjectSpaceDeformer::ThreeBlendEntryBlock>(hclObjectSpaceDeformer::ThreeBlendEntryBlock *, int, hclObjectSpaceDeformer::ThreeBlendEntryBlock const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hclObjectSpaceDeformer::TwoBlendEntryBlock>(hclObjectSpaceDeformer::TwoBlendEntryBlock *, int, hclObjectSpaceDeformer::TwoBlendEntryBlock const &, hkTrait::TraitBool<0>);
template hclObjectSpaceDeformer::FourBlendEntryBlock const * hkAddByteOffsetConst<hclObjectSpaceDeformer::FourBlendEntryBlock>(hclObjectSpaceDeformer::FourBlendEntryBlock const *, __int64);
template hclObjectSpaceDeformer::LocalBlockPNTB const * hkAddByteOffsetConst<hclObjectSpaceDeformer::LocalBlockPNTB>(hclObjectSpaceDeformer::LocalBlockPNTB const *, __int64);
template hclObjectSpaceDeformer::LocalBlockUnpackedPNTB const * hkAddByteOffsetConst<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB>(hclObjectSpaceDeformer::LocalBlockUnpackedPNTB const *, __int64);
template hclObjectSpaceDeformer::OneBlendEntryBlock const * hkAddByteOffsetConst<hclObjectSpaceDeformer::OneBlendEntryBlock>(hclObjectSpaceDeformer::OneBlendEntryBlock const *, __int64);
template hclObjectSpaceDeformer::ThreeBlendEntryBlock const * hkAddByteOffsetConst<hclObjectSpaceDeformer::ThreeBlendEntryBlock>(hclObjectSpaceDeformer::ThreeBlendEntryBlock const *, __int64);
template hclObjectSpaceDeformer::TwoBlendEntryBlock const * hkAddByteOffsetConst<hclObjectSpaceDeformer::TwoBlendEntryBlock>(hclObjectSpaceDeformer::TwoBlendEntryBlock const *, __int64);
template hclObjectSpaceDeformer::FourBlendEntryBlock & hkArrayBase<hclObjectSpaceDeformer::FourBlendEntryBlock>::operator[](int);
template hclObjectSpaceDeformer::OneBlendEntryBlock & hkArrayBase<hclObjectSpaceDeformer::OneBlendEntryBlock>::operator[](int);
template hclObjectSpaceDeformer::ThreeBlendEntryBlock & hkArrayBase<hclObjectSpaceDeformer::ThreeBlendEntryBlock>::operator[](int);
template hclObjectSpaceDeformer::TwoBlendEntryBlock & hkArrayBase<hclObjectSpaceDeformer::TwoBlendEntryBlock>::operator[](int);
template void hkArrayBase<hclObjectSpaceDeformer::FourBlendEntryBlock>::_pushBack(hkMemoryAllocator &, hclObjectSpaceDeformer::FourBlendEntryBlock const &);
template void hkArrayBase<hclObjectSpaceDeformer::LocalBlockPNTB>::_pushBack(hkMemoryAllocator &, hclObjectSpaceDeformer::LocalBlockPNTB const &);
template void hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB>::_pushBack(hkMemoryAllocator &, hclObjectSpaceDeformer::LocalBlockUnpackedPNTB const &);
template void hkArrayBase<hclObjectSpaceDeformer::OneBlendEntryBlock>::_pushBack(hkMemoryAllocator &, hclObjectSpaceDeformer::OneBlendEntryBlock const &);
template void hkArrayBase<hclObjectSpaceDeformer::ThreeBlendEntryBlock>::_pushBack(hkMemoryAllocator &, hclObjectSpaceDeformer::ThreeBlendEntryBlock const &);
template void hkArrayBase<hclObjectSpaceDeformer::TwoBlendEntryBlock>::_pushBack(hkMemoryAllocator &, hclObjectSpaceDeformer::TwoBlendEntryBlock const &);
template void hkArray<hclObjectSpaceDeformer::FourBlendEntryBlock, hkContainerHeapAllocator>::pushBack(hclObjectSpaceDeformer::FourBlendEntryBlock const &);
template void hkArray<hclObjectSpaceDeformer::LocalBlockPNTB, hkContainerHeapAllocator>::pushBack(hclObjectSpaceDeformer::LocalBlockPNTB const &);
template void hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB, hkContainerHeapAllocator>::pushBack(hclObjectSpaceDeformer::LocalBlockUnpackedPNTB const &);
template void hkArray<hclObjectSpaceDeformer::OneBlendEntryBlock, hkContainerHeapAllocator>::pushBack(hclObjectSpaceDeformer::OneBlendEntryBlock const &);
template void hkArray<hclObjectSpaceDeformer::ThreeBlendEntryBlock, hkContainerHeapAllocator>::pushBack(hclObjectSpaceDeformer::ThreeBlendEntryBlock const &);
template void hkArray<hclObjectSpaceDeformer::TwoBlendEntryBlock, hkContainerHeapAllocator>::pushBack(hclObjectSpaceDeformer::TwoBlendEntryBlock const &);
