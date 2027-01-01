// The inline functions and templates of headers that the original's compiler wrote out for hclBonePlanesConstraintSetCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkSimdFloat32;

#include "havok/cloth/cloth/constraint/boneplanes/hclboneplanesconstraintset.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkArray<hclBonePlanesConstraintSet::BonePlane, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclBonePlanesConstraintSet::BonePlane>::hkArrayBase();
template hclBonePlanesConstraintSet::BonePlane const * hkArrayBase<hclBonePlanesConstraintSet::BonePlane>::begin() const;
template int hkArrayBase<hclBonePlanesConstraintSet::BonePlane>::getSize() const;
