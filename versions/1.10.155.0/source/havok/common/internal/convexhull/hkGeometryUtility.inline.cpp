// The inline functions and templates of headers that the original's compiler wrote out for hkGeometryUtility.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkPseudoRandomGenerator;
class __declspec(dllexport) hkSphere;
class __declspec(dllexport) hkMatrix3f;
class __declspec(dllexport) hkSimdFloat32;

#include <xmmintrin.h>
#include "havok/common/base/algorithm/pseudorandom/hkpseudorandomgenerator.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/memory/util/hkmemutil.h"
#include "havok/common/base/types/geometry/sphere/hksphere.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
float (*phkMath_sqrt)(const float) = &hkMath::sqrt;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
template void hkMemoryAllocator::_bufFree<hkVector4f>(void *, int);
template hkSimdFloat32 const hkSimdFloat32::getConstant<19>();
template float * hkAddByteOffset<float>(float *, __int64);
template float const * hkAddByteOffsetConst<float const>(float const *, __int64);
template hkVector4f * hkAlignedAllocate<hkVector4f>(int, int, int);
template void hkAlignedDeallocate<hkVector4f>(hkVector4f *);
template hkVector4f * hkAllocateStack<hkVector4f>(int, char const *);
template void hkDeallocateStack<hkVector4f>(hkVector4f *, int);
template hkSimdFloat32 const hkVector4f::horizontalMul<3>() const;
template void hkMemUtil::memCpyOneAligned<16, 16>(void *, void const *);
template void hkVector4f::setConstant<29>();
template void hkVector4f::setConstant<30>();
template void hkVector4f::setConstant<31>();
template hkArray<hkVector4f, hkContainerHeapAllocator>::hkArray(hkVector4f *, int, int);
template hkArrayBase<hkVector4f>::hkArrayBase(hkVector4f *, int, int);
template hkInplaceArray<hkVector4f, 2, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<hkVector4f, 4, hkContainerHeapAllocator>::hkInplaceArray(hkInplaceArray<hkVector4f, 4, hkContainerHeapAllocator> const &);
template hkInplaceArray<hkVector4f, 4, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkLocalArray<hkVector4f>::hkLocalArray(int);
template hkInplaceArray<hkVector4f, 2, hkContainerHeapAllocator>::~hkInplaceArray();
template hkInplaceArray<hkVector4f, 4, hkContainerHeapAllocator>::~hkInplaceArray();
template hkLocalArray<hkVector4f>::~hkLocalArray();
template hkArray<hkVector4f, hkContainerHeapAllocator> & hkArray<hkVector4f, hkContainerHeapAllocator>::operator=(hkArray<hkVector4f, hkContainerHeapAllocator> const &);
template hkArray<hkVector4f, hkContainerHeapAllocator> & hkInplaceArray<hkVector4f, 2, hkContainerHeapAllocator>::operator=(hkInplaceArray<hkVector4f, 2, hkContainerHeapAllocator> const &);
template hkArray<hkVector4f, hkContainerHeapAllocator> & hkInplaceArray<hkVector4f, 4, hkContainerHeapAllocator>::operator=(hkInplaceArray<hkVector4f, 4, hkContainerHeapAllocator> const &);
template hkVector4f const & hkArrayBase<hkVector4f>::operator[](int) const;
template hkVector4f * hkArrayBase<hkVector4f>::_expandBy(hkMemoryAllocator &, int);
template void hkArrayBase<hkVector4f>::copy(hkVector4f *, hkVector4f const *, int);
template hkArrayBase<hkVector4f> & hkArrayBase<hkVector4f>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkVector4f> const &, hkTrait::TraitBool<1>);
template hkVector4f * hkArray<hkVector4f, hkContainerHeapAllocator>::expandBy(int);
template void hkArrayBase<hkVector4f>::removeAt(int);
template hkBool hkLocalArray<hkVector4f>::wasReallocated() const;
