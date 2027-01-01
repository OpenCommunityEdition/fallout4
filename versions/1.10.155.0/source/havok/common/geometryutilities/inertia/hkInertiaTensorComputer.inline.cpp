// The inline functions and templates of headers that the original's compiler wrote out for hkInertiaTensorComputer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/types/hktrait.h"

template void hkArrayUtil::construct<hkSimdFloat32>(hkSimdFloat32 *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkSimdFloat32>(hkSimdFloat32 *, int, hkTrait::TraitBool<0>);
