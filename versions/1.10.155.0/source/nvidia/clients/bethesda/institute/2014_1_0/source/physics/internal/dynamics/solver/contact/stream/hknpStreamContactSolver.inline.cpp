// The inline functions and templates of headers that the original's compiler wrote out for hknpStreamContactSolver.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4util.h"
#include "havok/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolver.local.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/source/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolvertypes.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"
#endif

template StreamContactSolver::Jac3dFriction const * hkBlockStream<unsigned char>::Reader::access<StreamContactSolver::Jac3dFriction>();
template StreamContactSolver::JacAngular const * hkBlockStream<unsigned char>::Reader::access<StreamContactSolver::JacAngular>();
template hknpStreamContactJacobian const * hkBlockStream<unsigned char>::Reader::access<hknpStreamContactJacobian>();
template StreamContactSolver::Jac3dFriction const * hkBlockStream<unsigned char>::Reader::advanceAndAccessNext<StreamContactSolver::Jac3dFriction>();
template StreamContactSolver::JacAngular const * hkBlockStream<unsigned char>::Reader::advanceAndAccessNext<StreamContactSolver::JacAngular>();
template hknpStreamContactSolverTypes::JacModHdr const * hkBlockStream<unsigned char>::Reader::advanceAndAccessNext<hknpStreamContactSolverTypes::JacModHdr>(int);
template hknpStreamContactJacobian const * hkBlockStream<unsigned char>::Reader::advanceAndAccessNext<hknpStreamContactJacobian>(int);
template hknpStreamContactJacobian const * hkBlockStream<unsigned char>::Reader::advanceAndAccessNext<hknpStreamContactJacobian>();
template void hkBlockStreamBase::LinkedRange::appendPersistentRange<hknpCsContactJacRange>(hknpCsContactJacRange *);
template hkSimdFloat32 hkVector4UtilImpl<float>::dot2X<4>(hkVector4f const &, hkVector4f const &, hkVector4f const &, hkVector4f const &);
template hkSimdFloat32 hkVector4UtilImpl<float>::dot3X<4>(hkVector4f const &, hkVector4f const &, hkVector4f const &, hkVector4f const &, hkVector4f const &, hkVector4f const &);

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
hkEnum<hknpMaterial::CombinePolicy, unsigned char> (*phkMath_max2_hkEnum_hknpMaterial_CombinePolicy_unsigned_char_hkEnum_hknpMaterial_CombinePolicy_unsigned_char)(hkEnum<hknpMaterial::CombinePolicy, unsigned char>, hkEnum<hknpMaterial::CombinePolicy, unsigned char>) = &hkMath::max2<hkEnum<hknpMaterial::CombinePolicy, unsigned char>, hkEnum<hknpMaterial::CombinePolicy, unsigned char> >;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
unsigned char (*phkMath_min2_unsigned_char_int)(unsigned char, int) = &hkMath::min2<unsigned char, int>;
#endif
