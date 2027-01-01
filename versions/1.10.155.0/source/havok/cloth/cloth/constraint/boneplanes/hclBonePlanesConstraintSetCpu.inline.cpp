// The inline functions and templates of headers that the original's compiler wrote out for hclBonePlanesConstraintSetCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkSimdFloat32;

#include "havok/cloth/cloth/constraint/boneplanes/hclboneplanesconstraintset.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"
#include "havok/source/common/base/container/array/hkarray.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template hkArray<hclBonePlanesConstraintSet::BonePlane, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclBonePlanesConstraintSet::BonePlane>::hkArrayBase();
template hclBonePlanesConstraintSet::BonePlane const * hkArrayBase<hclBonePlanesConstraintSet::BonePlane>::begin() const;
template int hkArrayBase<hclBonePlanesConstraintSet::BonePlane>::getSize() const;
template struct Emit<void (hclConstraintSet::EmptyFunctor::*)(const hkVector4f &), &hclConstraintSet::EmptyFunctor::updateVelocity>;
