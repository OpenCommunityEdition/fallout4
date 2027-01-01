// The inline functions and templates of headers that the original's compiler wrote out for InternalhkcdStaticMeshTreeReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h"
#include "havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template void * hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::operator new(unsigned __int64, void *);
template void hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::operator delete(void *, unsigned __int64);

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
#endif
