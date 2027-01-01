// The inline functions and templates of headers that the original's compiler wrote out for hkpConvexPenetrationUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hkcdWingedEdge;
#endif

#ifdef BETAVERSION
#include <xmmintrin.h>
#include "external/depot/clients/bethesda/2014_1_0/source/geometry/internal/types/hkcdwingededge.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template hkPadSpu<hkcdWingedEdge::Edge *>::hkPadSpu();
template void hkPadSpu<hkcdWingedEdge::Edge *>::operator=(hkcdWingedEdge::Edge *);
#endif
