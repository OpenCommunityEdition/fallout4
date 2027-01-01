// The inline functions and templates of headers that the original's compiler wrote out for hkAabbUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/physics/motionstate/hkmotionstate.h"

template hkSimdFloat32 const hkSimdFloat32::getConstant<52>();
template void hkPadSpu<hkMotionState const *>::operator=(hkMotionState const *);
