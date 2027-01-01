// The inline functions and templates of headers that the original's compiler wrote out for hknpStreamContactSolver.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/container/blockstream/hkblockstreambaseblock.h"
#include "havok/common/base/container/blockstream/hkblockstreambaseiterators.h"
#include "havok/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/common/base/math/vector/hkpackedvector3.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/geometry/internal/types/hkcdmanifold4.h"
#include "havok/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactjacobianutil.h"
#include "havok/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolver.h"
#include "havok/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolver.local.h"
#include "havok/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolverhelper.h"
#include "havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#include "havok/physics/physics/dynamics/material/hknpmaterial.h"
#include "havok/physics/physics/dynamics/simulation/hknpsimulationthreadcontext.h"
#include "havok/physics/physics/dynamics/solver/event/hknpsolverevents.h"
#include "havok/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/physics/physics/dynamics/solver/hknpsolverinfo.h"
#include "havok/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/physics/physics/dynamics/world/events/hknpevents.h"
#include "havok/physics/physics/dynamics/world/grid/hknpgrid.h"
#include "havok/physics/physics/dynamics/world/modifiermanager/hknpmodifiermanager.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolvertypes.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
hkEnum<hknpMaterial::CombinePolicy, unsigned char> (*phkMath_max2_hkEnum_hknpMaterial_CombinePolicy_unsigned_char_hkEnum_hknpMaterial_CombinePolicy_unsigned_char)(hkEnum<hknpMaterial::CombinePolicy, unsigned char>, hkEnum<hknpMaterial::CombinePolicy, unsigned char>) = &hkMath::max2<hkEnum<hknpMaterial::CombinePolicy, unsigned char>, hkEnum<hknpMaterial::CombinePolicy, unsigned char> >;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
unsigned char (*phkMath_min2_unsigned_char_int)(unsigned char, int) = &hkMath::min2<unsigned char, int>;
template StreamContactSolver::Jac3dFriction const * hkBlockStream<unsigned char>::Reader::access<StreamContactSolver::Jac3dFriction>();
template StreamContactSolver::JacAngular const * hkBlockStream<unsigned char>::Reader::access<StreamContactSolver::JacAngular>();
template hknpStreamContactJacobian const * hkBlockStream<unsigned char>::Reader::access<hknpStreamContactJacobian>();
template StreamContactSolver::Jac3dFriction const * hkBlockStream<unsigned char>::Reader::advanceAndAccessNext<StreamContactSolver::Jac3dFriction>();
template StreamContactSolver::JacAngular const * hkBlockStream<unsigned char>::Reader::advanceAndAccessNext<StreamContactSolver::JacAngular>();
template hknpStreamContactSolverTypes::JacModHdr const * hkBlockStream<unsigned char>::Reader::advanceAndAccessNext<hknpStreamContactSolverTypes::JacModHdr>(int);
template hknpStreamContactJacobian const * hkBlockStream<unsigned char>::Reader::advanceAndAccessNext<hknpStreamContactJacobian>(int);
template hknpStreamContactJacobian const * hkBlockStream<unsigned char>::Reader::advanceAndAccessNext<hknpStreamContactJacobian>();
template void hkBlockStreamBase::LinkedRange::appendPersistentRange<hknpCsContactJacRange>(hknpCsContactJacRange *);
