// The inline functions and templates of headers that the original's compiler wrote out for hknpBuildJacobiansFromAtoms.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/constraintsolver/constraint/hkpconstraintqueryin.h"
#include "havok/source/physics/constraintsolver/solve/hkpsolverresults.h"

template void * hkAddByteOffsetCpuPtr<void *>(void *, __int64);
template hkPadSpu<hkpConstraintQueryStepInfo const *>::hkPadSpu<hkpConstraintQueryStepInfo const *>();
template void hkPadSpu<hkpConstraintQueryStepInfo const *>::operator=(hkpConstraintQueryStepInfo const *);
template float hkPadSpu<float>::val() const;
template hkpSolverResults * hkPadSpu<hkpSolverResults *>::val() const;
template void * hkPadSpu<void *>::val() const;
