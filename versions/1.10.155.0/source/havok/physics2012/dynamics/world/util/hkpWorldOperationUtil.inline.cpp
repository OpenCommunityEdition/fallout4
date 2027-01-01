// The inline functions and templates of headers that the original's compiler wrote out for hkpWorldOperationUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpWorld;
class __declspec(dllexport) hkSweptTransformf;
class __declspec(dllexport) hkpNullAction;
class __declspec(dllexport) hkpSimulationIsland;
class __declspec(dllexport) hkSimdFloat32;
class __declspec(dllexport) hkReferencedObject;
class __declspec(dllexport) hkIntVector;

#include <xmmintrin.h>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/array/hksmallarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/debugutil/determinismutil/hkcheckdeterminismutil.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/swepttransform/hkswepttransformf.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/debugutil/determinismutil/hkcheckdeterminismutil.h"
#include "havok/source/common/base/math/swepttransform/hkswepttransformf.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
template void hkCheckDeterminismUtil::checkMt<signed char>(int, signed char const &);
template void hkCheckDeterminismUtil::checkMt<unsigned char>(int, unsigned char const &);










template void hkDeallocateStack<signed char>(signed char *, int);
template void hkDeallocateStack<hkpSimulationIsland *>(hkpSimulationIsland **, int);
template void hkIntVector::load<1, (hkMathIoMode)1>(unsigned int const *);
template void hkIntVector::load<3>(unsigned int const *);


template void hkIntVector::store<3>(unsigned int *) const;











template hkFixedArray<signed char>::hkFixedArray();
template hkFixedArray<hkpSimulationIsland *>::hkFixedArray();






template hkPadSpu<signed char *>::hkPadSpu();
template hkPadSpu<hkpSimulationIsland **>::hkPadSpu();








template hkLocalBuffer<signed char>::~hkLocalBuffer();
template hkLocalBuffer<hkpSimulationIsland *>::~hkLocalBuffer();

template void hkPadSpu<signed char *>::operator=(signed char *);
template void hkPadSpu<hkpSimulationIsland **>::operator=(hkpSimulationIsland **);



template signed char & hkFixedArray<signed char>::operator[](int);
template hkpSimulationIsland *& hkFixedArray<hkpSimulationIsland *>::operator[](int);

template struct EmitConversion<hkPadSpu<signed char *>, signed char *>;
template struct EmitConversion<hkPadSpu<hkpSimulationIsland **>, hkpSimulationIsland **>;










template hkpSimulationIsland ** hkArrayBase<hkpSimulationIsland *>::begin();
template signed char * hkFixedArray<signed char>::begin();




















template signed char * hkPadSpu<signed char *>::val() const;
template hkpSimulationIsland ** hkPadSpu<hkpSimulationIsland **>::val() const;
