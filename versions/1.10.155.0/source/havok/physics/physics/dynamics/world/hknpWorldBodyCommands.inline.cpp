// The inline functions and templates of headers that the original's compiler wrote out for hknpWorldBodyCommands.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/math/vector/hkvector4f.h"
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/hknptypes.h"
#endif

template unsigned int hkVector4f::allExactlyEqualZero<3>() const;

#ifdef BETAVERSION
template void hkArrayUtil::construct<hknpBodyIdPair>(hknpBodyIdPair *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>>(hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> *, int, hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hknpBodyIdPair>(hknpBodyIdPair *, int, hknpBodyIdPair const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpBodyIdPair>(hknpBodyIdPair *, int, hkTrait::TraitBool<1>);
template hkSimdFloat32 const hkSimdFloat32::getConstant<36>();
template hkVector4f const & hkVector4f::getConstant<49>();
#endif
