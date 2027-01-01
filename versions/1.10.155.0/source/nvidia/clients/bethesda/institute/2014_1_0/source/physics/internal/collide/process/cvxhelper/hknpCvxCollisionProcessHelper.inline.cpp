// The inline functions and templates of headers that the original's compiler wrote out for hknpCvxCollisionProcessHelper.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/geometry/internal/algorithms/gsk/hkcdgskimpl.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/geometry/internal/algorithms/gsk/hkcdgskdata.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;

template void hkVector4f::setPermutation<(hkVectorPermutation::Permutation)4131>(hkVector4f const &);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(hkcdGskBase::ShapeInterface *p) { p->hkcdGskBase::ShapeInterface::~ShapeInterface(); }
#pragma inline_depth()
