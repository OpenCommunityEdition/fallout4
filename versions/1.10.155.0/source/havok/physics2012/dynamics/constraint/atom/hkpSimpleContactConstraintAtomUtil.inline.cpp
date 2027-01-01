// The inline functions and templates of headers that the original's compiler wrote out for hkpSimpleContactConstraintAtomUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#endif

#ifdef BETAVERSION
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template void hkEnum<hkpConstraintAtom::AtomType, unsigned short>::operator=(hkpConstraintAtom::AtomType);
#endif
