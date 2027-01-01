// The inline functions and templates of headers that the original's compiler wrote out for hkDisplayMesh.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkDisplayMesh;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/geometryutilities/mesh/hkmeshbody.h"
#include "havok/common/visualize/shape/hkdisplaymesh.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template hkRefPtr<hkMeshBody>::hkRefPtr(hkMeshBody *);
template hkRefPtr<hkMeshBody>::~hkRefPtr();
template struct EmitConversion<hkRefPtr<hkMeshBody>, hkMeshBody *>;
template hkMeshBody * hkRefPtr<hkMeshBody>::val() const;
