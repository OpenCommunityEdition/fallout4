// The inline functions and templates of headers that the original's compiler wrote out for hkDisplayMesh.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkDisplayMesh;

#include "havok/common/geometryutilities/mesh/hkmeshbody.h"
#include "havok/common/visualize/shape/hkdisplaymesh.h"
#include "havok/source/common/base/types/hkrefptr.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template hkRefPtr<hkMeshBody>::hkRefPtr(hkMeshBody *);
template hkRefPtr<hkMeshBody>::~hkRefPtr();
template hkMeshBody * hkRefPtr<hkMeshBody>::val() const;

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
#endif
