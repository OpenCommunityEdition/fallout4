// The inline functions and templates of headers that the original's compiler wrote out for hknpStreamContactSolver.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpStreamContactJacobianUtil;
namespace hkBlockStreamBase { class __declspec(dllexport) Modifier; }
namespace hkBlockStreamBase { class __declspec(dllexport) Reader; }
struct __declspec(dllexport) hknpBinaryBodyEvent;
struct __declspec(dllexport) hknpContactSolverEvent;
class __declspec(dllexport) hknpCsContactJacRange;
class __declspec(dllexport) hknpCsJacAndTempsRange;
class __declspec(dllexport) hknpCsJacRange;
class __declspec(dllexport) hkSimdFloat32;
namespace hkBlockStreamBase { struct __declspec(dllexport) Block; }
class __declspec(dllexport) hknpSimulationThreadContext;
class __declspec(dllexport) hkp2AngJacobian;
class __declspec(dllexport) hknpSolverVelocity;
namespace hkBlockStreamBase { class __declspec(dllexport) Writer; }
struct __declspec(dllexport) hknpContactPointSolverProperties;
struct __declspec(dllexport) hknpManifoldCollisionCache;
class __declspec(dllexport) hkp1Lin2AngJacobian;
class __declspec(dllexport) hknpSpaceSplitter;
struct __declspec(dllexport) hknpSolverInfo;
struct __declspec(dllexport) hknpSolverStep;
class __declspec(dllexport) hknpModifierManager;
class __declspec(dllexport) hkHalf;
class __declspec(dllexport) hkVector4f;

