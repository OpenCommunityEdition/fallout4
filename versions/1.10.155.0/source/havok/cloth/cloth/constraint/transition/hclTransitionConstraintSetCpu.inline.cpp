// The inline functions and templates of headers that the original's compiler wrote out for hclTransitionConstraintSetCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclTransitionConstraintInstanceData;

#include "havok/cloth/cloth/constraint/transition/hcltransitionconstraintset.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkArray<hclTransitionConstraintSet::PerParticle, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclTransitionConstraintSet::PerParticle>::hkArrayBase();
template hclTransitionConstraintSet::PerParticle const & hkArrayBase<hclTransitionConstraintSet::PerParticle>::operator[](int) const;
template int hkArrayBase<hclTransitionConstraintSet::PerParticle>::getSize() const;
