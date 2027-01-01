// The inline functions and templates of headers that the original's compiler wrote out for hkpStorageSampledHeightFieldShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hkSphere;
#endif

#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/sphere/hksphere.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template float * hkMemoryAllocator::_bufAlloc<float>(int &);
template void hkMemoryAllocator::_bufFree<float>(void *, int);
template hkArray<float, hkContainerHeapAllocator> & hkArray<float, hkContainerHeapAllocator>::operator=(hkArray<float, hkContainerHeapAllocator> const &);
template float & hkArrayBase<float>::operator[](int);
template void hkArrayBase<float>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<float>::copy(float *, float const *, int);
template hkArrayBase<float> & hkArrayBase<float>::copyFromArray(hkMemoryAllocator &, hkArrayBase<float> const &, hkTrait::TraitBool<1>);
template int hkArrayBase<float>::getSize() const;
template void hkArray<float, hkContainerHeapAllocator>::setSize(int);
#endif
