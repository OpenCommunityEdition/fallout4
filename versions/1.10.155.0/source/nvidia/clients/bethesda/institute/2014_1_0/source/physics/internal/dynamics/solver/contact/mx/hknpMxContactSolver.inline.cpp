// The inline functions and templates of headers that the original's compiler wrote out for hknpMxContactSolver.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpMxJacobianSorter;
class __declspec(dllexport) hkVector4f;
class __declspec(dllexport) hkMatrix4f;
struct __declspec(dllexport) hknpContactJacobianCompressedUtil;

#include <xmmintrin.h>
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/header/hkmathheadermxclasses.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/vector/hkhalf8util.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/math/vector/mx/hkmxhalf8.h"
#include "havok/common/base/math/vector/mx/hkmxhalf8f.inl"
#include "havok/common/base/math/vector/mx/hkmxrealf.h"
#include "havok/common/base/math/vector/mx/hkmxsinglef.h"
#include "havok/common/base/math/vector/mx/hkmxunroll.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.inl"
#include "havok/common/base/math/vector/mx/hkmxvectorutil.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactjacobian.h"
#include "havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactsolver.h"
#include "havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactsolver.inl"
#include "havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactsolversetup.h"
#include "havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#include "havok/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/physics/physics/dynamics/solver/hknpsolverstepinfo.h"
#include "havok/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/physics/physics/dynamics/solver/hknpsolvervelocity.inl"
#include "havok/physics/physics/dynamics/solver/mxjacobiansorter/hknpmxjacobiansorter.h"
#include "havok/physics/physics/dynamics/world/modifiermanager/hknpmodifiermanager.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/internal/dynamics/solver/contact/mx/hknpmxcontactjacobian.h"
#include "havok/source/physics/internal/dynamics/solver/contact/mx/hknpmxcontactjacobian.inl"
#include "havok/source/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#include "havok/source/physics/physics/dynamics/simulation/hknpsimulationthreadcontext.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/source/physics/physics/dynamics/world/grid/hknpgrid.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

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
template hknpMxContactJacobianBase<1> const * hkBlockStream<unsigned char>::Reader::advanceAndAccessNext<hknpMxContactJacobianBase<1>>();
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
template void hkMxVectorf<1>::horizontalAdd<3>(hkSimdFloat32 &) const;
template void hkMxVectorf<1>::horizontalAdd<3>(hkVector4f &) const;
template void hkMxVectorf<4>::horizontalAdd<3>(hkVector4f &) const;
template void hkMxVectorf<1>::horizontalAdd<4>(hkVector4f &) const;
template void hkMxVectorf<3>::horizontalAdd<4>(hkVector4f &) const;
template hkSimdFloat32 const hkVector4f::horizontalMax<1>() const;
template hknpCsJacRange const * hknpConstraintSolver::iterateSolveJacobians<hknpCsContactJacRange, void (*)(hknpSimulationThreadContext const &, hknpSolverStepInfo const &, hknpSolverStep const &, hknpCsContactJacRange const *, hknpSolverVelocity *__restrict, hknpSolverVelocity *__restrict, hknpIdxRange const &, hknpIdxRange const &)>(void (*)(hknpSimulationThreadContext const &, hknpSolverStepInfo const &, hknpSolverStep const &, hknpCsContactJacRange const *, hknpSolverVelocity *__restrict, hknpSolverVelocity *__restrict, hknpIdxRange const &, hknpIdxRange const &), hknpSimulationThreadContext const &, hknpSolverStepInfo const &, hknpSolverStep const &, hknpCsJacRange const *, hknpSolverVelocity *__restrict, hknpSolverVelocity *__restrict, hknpIdxRange const &, hknpIdxRange const &);
template void hkVector4f::load<1>(float const *);
template struct Emit<void (*)(hkVector4f *, const hkVector4f *), &hkMxVectorf_Implementation::mulMXV_MXV_MXV<1>>;
template void hkMxVectorf_Implementation::mulSH<2>(hkVector4f *, hkVector4f const &);
template void hkMxVectorf_Implementation::mulSH<3>(hkVector4f *, hkVector4f const &);
template struct Emit<void (*)(hkVector4f *, const hkSimdFloat32 *), &hkMxVectorf_Implementation::mulSHR<1>>;
template void hknpContactJacobianCompressedUtil::pack<2>(hkVector4f const &, hkVector4f const &, hkVector4f *__restrict, int);
template void hkMxHalf8f_Implementation::packH8H<1>(hkVector4f *, hkVector4f const *__restrict, hkVector4f const *__restrict);
template struct Emit<void (*)(hkVector4f *, hkVector4f const *__restrict, hkVector4f const *__restrict), &hkMxHalf8f_Implementation::packH8H<0>>;
template void hknpMxContactJacobianBase<1>::packManifoldAngular<2, 1>(int, int, hkMxVector<1> const &, hkMxVector<1> const &);
template hknpManifoldCollisionCache * hknpGskCollisionCache::promoteTo<hknpManifoldCollisionCache>(int);
template struct Emit<void (*)(const hkVector4f *, hkVector4f &), &hkMxVectorf_Implementation::reduceAddH<1>>;
template struct Emit<void (*)(hkVector4f *), &hkMxHalf8f_Implementation::reducePrecisionH8H<1>>;
template hknpMxContactJacobianBase<1> * hkBlockStream<unsigned char>::Writer::reserve<hknpMxContactJacobianBase<1>>();
template void hkMxVectorUtil::rotateInverseDirection<3>(hkMxVectorf<4> const &, hkMxVectorf<3> const &, hkMxVectorf<3> &);
template void hkMxHalf8<3>::scatter<16>(hkHalf *) const;
template void hkMxHalf8<1>::scatter<32>(hkHalf *) const;
template struct Emit<void (*)(hkVector4f *, const hkVector4f *, const hkVector4f *), &hkMxVectorf_Implementation::setAddH<1>>;
template struct Emit<void (*)(hkVector4f *, const hkVector4f *, const hkVector4f *, const hkVector4f *), &hkMxVectorf_Implementation::setAddMulH<1>>;
template struct Emit<void (*)(hkVector4f *, const hkVector4f *, const hkVector4f *, const hkVector4f &), &hkMxVectorf_Implementation::setAddMulS2H<1>>;
template void hkMxVectorf_Implementation::setAddMulS2H<2>(hkVector4f *, hkVector4f const *, hkVector4f const *, hkVector4f const &);
template void hkMxVectorf_Implementation::setAddMulS2H<3>(hkVector4f *, hkVector4f const *, hkVector4f const *, hkVector4f const &);
template void hkMxVectorf_Implementation::setAddMulS2H<4>(hkVector4f *, hkVector4f const *, hkVector4f const *, hkVector4f const &);
template struct Emit<void (*)(hkVector4f *, const hkSimdFloat32 &), &hkMxVectorf_Implementation::setBCH<1>>;
template struct Emit<void (*)(hkSimdFloat32 *, const hkVector4f &), &hkMxRealf_Implementation::setBCHR<1>>;
template struct Emit<void (*)(hkVector4f *, const hkVector4f *, const hkVector4f *), &hkMxVectorf_Implementation::setCrossH<1>>;
template void hkVector4f::setHorizontalAdd<3>(hkVector4f const &);
template void hkVector4f::setHorizontalAdd<4>(hkVector4f const &);
template struct Emit<void (*)(hkVector4f *, const hkVector4f *, const hkVector4f *), &hkMxVectorf_Implementation::setMulH<1>>;
template void hkMxVectorf_Implementation::setMulH<2>(hkVector4f *, hkVector4f const *, hkVector4f const *);
template void hkMxVectorf_Implementation::setMulH<3>(hkVector4f *, hkVector4f const *, hkVector4f const *);
template void hkMxVectorf_Implementation::setMulSH<2>(hkVector4f *, hkVector4f const *, hkVector4f const &);
template void hkMxVectorf_Implementation::setMulSH<3>(hkVector4f *, hkVector4f const *, hkVector4f const &);
template void hkMxVectorf_Implementation::setMulSH<4>(hkVector4f *, hkVector4f const *, hkVector4f const &);
template void hkMxVectorf<1>::setScalarBroadcast<3>(hkMxVectorf<1> const &);
template void hkVector4f::setSqrtInverse<(hkMathAccuracyMode)2, (hkMathNegSqrtMode)0>(hkVector4f const &);
template struct Emit<void (*)(hkVector4f *, const hkVector4f *, const hkVector4f &), &hkMxVectorf_Implementation::setSubSH<1>>;
template void hkMxVectorf<3>::setVector<1>(hkVector4f const &);
template void hkMxVectorf<3>::setVector<2>(hkVector4f const &);
template void hkMxVectorf<1>::setVector<0>(hkVector4f const &);
template void hkMxVectorf<3>::setVector<0>(hkVector4f const &);
template void hknpSolverVelocity::setVelocities<hkMxVector<1>>(hkMxVector<1> const &, hkMxVector<1> const &, hknpSolverVelocity **);
template void ExportRhs<1>::step<0>() const;
template void hknpSolverVelocity_Implementation::GetAllAction2<hknpSolverVelocity, hkMxVector<1>>::step<0>();
template void hknpSolverVelocity_Implementation::SetVelocitiesAction2<hknpSolverVelocity, hkMxVector<1>>::step<0>();
template void SolverVelocityPointers<1>::step<0>();
template void hkMxUnroller<1, 1, 1>::step<ExportRhs<1>>(ExportRhs<1> &);
template void hkMxUnroller<0, 1, 1>::step<ExportRhs<1>>(ExportRhs<1> &);
template void hkMxUnroller<1, 1, 1>::step<hknpSolverVelocity_Implementation::GetAllAction2<hknpSolverVelocity, hkMxVector<1>>>(hknpSolverVelocity_Implementation::GetAllAction2<hknpSolverVelocity, hkMxVector<1>> &);
template void hkMxUnroller<0, 1, 1>::step<hknpSolverVelocity_Implementation::GetAllAction2<hknpSolverVelocity, hkMxVector<1>>>(hknpSolverVelocity_Implementation::GetAllAction2<hknpSolverVelocity, hkMxVector<1>> &);
template void hkMxUnroller<1, 1, 1>::step<hknpSolverVelocity_Implementation::SetVelocitiesAction2<hknpSolverVelocity, hkMxVector<1>>>(hknpSolverVelocity_Implementation::SetVelocitiesAction2<hknpSolverVelocity, hkMxVector<1>> &);
template void hkMxUnroller<0, 1, 1>::step<hknpSolverVelocity_Implementation::SetVelocitiesAction2<hknpSolverVelocity, hkMxVector<1>>>(hknpSolverVelocity_Implementation::SetVelocitiesAction2<hknpSolverVelocity, hkMxVector<1>> &);
template void hkMxUnroller<1, 1, 1>::step<SolverVelocityPointers<1>>(SolverVelocityPointers<1> &);
template void hkMxUnroller<0, 1, 1>::step<SolverVelocityPointers<1>>(SolverVelocityPointers<1> &);
template void hkVector4f::store<1>(float *) const;
template void hkVector4f::store<3>(float *) const;
template void hkMxHalf8f_Implementation::unpackH8H<1>(hkVector4f const *, hkVector4f *__restrict, hkVector4f *__restrict);
template struct Emit<void (*)(const hkVector4f *, hkVector4f *__restrict, hkVector4f *__restrict), &hkMxHalf8f_Implementation::unpackH8H<0>>;
template hknpMxContactJacobianBase<1> * hkBlockStream<unsigned char>::Writer::write16<hknpMxContactJacobianBase<1>>(hknpMxContactJacobianBase<1> const *__restrict, int);
template void hkMxVectorf<1>::zeroComponent<3>();
template void hkMxVectorf<3>::zeroComponent<3>();
template hknpSolverVelocity_Implementation::GetAllAction2<hknpSolverVelocity, hkMxVector<1>>::GetAllAction2(hknpSolverVelocity const **, hkMxVector<1> &, hkMxVector<1> &, hkMxVector<1> &);
template hknpSolverVelocity_Implementation::SetVelocitiesAction2<hknpSolverVelocity, hkMxVector<1>>::SetVelocitiesAction2(hknpSolverVelocity **, hkMxVector<1> const &, hkMxVector<1> const &);
template SolverVelocityPointers<1>::SolverVelocityPointers();
template VelocitiesForContactPoints<1, 1>::VelocitiesForContactPoints(hknpMxContactJacobianBase<1> const *__restrict, hknpContactSolverTemp *__restrict);
template VelocitiesForContactPoints<1, 0>::VelocitiesForContactPoints(hknpMxContactJacobianBase<1> const *__restrict, hknpContactSolverTemp *__restrict);
template void hkMxVectorf<1>::operator=(hkMxVectorf<1> const &);
template struct EmitConversion<hkPadSpu<hknpSolverVelocity *>, hknpSolverVelocity *>;
template struct Emit<void (hknpMxContactSolverSetup::BuildConfig::*)(), &hknpMxContactSolverSetup::BuildConfig::_resetAvgPoint>;
template hknpContactSolverTemp * hkBlockStream<hknpContactSolverTemp>::Modifier::access();
template void hkMxVectorf<1>::add(hkMxVectorf<1> const &);
template void hkMxVectorf<3>::add(hkMxVectorf<3> const &);
template void hkMxVectorf<1>::addMul(hkMxVectorf<1> const &, hkMxVectorf<1> const &);
template void hkMxVectorf<4>::addMul(hkMxSinglef<4> const &, hkMxSinglef<4> const &);
template hknpContactSolverTemp * hkBlockStream<hknpContactSolverTemp>::Modifier::advanceAndAccessNext(int);
template void hkMxVectorf_Implementation::dotH<1, 3>::apply(hkVector4f const *, hkVector4f const *, hkSimdFloat32 *);
template struct Emit<void (*)(const hkMxVectorf<1> &, hkVector4f &), &hkMxVectorf_Implementation::hAddH<1, 3>::apply>;
template struct Emit<void (*)(const hkMxVectorf<1> &, hkVector4f &), &hkMxVectorf_Implementation::hAddH<1, 4>::apply>;
template void hkMxVectorf_Implementation::hAddH<3, 4>::apply(hkMxVectorf<3> const &, hkVector4f &);
template void hkMxVectorf_Implementation::hAddH<4, 3>::apply(hkMxVectorf<4> const &, hkVector4f &);
template void hkMxVectorf_Implementation::hAddHS<1, 3>::apply(hkMxVectorf<1> const &, hkSimdFloat32 &);
template void hkMxHalf8f_Implementation::scatterH8H<1, 16>::apply(hkVector4f const *, hkHalf *);
template void hkMxHalf8f_Implementation::scatterH8H<1, 32>::apply(hkVector4f const *, hkHalf *);
template void hkMxHalf8f_Implementation::scatterH8H<2, 16>::apply(hkVector4f const *, hkHalf *);
template void hkMxHalf8f_Implementation::scatterH8H<3, 16>::apply(hkVector4f const *, hkHalf *);
template void hkMxHalf8f_Implementation::scatterH8H<0, 16>::apply(hkVector4f const *, hkHalf *);
template void hkMxHalf8f_Implementation::scatterH8H<0, 32>::apply(hkVector4f const *, hkHalf *);
template void hkMxVectorf_Implementation::setScalarBroadcastH<1, 3>::apply(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::zeroCompH<1, 3>::apply(hkVector4f *);
template void hkMxVectorf_Implementation::zeroCompH<2, 3>::apply(hkVector4f *);
template void hkMxVectorf_Implementation::zeroCompH<3, 3>::apply(hkVector4f *);
template void VelocitiesForContactPoints<1, 1>::calcMax(hkVector4f const &, hkSimdFloat32 const &, hkVector4f *);
template void VelocitiesForContactPoints<1, 0>::calcMax(hkVector4f const &, hkSimdFloat32 const &, hkVector4f *);
template struct Emit<int (hknpMxJacobianSorter::MxJacobianElement::*)(unsigned int, hknpMxContactJacobianBase<1> **, hknpMxContactJacobianBase<1> **__restrict), &hknpMxJacobianSorter::MxJacobianElement::checkAndReserveEntry>;
template void VelocitiesForContactPoints<1, 1>::checkOK();
template void VelocitiesForContactPoints<1, 0>::checkOK();
template struct Emit<void (hknpMxJacobianSorter::MxJacobianElement::*)(hknpCsContactJacWriter *), &hknpMxJacobianSorter::MxJacobianElement::flush>;
template int hknpMxContactJacobianBase<1>::getSizeInBytes() const;
template void hkMxVectorf<1>::moveLoad(hkVector4f const *__restrict);
template void hkMxVectorf<3>::moveLoad(hkVector4f const *__restrict);
template void hkMxVectorf<1>::mul(hkMxVectorf<1> const &);
template void hkMxVectorf<1>::mul(hkMxRealf<1> const &);
template void hkMxVectorf<3>::mul(hkMxSinglef<3> const &);
template void hkMxHalf8<1>::pack(hkMxVectorf<1> const &, hkMxVectorf<1> const &);
template void hkMxVectorf<1>::reduceAdd(hkVector4f &) const;
template void hkMxHalf8<1>::reducePrecision(hkMxVectorf<1> &);
template void hkMxVectorf<1>::setAdd(hkMxVectorf<1> const &, hkMxVectorf<1> const &);
template void hkMxVectorf<1>::setAddMul(hkMxVectorf<1> const &, hkMxVectorf<1> const &, hkMxVectorf<1> const &);
template void hkMxVectorf<4>::setAddMul(hkMxVectorf<4> const &, hkMxVectorf<4> const &, hkMxSinglef<4> const &);
template void hkMxVectorf<1>::setAll(hkSimdFloat32 const &);
template void hkMxRealf<1>::setBroadcast(hkVector4f const &);
template void hkMxVectorf<1>::setMul(hkMxVectorf<1> const &, hkMxVectorf<1> const &);
template void hkMxVectorf<3>::setMul(hkMxVectorf<3> const &, hkMxVectorf<3> const &);
template void hkMxVectorf<4>::setMul(hkMxVectorf<4> const &, hkMxSinglef<4> const &);
template void hkMxVectorf<1>::setSub(hkMxVectorf<1> const &, hkMxSinglef<1> const &);
template void hkMxSinglef<3>::setVector(hkVector4f const &);
template struct Emit<void (hkMxVectorf<3>::*)(hkMatrix4f &) const, &hkMxVectorf<3>::storeTransposed4>;
template struct Emit<void (hkMxVectorf<4>::*)(hkMatrix4f &) const, &hkMxVectorf<4>::storeTransposed4>;
template void hknpMxContactJacobianBase<1>::unpackContactPointAngular(int, hkMxVector<1> *__restrict, hkMxVector<1> *__restrict) const;
template void hknpMxContactJacobianBase<1>::unpackManifoldAngular(int, hkMxVector<4> *__restrict, hkMxVector<4> *__restrict) const;
template void VelocitiesForContactPoints<1, 1>::zeroIfFalse(hkVector4fComparison const &, hkSimdFloat32 &);
template void VelocitiesForContactPoints<1, 0>::zeroIfFalse(hkVector4fComparison const &, hkSimdFloat32 &);
template void VelocitiesForContactPoints<1, 1>::zeroSumImpulses();
template void VelocitiesForContactPoints<1, 0>::zeroSumImpulses();
