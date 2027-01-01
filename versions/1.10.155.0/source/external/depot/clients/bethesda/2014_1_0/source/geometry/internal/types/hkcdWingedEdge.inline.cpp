// The inline functions and templates of headers that the original's compiler wrote out for hkcdWingedEdge.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "external/depot/clients/bethesda/2014_1_0/source/geometry/internal/types/hkcdwingededge.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template hkcdWingedEdge::Edge * hkAddByteOffset<hkcdWingedEdge::Edge>(hkcdWingedEdge::Edge *, __int64);
template hkcdWingedEdge::Triangle * hkAddByteOffset<hkcdWingedEdge::Triangle>(hkcdWingedEdge::Triangle *, __int64);
template hkcdWingedEdge::Vertex * hkAddByteOffset<hkcdWingedEdge::Vertex>(hkcdWingedEdge::Vertex *, __int64);

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
#endif
