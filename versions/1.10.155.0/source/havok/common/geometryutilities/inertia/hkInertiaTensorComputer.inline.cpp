// The inline functions and templates of headers that the original's compiler wrote out for hkInertiaTensorComputer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/geometryutilities/inertia/hkinertiatensorcomputer.h"

template void hkArrayUtil::construct<hkSimdFloat32>(hkSimdFloat32 *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkMassElement>(hkMassElement *, int, hkMassElement const &, hkTrait::TraitBool<0>);

#ifdef BETAVERSION
template void hkArrayUtil::destruct<hkSimdFloat32>(hkSimdFloat32 *, int, hkTrait::TraitBool<0>);
template hkSimdFloat32 const hkSimdFloat32::getConstant<53>();
#endif
