// The inline functions and templates of headers that the original's compiler wrote out for hknpConstraintAtomSolver.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianschema.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/physics/constraintsolver/solve/hkpsolverelemtemp.h"
#include "havok/source/physics/constraintsolver/solve/hkpsolverresults.h"
#include "havok/source/physics/internal/dynamics/solver/constraintatom/hknpconstraintatomsolversetup.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#endif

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

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template hkSimdFloat32 const hkMatrix3f::getElement<0, 0>() const;
#endif
