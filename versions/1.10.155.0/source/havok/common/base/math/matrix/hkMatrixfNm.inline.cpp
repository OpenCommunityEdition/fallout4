// The inline functions and templates of headers that the original's compiler wrote out for hkMatrixfNm.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkMatrixfNm;
class __declspec(dllexport) hkVectorNf;
class __declspec(dllexport) hkVector4f;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/matrix/hkmatrixfnm.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvectornf.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

int (*phkMath_hkToIntFast)(const float) = &hkMath::hkToIntFast;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
template void hkArrayUtil::construct<float *>(float **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<float *>(float **, int, hkTrait::TraitBool<1>);
template struct Emit<void (hkVector4f::*)(), &hkVector4f::zeroComponent<1>>;
template struct Emit<void (hkVector4f::*)(), &hkVector4f::zeroComponent<2>>;
template struct Emit<void (hkVector4f::*)(), &hkVector4f::zeroComponent<0>>;
template hkArray<float *, hkContainerHeapAllocator>::hkArray(float **, int, int);
template hkArrayBase<float *>::hkArrayBase(float **, int, int);
template hkInplaceArray<unsigned char, 4, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<float *, 32, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkArray<float *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<float *>::~hkArrayBase();
template hkInplaceArray<unsigned char, 4, hkContainerHeapAllocator>::~hkInplaceArray();
template hkInplaceArray<float *, 32, hkContainerHeapAllocator>::~hkInplaceArray();
template float *& hkArrayBase<float *>::operator[](int);
template void hkArrayBase<float *>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<float *>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<float *>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<float *>::clear();
template void hkArray<float *, hkContainerHeapAllocator>::clearAndDeallocate();
template hkVector4f * hkArrayBase<hkVector4f>::end();
template hkVector4f const * hkArrayBase<hkVector4f>::end() const;
template int hkArrayBase<float *>::getCapacity() const;
template void hkArray<float *, hkContainerHeapAllocator>::setSize(int);
