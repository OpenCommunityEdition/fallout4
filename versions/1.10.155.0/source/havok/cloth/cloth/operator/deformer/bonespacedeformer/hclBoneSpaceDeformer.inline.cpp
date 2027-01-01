// The inline functions and templates of headers that the original's compiler wrote out for hclBoneSpaceDeformer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/cloth/cloth/operator/deformer/bonespacedeformer/hclbonespacedeformer.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hclBoneSpaceDeformer::FourBlendEntryBlock const & hkArrayBase<hclBoneSpaceDeformer::FourBlendEntryBlock>::operator[](int) const;
template hclBoneSpaceDeformer::OneBlendEntryBlock const & hkArrayBase<hclBoneSpaceDeformer::OneBlendEntryBlock>::operator[](int) const;
template hclBoneSpaceDeformer::ThreeBlendEntryBlock const & hkArrayBase<hclBoneSpaceDeformer::ThreeBlendEntryBlock>::operator[](int) const;
template hclBoneSpaceDeformer::TwoBlendEntryBlock const & hkArrayBase<hclBoneSpaceDeformer::TwoBlendEntryBlock>::operator[](int) const;
template int hkArrayBase<hclBoneSpaceDeformer::FourBlendEntryBlock>::getSize() const;
template int hkArrayBase<hclBoneSpaceDeformer::OneBlendEntryBlock>::getSize() const;
template int hkArrayBase<hclBoneSpaceDeformer::ThreeBlendEntryBlock>::getSize() const;
template int hkArrayBase<hclBoneSpaceDeformer::TwoBlendEntryBlock>::getSize() const;
