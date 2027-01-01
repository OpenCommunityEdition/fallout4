// The inline functions and templates of headers that the original's compiler wrote out for hknpConstraintAtomSolver.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/physics/constraintsolver/solve/hkpsolverresults.h"
#ifdef BETAVERSION
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#endif

template hkVector4f const & hkMatrix4f::getColumn<1>() const;
template hkVector4f const & hkMatrix4f::getColumn<2>() const;
template hkVector4f const & hkMatrix4f::getColumn<0>() const;
template hkpSolverResults * hkAddByteOffset<hkpSolverResults>(hkpSolverResults *, __int64);

#ifdef BETAVERSION
template hkSimdFloat32 const hkMatrix3f::getElement<0, 0>() const;
#endif
