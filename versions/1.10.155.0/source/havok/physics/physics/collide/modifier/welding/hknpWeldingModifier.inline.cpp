// The inline functions and templates of headers that the original's compiler wrote out for hknpWeldingModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <new>
#include <xmmintrin.h>
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/geometry/internal/algorithms/welding/hkcdweldingutil.h"
#include "havok/physics/internal/collide/narrowphase/welding/hknpweldingutil.h"
#include "havok/physics/physics/collide/shape/convex/hknpconvexshapeutil.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/common/base/math/vector/mx/hkmxrealf.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template hkSimdFloat32 const hkSimdFloat32::getConstant<23>();
template hknpWeldingUtil::ManifoldData * hkAllocateStack<hknpWeldingUtil::ManifoldData>(int, char const *);
template void hkDeallocateStack<hknpWeldingUtil::ManifoldData>(hknpWeldingUtil::ManifoldData *, int);
template hkFixedArray<hknpWeldingUtil::ManifoldData>::hkFixedArray();
template hkLocalBuffer<hknpWeldingUtil::ManifoldData>::hkLocalBuffer(int, char const *);
template hkPadSpu<hknpWeldingUtil::ManifoldData *>::hkPadSpu();
template hkLocalBuffer<hknpWeldingUtil::ManifoldData>::~hkLocalBuffer();
template void hkPadSpu<hknpWeldingUtil::ManifoldData *>::operator=(hknpWeldingUtil::ManifoldData *);
template hknpWeldingUtil::ManifoldData & hkFixedArray<hknpWeldingUtil::ManifoldData>::operator[](int);
template struct EmitConversion<hkPadSpu<hknpWeldingUtil::ManifoldData *>, hknpWeldingUtil::ManifoldData *>;
template hknpWeldingUtil::ManifoldData * hkFixedArray<hknpWeldingUtil::ManifoldData>::begin();
template hknpWeldingUtil::ManifoldData * hkPadSpu<hknpWeldingUtil::ManifoldData *>::val() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, float a0) { ::new (p) hkcdWeldingUtil::Config(a0); }
#pragma inline_depth()
