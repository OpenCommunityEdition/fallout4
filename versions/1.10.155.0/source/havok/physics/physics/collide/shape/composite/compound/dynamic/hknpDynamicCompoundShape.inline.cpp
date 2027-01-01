// The inline functions and templates of headers that the original's compiler wrote out for hknpDynamicCompoundShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"

template void hkRefPtr<hknpShape const>::operator=(hkRefPtr<hknpShape const> const &);

#ifdef BETAVERSION
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
#endif