#include <new>
#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/container/blockstream/hkblockstreambaseblock.h"
#include "havok/common/base/container/blockstream/hkblockstreambaseiterators.h"
#include "havok/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hkhalf8util.h"
#include "havok/common/base/math/vector/hkpackedvector3.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4util.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/geometry/internal/types/hkcdmanifold4.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"
#include "havok/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactjacobianutil.h"
#include "havok/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolver.h"
#include "havok/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolver.local.h"
#include "havok/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolverhelper.h"
#include "havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#include "havok/physics/physics/dynamics/material/hknpmaterial.h"
#include "havok/physics/physics/dynamics/simulation/hknpsimulationthreadcontext.h"
#include "havok/physics/physics/dynamics/simulation/spacesplitter/hknpspacesplitter.h"
#include "havok/physics/physics/dynamics/solver/event/hknpsolverevents.h"
#include "havok/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/physics/physics/dynamics/solver/hknpsolverinfo.h"
#include "havok/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/physics/physics/dynamics/world/events/hknpevents.h"
#include "havok/physics/physics/dynamics/world/grid/hknpgrid.h"
#include "havok/physics/physics/dynamics/world/modifiermanager/hknpmodifiermanager.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaseblock.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaseiterators.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolvertypes.h"
#include "havok/source/physics/physics/collide/filter/hknpcollisionfilter.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#include "havok/source/physics/physics/collide/narrowphase/hknpmanifold.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyquality.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"
#include "havok/source/physics/physics/dynamics/simulation/hknpsimulationthreadcontext.h"
#include "havok/source/physics/physics/dynamics/solver/event/hknpsolverevents.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolverinfo.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpevents.h"
#include "havok/source/physics/physics/dynamics/world/grid/hknpgrid.h"
#include "havok/source/physics/physics/dynamics/world/modifiermanager/hknpmodifiermanager.h"
#include "havok/source/physics/physics/hknptypes.h"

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
hkEnum<hknpMaterial::CombinePolicy, unsigned char> (*phkMath_max2_hkEnum_hknpMaterial_CombinePolicy_unsigned_char_hkEnum_hknpMaterial_CombinePolicy_unsigned_char)(hkEnum<hknpMaterial::CombinePolicy, unsigned char>, hkEnum<hknpMaterial::CombinePolicy, unsigned char>) = &hkMath::max2<hkEnum<hknpMaterial::CombinePolicy, unsigned char>, hkEnum<hknpMaterial::CombinePolicy, unsigned char> >;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
unsigned char (*phkMath_min2_unsigned_char_int)(unsigned char, int) = &hkMath::min2<unsigned char, int>;
template StreamContactSolver::Jac3dFriction const * hkBlockStream<unsigned char>::Reader::access<StreamContactSolver::Jac3dFriction>();
template StreamContactSolver::JacAngular const * hkBlockStream<unsigned char>::Reader::access<StreamContactSolver::JacAngular>();
template hknpStreamContactJacobian const * hkBlockStream<unsigned char>::Reader::access<hknpStreamContactJacobian>();
template void hknpGrid<hknpCsContactJacRange>::addRange<hknpCsContactJacWriter, hknpCsContactJacRange>(hknpCsContactJacWriter &, int, hknpCsContactJacRange const &);
template StreamContactSolver::Jac3dFriction const * hkBlockStream<unsigned char>::Reader::advanceAndAccessNext<StreamContactSolver::Jac3dFriction>();
template StreamContactSolver::JacAngular const * hkBlockStream<unsigned char>::Reader::advanceAndAccessNext<StreamContactSolver::JacAngular>();
template hknpStreamContactSolverTypes::JacModHdr const * hkBlockStream<unsigned char>::Reader::advanceAndAccessNext<hknpStreamContactSolverTypes::JacModHdr>(int);
template hknpStreamContactJacobian const * hkBlockStream<unsigned char>::Reader::advanceAndAccessNext<hknpStreamContactJacobian>(int);
template hknpStreamContactJacobian const * hkBlockStream<unsigned char>::Reader::advanceAndAccessNext<hknpStreamContactJacobian>();
template void hkBlockStreamBase::LinkedRange::appendPersistentRange<hknpCsContactJacRange>(hknpCsContactJacRange *);
template hkSimdFloat32 hkVector4UtilImpl<float>::dot2X<4>(hkVector4f const &, hkVector4f const &, hkVector4f const &, hkVector4f const &);
template hkSimdFloat32 hkVector4UtilImpl<float>::dot3X<4>(hkVector4f const &, hkVector4f const &, hkVector4f const &, hkVector4f const &, hkVector4f const &, hkVector4f const &);
template hkSimdFloat32 const hkSimdFloat32::getConstant<25>();
template hkSimdFloat32 const hkSimdFloat32::getConstant<28>();
template hkSimdFloat32 const hkSimdFloat32::getConstant<11>();
template char const * hkAddByteOffsetConst<char>(char const *, __int64);
template hkSimdFloat32 const hkVector4f::horizontalAdd<4>() const;
template hknpCsJacRange * hknpConstraintSolver::iterateAllocateTemps<hknpCsContactJacRange, void (*)(hknpCsContactJacRange *, hknpCsUint8Writer *)>(void (*)(hknpCsContactJacRange *, hknpCsUint8Writer *), hknpCsJacRange *, hknpCsUint8Writer *);
template void hkSimdFloat32::load<1, (hkMathIoMode)1>(float const *);
template void hkVector4f::load<1, (hkMathIoMode)1>(float const *);
template void hkVector4f::load<2, (hkMathIoMode)1>(float const *);
template void hkVector4f::load<4, (hkMathIoMode)2>(float const *);
template void hkVector4f::load<4>(hkHalf const *);
template hknpCsContactJacRange * hkBlockStream<unsigned char>::Writer::reserve<hknpCsContactJacRange>();
template void hkVector4f::setBroadcast<3>(hkVector4f const &);
template void hkSimdFloat32::setDiv<(hkMathAccuracyMode)2, (hkMathDivByZeroMode)4>(hkSimdFloat32 const &, hkSimdFloat32 const &);
template void hkVector4f::setPermutation<(hkVectorPermutation::Permutation)4608>(hkVector4f const &);
template void hkSimdFloat32::setReciprocal<(hkMathAccuracyMode)1, (hkMathDivByZeroMode)0>(hkSimdFloat32 const &);
template void hkSimdFloat32::setReciprocal<(hkMathAccuracyMode)2, (hkMathDivByZeroMode)1>(hkSimdFloat32 const &);
template hknpStreamContactJacobian const * hkBlockStreamBase::Reader::spuToPpu<hknpStreamContactJacobian const>(hknpStreamContactJacobian const *) const;
template void hkSimdFloat32::store<1, (hkMathIoMode)1>(float *) const;
template void hkVector4f::store<2>(float *) const;
template void hkVector4f::store<4>(hkHalf *) const;
template hkEnum<hknpContactSolverType::Enum, unsigned char>::hkEnum(hknpContactSolverType::Enum);
template hkEnum<hknpManifoldBase::ManifoldType, unsigned char>::hkEnum();
template void hkEnum<hknpContactSolverType::Enum, unsigned char>::operator=(hknpContactSolverType::Enum);
template hkBool hkEnum<hknpManifoldBase::ManifoldType, unsigned char>::operator==(hknpManifoldBase::ManifoldType) const;
template hkBlockStreamBase::Range const *const & hkArrayBase<hkBlockStreamBase::Range const *>::operator[](int) const;
template hknpCsContactJacRange const *const & hkArrayBase<hknpCsContactJacRange const *>::operator[](int) const;
template hknpCsContactJacRange & hkArrayBase<hknpCsContactJacRange>::operator[](int);
template struct EmitConversion<hkEnum<hknpManifoldBase::ManifoldType, unsigned char>, hknpManifoldBase::ManifoldType>;
template struct EmitConversion<hkPadSpu<hknpModifierManager *>, hknpModifierManager *>;
template hknpModifierManager * hkPadSpu<hknpModifierManager *>::operator->() const;
template unsigned char * hkBlockStream<unsigned char>::Modifier::access();
template struct Emit<void (hknpCsContactJacWriter::SolveStateInfo::*)(int, int), &hknpCsContactJacWriter::SolveStateInfo::add>;
template unsigned char const * hkBlockStream<unsigned char>::Reader::advanceAndAccessNext(int);
template unsigned short hkFlags<hknpBodyQuality::FlagsEnum, unsigned short>::get() const;
template int hkBlockStream<unsigned char>::Writer::getBlockBytesLeft() const;
template int hkArrayBase<hkBlockStreamBase::Range const *>::getSize() const;
template int hkArrayBase<hknpCsContactJacRange const *>::getSize() const;
template unsigned char * hkBlockStream<unsigned char>::Writer::reserve(int);
template struct Emit<void (hknpCsContactJacWriter::SolveStateInfo::*)(), &hknpCsContactJacWriter::SolveStateInfo::reset>;
template unsigned char hkEnum<hknpManifoldBase::ManifoldType, unsigned char>::val() const;
template unsigned int hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant>::value() const;

template float * hkAddByteOffset<float>(float *, __int64);
template void hkVector4f::store<4>(float *) const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hknpCsContactJacWriter::SolveStateInfo(); }
#pragma inline_depth()
