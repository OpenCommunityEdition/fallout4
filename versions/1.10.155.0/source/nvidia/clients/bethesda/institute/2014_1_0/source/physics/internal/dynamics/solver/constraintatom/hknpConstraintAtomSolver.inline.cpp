// The inline functions and templates of headers that the original's compiler wrote out for hknpConstraintAtomSolver.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/container/blockstream/hkblockstreambaseiterators.h"
#include "havok/common/base/container/commandstream/hkcommandstream.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/symmetricmatrix/hksymmetricmatrix3.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianschema.h"
#include "havok/physics/constraintsolver/solve/hkpsolverresults.h"
#include "havok/physics/physics/dynamics/constraint/hknpconstraintmanager.h"
#include "havok/physics/physics/dynamics/simulation/hknpsimulationthreadcontext.h"
#include "havok/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/physics/constraintsolver/solve/hkpsolverelemtemp.h"
#ifdef BETAVERSION
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#endif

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

#ifdef BETAVERSION
template hkSimdFloat32 const hkMatrix3f::getElement<0, 0>() const;
#endif
