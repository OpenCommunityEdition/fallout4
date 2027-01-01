// The inline functions and templates of headers that the original's compiler wrote out for hclTransitionConstraintSetCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclTransitionConstraintInstanceData;

#include <xmmintrin.h>
#include "havok/cloth/cloth/constraint/transition/hcltransitionconstraintset.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template hkArray<hclTransitionConstraintSet::PerParticle, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclTransitionConstraintSet::PerParticle>::hkArrayBase();
template hclTransitionConstraintSet::PerParticle const & hkArrayBase<hclTransitionConstraintSet::PerParticle>::operator[](int) const;
template int hkArrayBase<hclTransitionConstraintSet::PerParticle>::getSize() const;

template struct Emit<void (hclConstraintSet::EmptyFunctor::*)(const hkVector4f &), &hclConstraintSet::EmptyFunctor::updateVelocity>;
