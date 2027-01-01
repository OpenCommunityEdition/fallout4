// The inline functions and templates of headers that the original's compiler wrote out for hkcdGskImpl.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkcdWingedEdge;

#include <xmmintrin.h>
#include "external/depot/clients/bethesda/2014_1_0/source/geometry/internal/algorithms/gsk/hkcdcvxcvxdistbyheuristicsampling.h"
#include "external/depot/clients/bethesda/2014_1_0/source/geometry/internal/types/hkcdwingededge.h"
#include "havok/source/common/base/types/hkbasetypes.h"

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
template hkPadSpu<hkcdWingedEdge::Edge *>::hkPadSpu();
template hkPadSpu<void const *>::hkPadSpu();
template void hkPadSpu<hkcdWingedEdge::Edge *>::operator=(hkcdWingedEdge::Edge *);
template void hkPadSpu<void const *>::operator=(void const *);
template struct EmitConversion<hkPadSpu<hkcdWingedEdge::Edge *>, hkcdWingedEdge::Edge *>;
template struct EmitConversion<hkPadSpu<void const *>, void const *>;
template int & hkPadSpu<int>::ref() const;
