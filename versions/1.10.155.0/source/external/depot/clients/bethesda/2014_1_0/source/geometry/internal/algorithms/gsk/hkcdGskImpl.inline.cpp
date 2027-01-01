// The inline functions and templates of headers that the original's compiler wrote out for hkcdGskImpl.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkcdWingedEdge;

#include "external/depot/clients/bethesda/2014_1_0/source/geometry/internal/types/hkcdwingededge.h"
#include "havok/geometry/internal/algorithms/gsk/hkcdgskimpl.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template hkPadSpu<hkcdWingedEdge::Edge *>::hkPadSpu();
template hkPadSpu<hkcdGskBase::ShapeInterface const *>::hkPadSpu();
template hkPadSpu<void const *>::hkPadSpu();
template void hkPadSpu<hkcdWingedEdge::Edge *>::operator=(hkcdWingedEdge::Edge *);
template void hkPadSpu<hkcdGskBase::ShapeInterface const *>::operator=(hkcdGskBase::ShapeInterface const *);
template void hkPadSpu<void const *>::operator=(void const *);
template hkcdGskBase::ShapeInterface const * hkPadSpu<hkcdGskBase::ShapeInterface const *>::operator->() const;
template int & hkPadSpu<int>::ref() const;

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
#endif
