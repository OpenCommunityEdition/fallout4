// The inline functions and templates of headers that the original's compiler wrote out for hknpConstraintManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraint.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintid.h"

template hknpConstraint * hkAlignedAllocate<hknpConstraint>(int, int, int);
template void hkAlignedDeallocate<hknpConstraint>(hknpConstraint *);
template bool hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>::operator<(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>) const;
template bool hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>::operator>(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>) const;

#ifdef BETAVERSION
unsigned int (*phkMath_min2_unsigned_int_unsigned_int)(unsigned int, unsigned int) = &hkMath::min2<unsigned int, unsigned int>;
hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> (*phkMath_min2_hkHandle_unsigned_int_2147483647_hknpConstraintIdDiscriminant_unsigned_int)(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>, unsigned int) = &hkMath::min2<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>, unsigned int>;
hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> (*phkMath_max2_hkHandle_unsigned_int_2147483647_hknpConstraintIdDiscriminant_unsigned_int)(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>, unsigned int) = &hkMath::max2<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>, unsigned int>;
#endif
