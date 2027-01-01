// The inline functions and templates of headers that the original's compiler wrote out for hclUpdateVertexFramesSetupObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclUpdateAllVertexFramesOperator;
class __declspec(dllexport) hclUpdateSomeVertexFramesOperator;

#include <xmmintrin.h>
#include "havok/cloth/cloth/operator/updatevertexframes/hclupdateallvertexframesoperator.h"
#include "havok/cloth/cloth/operator/updatevertexframes/hclupdatesomevertexframesoperator.h"
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/queue/hkqueue.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/queue/hkqueue.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
__m128 (*phkMath_quadFloor)(const __m128 &) = &hkMath::quadFloor;
float (*phkMath_ceil)(const float) = &hkMath::ceil;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template void hkMemoryAllocator::_bufFree<hkBool>(void *, int);
template void hkArrayUtil::construct<hkArray<unsigned int, hkContainerHeapAllocator>>(hkArray<unsigned int, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hclUpdateSomeVertexFramesOperator::Triangle>(hclUpdateSomeVertexFramesOperator::Triangle *, int, hclUpdateSomeVertexFramesOperator::Triangle const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hclUpdateSomeVertexFramesOperator::Triangle>(hclUpdateSomeVertexFramesOperator::Triangle *, int, hclUpdateSomeVertexFramesOperator::Triangle const &, hkTrait::TraitBool<0>);




template void hkArrayUtil::destruct<hkArray<unsigned int, hkContainerHeapAllocator>>(hkArray<unsigned int, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template hclUpdateSomeVertexFramesOperator::Triangle const * hkAddByteOffsetConst<hclUpdateSomeVertexFramesOperator::Triangle>(hclUpdateSomeVertexFramesOperator::Triangle const *, __int64);


template void hkAlgorithm::quickSort<unsigned int, bool (*)(unsigned int const &, unsigned int const &)>(unsigned int *, int, bool (*)(unsigned int const &, unsigned int const &));






template hkArray<hkArray<unsigned int, hkContainerHeapAllocator>, hkContainerHeapAllocator>::hkArray();



template hkArrayBase<hkArray<unsigned int, hkContainerHeapAllocator>>::hkArrayBase();
template hkQueue<unsigned int>::hkQueue();



template hkArray<hkArray<unsigned int, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArray();



template hkArrayBase<hkArray<unsigned int, hkContainerHeapAllocator>>::~hkArrayBase();
template hkQueue<unsigned int>::~hkQueue();
template void hkArrayBase<unsigned int>::operator delete(void *, unsigned __int64);
template hkArray<hclUpdateSomeVertexFramesOperator::Triangle, hkContainerHeapAllocator> & hkArray<hclUpdateSomeVertexFramesOperator::Triangle, hkContainerHeapAllocator>::operator=(hkArray<hclUpdateSomeVertexFramesOperator::Triangle, hkContainerHeapAllocator> const &);

template hkArray<hkBool, hkContainerHeapAllocator> & hkArray<hkBool, hkContainerHeapAllocator>::operator=(hkArray<hkBool, hkContainerHeapAllocator> const &);

template hclUpdateSomeVertexFramesOperator::Triangle & hkArrayBase<hclUpdateSomeVertexFramesOperator::Triangle>::operator[](int);



template hkArray<unsigned int, hkContainerHeapAllocator> & hkArrayBase<hkArray<unsigned int, hkContainerHeapAllocator>>::operator[](int);



template void hkArrayBase<hkArray<unsigned int, hkContainerHeapAllocator>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclUpdateSomeVertexFramesOperator::Triangle>::_pushBack(hkMemoryAllocator &, hclUpdateSomeVertexFramesOperator::Triangle const &);



template hkResult hkArrayBase<hclUpdateSomeVertexFramesOperator::Triangle>::_reserve(hkMemoryAllocator &, int);

template hkResult hkArrayBase<hkArray<unsigned int, hkContainerHeapAllocator>>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkArray<unsigned int, hkContainerHeapAllocator>>::_setSize(hkMemoryAllocator &, int);




template void hkArrayBase<hkArray<unsigned int, hkContainerHeapAllocator>>::clear();



template void hkArray<hkArray<unsigned int, hkContainerHeapAllocator>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<hclUpdateSomeVertexFramesOperator::Triangle>::copy(hclUpdateSomeVertexFramesOperator::Triangle *, hclUpdateSomeVertexFramesOperator::Triangle const *, int);
template void hkArrayBase<hkBool>::copy(hkBool *, hkBool const *, int);
template hkArrayBase<hclUpdateSomeVertexFramesOperator::Triangle> & hkArrayBase<hclUpdateSomeVertexFramesOperator::Triangle>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hclUpdateSomeVertexFramesOperator::Triangle> const &, hkTrait::TraitBool<0>);

template hkArrayBase<hkBool> & hkArrayBase<hkBool>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkBool> const &, hkTrait::TraitBool<1>);
template void hkQueue<unsigned int>::enqueue(unsigned int const &);



template int hkArrayBase<hkArray<unsigned int, hkContainerHeapAllocator>>::getCapacity() const;


template int hkArrayBase<hkArray<unsigned int, hkContainerHeapAllocator>>::getSize() const;
template void hkQueue<unsigned int>::increaseCapacity();
template hkBool hkQueue<unsigned int>::isEmpty() const;
template void hkArray<hclUpdateSomeVertexFramesOperator::Triangle, hkContainerHeapAllocator>::pushBack(hclUpdateSomeVertexFramesOperator::Triangle const &);


template void hkQueue<unsigned int>::releaseMemory();
template void hkQueue<unsigned int>::setCapacity(int);
template void hkArray<hkArray<unsigned int, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int);
