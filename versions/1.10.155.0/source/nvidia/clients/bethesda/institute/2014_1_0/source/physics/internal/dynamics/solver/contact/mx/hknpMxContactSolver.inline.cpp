// The inline functions and templates of headers that the original's compiler wrote out for hknpMxContactSolver.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/math/header/hkmathheadermxclasses.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/mx/hkmxhalf8.h"
#include "havok/common/base/math/vector/mx/hkmxrealf.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactjacobian.h"
#include "havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactsolver.h"
#include "havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#include "havok/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/physics/physics/dynamics/world/modifiermanager/hknpmodifiermanager.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/physics/internal/dynamics/solver/contact/mx/hknpmxcontactjacobian.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolvervelocity.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
void (*phkMath_prefetch128)(const void *) = &hkMath::prefetch128;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
void (*phkHalf8Util_unpackFirstInterleaved)(const hkVector4f &, hkVector4f &) = &hkHalf8Util::unpackFirstInterleaved;
void (*phkHalf8Util_unpackSecondInterleaved)(const hkVector4f &, hkVector4f &) = &hkHalf8Util::unpackSecondInterleaved;
unsigned char (*phkMath_max2_unsigned_char_unsigned_char)(unsigned char, unsigned char) = &hkMath::max2<unsigned char, unsigned char>;
template hknpMxContactJacobianBase<1> const * hkBlockStream<unsigned char>::Reader::access<hknpMxContactJacobianBase<1>>();
template struct Emit<void (*)(hkVector4f *, const hkVector4f *), &hkMxVectorf_Implementation::addMXV_MXV_MXV<1>>;
template void hkMxVectorf_Implementation::addMXV_MXV_MXV<2>(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::addMXV_MXV_MXV<3>(hkVector4f *, hkVector4f const *);
template struct Emit<void (*)(hkVector4f *, const hkVector4f *, const hkVector4f *), &hkMxVectorf_Implementation::addMulH<1>>;
template struct Emit<void (*)(hkVector4f *, const hkVector4f &, const hkVector4f &), &hkMxVectorf_Implementation::addMulMX_SS<1>>;
template void hkMxVectorf_Implementation::addMulMX_SS<2>(hkVector4f *, hkVector4f const &, hkVector4f const &);
template void hkMxVectorf_Implementation::addMulMX_SS<3>(hkVector4f *, hkVector4f const &, hkVector4f const &);
template void hkMxVectorf_Implementation::addMulMX_SS<4>(hkVector4f *, hkVector4f const &, hkVector4f const &);
template hknpMxContactJacobianBase<1> const * hkBlockStream<unsigned char>::Reader::advanceAndAccessNext<hknpMxContactJacobianBase<1>>(int);
template void hkMxVectorf<1>::dot<3>(hkMxVectorf<1> const &, hkMxRealf<1> &) const;
template void hknpSolverVelocity::getAll<hkMxVector<1>>(hknpSolverVelocity const **const, hkMxVector<1> &, hkMxVector<1> &, hkMxVector<1> &);
template hkVector4f const & hkMatrix4f::getColumn<3>() const;
template hkVector4f const & hkVector4f::getConstant<4>();
template hkVector4f const & hkVector4f::getConstant<47>();
template void hkMxVectorf<3>::getVector<1>(hkVector4f &) const;
template void hkMxVectorf<3>::getVector<2>(hkVector4f &) const;
template hkVector4f const & hkMxVectorf<1>::getVector<0>() const;
template void hkMxVectorf<1>::getVector<0>(hkVector4f &) const;
template void hkMxVectorf<3>::getVector<0>(hkVector4f &) const;
template hknpContactSolverTemp * hkAddByteOffset<hknpContactSolverTemp>(hknpContactSolverTemp *, __int64);
template hkHalf * hkAddByteOffset<hkHalf>(hkHalf *, __int64);
template void hkMxVectorf<1>::horizontalAdd<3>(hkVector4f &) const;
template void hkMxVectorf<4>::horizontalAdd<3>(hkVector4f &) const;
template void hkMxVectorf<1>::horizontalAdd<4>(hkVector4f &) const;
template void hkMxVectorf<3>::horizontalAdd<4>(hkVector4f &) const;
template hkSimdFloat32 const hkVector4f::horizontalMax<1>() const;
template void hkVector4f::load<1>(float const *);
template struct Emit<void (*)(hkVector4f *, const hkVector4f *), &hkMxVectorf_Implementation::mulMXV_MXV_MXV<1>>;
template void hkMxVectorf_Implementation::mulSH<2>(hkVector4f *, hkVector4f const &);
template void hkMxVectorf_Implementation::mulSH<3>(hkVector4f *, hkVector4f const &);
template struct Emit<void (*)(hkVector4f *, const hkSimdFloat32 *), &hkMxVectorf_Implementation::mulSHR<1>>;
template void hkMxHalf8f_Implementation::packH8H<1>(hkVector4f *, hkVector4f const *__restrict, hkVector4f const *__restrict);
template struct Emit<void (*)(hkVector4f *, hkVector4f const *__restrict, hkVector4f const *__restrict), &hkMxHalf8f_Implementation::packH8H<0>>;
template struct Emit<void (*)(const hkVector4f *, hkVector4f &), &hkMxVectorf_Implementation::reduceAddH<1>>;
template struct Emit<void (*)(hkVector4f *), &hkMxHalf8f_Implementation::reducePrecisionH8H<1>>;
template void hkMxHalf8<3>::scatter<16>(hkHalf *) const;
template void hkMxHalf8<1>::scatter<32>(hkHalf *) const;
template struct Emit<void (*)(hkVector4f *, const hkVector4f *, const hkVector4f *), &hkMxVectorf_Implementation::setAddH<1>>;
template struct Emit<void (*)(hkVector4f *, const hkVector4f *, const hkVector4f *, const hkVector4f *), &hkMxVectorf_Implementation::setAddMulH<1>>;
template struct Emit<void (*)(hkVector4f *, const hkVector4f *, const hkVector4f *, const hkVector4f &), &hkMxVectorf_Implementation::setAddMulS2H<1>>;
template void hkMxVectorf_Implementation::setAddMulS2H<2>(hkVector4f *, hkVector4f const *, hkVector4f const *, hkVector4f const &);
template void hkMxVectorf_Implementation::setAddMulS2H<3>(hkVector4f *, hkVector4f const *, hkVector4f const *, hkVector4f const &);
template void hkMxVectorf_Implementation::setAddMulS2H<4>(hkVector4f *, hkVector4f const *, hkVector4f const *, hkVector4f const &);
template struct Emit<void (*)(hkVector4f *, const hkSimdFloat32 &), &hkMxVectorf_Implementation::setBCH<1>>;
