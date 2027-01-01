// The inline functions and templates of headers that the original's compiler wrote out for hknpConstraintManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraint.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintid.h"

template hknpConstraint * hkAlignedAllocate<hknpConstraint>(int, int, int);
template void hkAlignedDeallocate<hknpConstraint>(hknpConstraint *);
template bool hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>::operator<(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>) const;
template bool hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>::operator>(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>) const;
