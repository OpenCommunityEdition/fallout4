// The inline functions and templates of headers that the original's compiler wrote out for hknpConstraintAtomSolver.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpAtomSolverForceClippedCommand;
class __declspec(dllexport) hknpInternalCommand;
class __declspec(dllexport) hkpSolverResults;
class __declspec(dllexport) hkMatrix3f;
class __declspec(dllexport) hknpConstraintManager;
namespace hkBlockStreamBase { class __declspec(dllexport) Modifier; }
class __declspec(dllexport) hknpSimulationThreadContext;
class __declspec(dllexport) hkp2AngJacobian;
class __declspec(dllexport) hkpDeformableLinSchema;
class __declspec(dllexport) hkpStableBallSocketSchema;
class __declspec(dllexport) hkpStableStiffSpringSchema;
class __declspec(dllexport) hkpDeformableAngSchema;
class __declspec(dllexport) hkp2Lin2AngJacobian;
class __declspec(dllexport) hkpStableAngularSchema3d;
class __declspec(dllexport) hknpSolverVelocity;
class __declspec(dllexport) hkpJacobianShiftSolverResultsPointerSchema;
class __declspec(dllexport) hkp1Lin2AngJacobian;
class __declspec(dllexport) hkpJacobianSchema;
class __declspec(dllexport) hkMatrix4f;
class __declspec(dllexport) hkQTransformf;
class __declspec(dllexport) hkSimdFloat32;

