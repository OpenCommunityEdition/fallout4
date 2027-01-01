// The inline functions and templates of headers that the original's compiler wrote out for hclObjectSpaceDeformer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformer.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/source/common/base/container/array/hkarray.h"

void (*phkMath_prefetch128)(const void *) = &hkMath::prefetch128;
template hclObjectSpaceDeformer::FourBlendEntryBlock const & hkArrayBase<hclObjectSpaceDeformer::FourBlendEntryBlock>::operator[](int) const;
template hclObjectSpaceDeformer::OneBlendEntryBlock const & hkArrayBase<hclObjectSpaceDeformer::OneBlendEntryBlock>::operator[](int) const;
template hclObjectSpaceDeformer::ThreeBlendEntryBlock const & hkArrayBase<hclObjectSpaceDeformer::ThreeBlendEntryBlock>::operator[](int) const;
template hclObjectSpaceDeformer::TwoBlendEntryBlock const & hkArrayBase<hclObjectSpaceDeformer::TwoBlendEntryBlock>::operator[](int) const;
template int hkArrayBase<hclObjectSpaceDeformer::FourBlendEntryBlock>::getSize() const;
template int hkArrayBase<hclObjectSpaceDeformer::OneBlendEntryBlock>::getSize() const;
template int hkArrayBase<hclObjectSpaceDeformer::ThreeBlendEntryBlock>::getSize() const;
template int hkArrayBase<hclObjectSpaceDeformer::TwoBlendEntryBlock>::getSize() const;