#include <xmmintrin.h>
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/container/blockstream/hkblockstreambaseiterators.h"
#include "havok/common/base/container/commandstream/hkcommandstream.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/qtransform/hkqtransformf.h"
#include "havok/common/base/math/symmetricmatrix/hksymmetricmatrix3.h"
#include "havok/common/base/math/symmetricmatrix/hksymmetricmatrix3util.h"
#include "havok/common/base/math/vector/hkhalf8util.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/physics/constraint/export/hkpsolverexport.inl"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianschema.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianshiftsolverresultspointerschema.h"
#include "havok/physics/constraintsolver/jacobian/hkpstableschemas.h"
#include "havok/physics/constraintsolver/solve/hkpsolverresults.h"
#include "havok/physics/physics/dynamics/constraint/hknpconstraintmanager.h"
#include "havok/physics/physics/dynamics/simulation/hknpsimulationthreadcontext.h"
#include "havok/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/physics/physics/dynamics/solver/hknpsolverstepinfo.h"
#include "havok/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/physics/physics/dynamics/world/commands/hknpinternalcommands.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaseiterators.h"
#include "havok/source/common/base/math/symmetricmatrix/hksymmetricmatrix3.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/constraintsolver/solve/hkpsolverelemtemp.h"
#include "havok/source/physics/constraintsolver/solve/hkpsolverresults.h"
#include "havok/source/physics/internal/dynamics/solver/constraintatom/hknpconstraintatomsolversetup.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraint.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintid.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintmanager.h"
#include "havok/source/physics/physics/dynamics/simulation/hknpsimulationthreadcontext.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/source/physics/physics/dynamics/world/grid/hknpgrid.h"
#include "havok/source/common/base/container/commandstream/hkcommandstream.h"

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
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template int * hkBlockStream<unsigned char>::Modifier::access<int>();
template int const * hkBlockStream<unsigned char>::Reader::access<int>();
template hkpJacobianSchema const * hkBlockStream<unsigned char>::Reader::access<hkpJacobianSchema>();
template hkpSolverElemTemp * hkBlockStream<unsigned char>::Modifier::advanceAndAccessNext<hkpSolverElemTemp>(int);
template hkpSolverElemTemp const * hkBlockStream<unsigned char>::Reader::advanceAndAccessNext<hkpSolverElemTemp>(int);
template hkpJacobianSchema const * hkBlockStream<unsigned char>::Reader::advanceAndAccessNext<hkpJacobianSchema>(int);
template hkVector4f const & hkMatrix4f::getColumn<1>() const;
template hkVector4f const & hkMatrix4f::getColumn<2>() const;
template hkVector4f const & hkMatrix4f::getColumn<0>() const;
template hkpSolverResults * hkAddByteOffset<hkpSolverResults>(hkpSolverResults *, __int64);
template hknpJacobianHeaderSchema const * hkAddByteOffsetConst<hknpJacobianHeaderSchema>(hknpJacobianHeaderSchema const *, __int64);
template hknpCsJacRange const * hknpConstraintSolver::iterateSolveJacobians<hknpCsAtomJacRange, void (*)(hknpSimulationThreadContext const &, hknpSolverStepInfo const &, hknpSolverStep const &, hknpCsAtomJacRange const *, hknpSolverVelocity *__restrict, hknpSolverVelocity *__restrict, hknpIdxRange const &, hknpIdxRange const &)>(void (*)(hknpSimulationThreadContext const &, hknpSolverStepInfo const &, hknpSolverStep const &, hknpCsAtomJacRange const *, hknpSolverVelocity *__restrict, hknpSolverVelocity *__restrict, hknpIdxRange const &, hknpIdxRange const &), hknpSimulationThreadContext const &, hknpSolverStepInfo const &, hknpSolverStep const &, hknpCsJacRange const *, hknpSolverVelocity *__restrict, hknpSolverVelocity *__restrict, hknpIdxRange const &, hknpIdxRange const &);
template void hkSimdFloat32::load<1, (hkMathIoMode)3>(float const *);
template void hkVector4f::setPermutation<(hkVectorPermutation::Permutation)9011>(hkVector4f const &);
template void hkVector4f::setPermutation<(hkVectorPermutation::Permutation)787>(hkVector4f const &);
template void hkVector4f::setPermutation<(hkVectorPermutation::Permutation)12816>(hkVector4f const &);
template void hkSimdFloat32::setReciprocal<(hkMathAccuracyMode)0, (hkMathDivByZeroMode)1>(hkSimdFloat32 const &);
template void hkSimdFloat32::store<1, (hkMathIoMode)3>(float *) const;
template void hkVector4f::store<2, (hkMathIoMode)1>(float *) const;
template hkHandle<unsigned short, 65535, hknpImmediateConstraintIdDiscriminant>::hkHandle();
template hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>::hkHandle();
template hkPadSpu<hknpSolverVelocity *>::hkPadSpu();
template hkPadSpu<hknpJacobianHeaderSchema const *>::hkPadSpu();
template hkPadSpu<hknpSolverSumVelocity const *>::hkPadSpu();
template void hkPadSpu<hknpSolverVelocity *>::operator=(hknpSolverVelocity *);
template void hkPadSpu<hknpJacobianHeaderSchema const *>::operator=(hknpJacobianHeaderSchema const *);
template void hkPadSpu<hknpSolverSumVelocity const *>::operator=(hknpSolverSumVelocity const *);
template struct EmitConversion<hkPadSpu<hknpSolverSumVelocity *>, hknpSolverSumVelocity *>;
template hkSimdFloat32 const hkSymmetricMatrixUtilImpl<float>::_getMaxAbsElement(hkSymmetricMatrix3Impl<float> const &);
template void hkSymmetricMatrixUtilImpl<float>::_multiply(hkSymmetricMatrix3Impl<float> const &, hkVector4f const &, hkVector4f &);
template void hkSymmetricMatrix3Impl<float>::addDiag(hkSimdFloat32 const &);
template void hkSymmetricMatrix3Impl<float>::addDiag(hkVector4f const &);
template unsigned char hkFlags<hknpConstraint::FlagsEnum, unsigned char>::get() const;
template struct Emit<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> (hknpConstraintManager::*)() const, &hknpConstraintManager::getPeakConstraintId>;
template struct Emit<void (*)(const hkSimdFloat32 &, const hkSimdFloat32 &, hkpSolverResults *, hkSpuDmaSparseWriter *), &hkSolverExportWriteOneResult>;
template struct Emit<void (*)(const hkVector4f &, hkpSolverResults *, hkSpuDmaSparseWriter *), &hkSolverExportWriteOneResult>;
template struct Emit<void (*)(const hkVector4f &, hkpSolverResults *, hkSpuDmaSparseWriter *), &hkSolverExportWriteTwoResults>;
template void hkSymmetricMatrix3Impl<float>::setAdd(hkSymmetricMatrix3Impl<float> const &, hkSymmetricMatrix3Impl<float> const &);
template hknpSolverVelocity * hkPadSpu<hknpSolverVelocity *>::val() const;
template hknpSolverSumVelocity const * hkPadSpu<hknpSolverSumVelocity const *>::val() const;

template hkSimdFloat32 const hkMatrix3f::getElement<0, 0>() const;
template struct Emit<void (hkVector4f::*)(const hkVector4f &), &hkVector4f::setPermutation<17>>;
template hkCommand * hkBlockStream<hkCommand>::Writer::reserve(int);
