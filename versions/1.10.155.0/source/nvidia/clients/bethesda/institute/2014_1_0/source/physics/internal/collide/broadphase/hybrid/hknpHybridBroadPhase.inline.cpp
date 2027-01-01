// The inline functions and templates of headers that the original's compiler wrote out for hknpHybridBroadPhase.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkFourTransposedPointsf;
class __declspec(dllexport) hknpBroadPhase;
class __declspec(dllexport) hknpHybridBroadPhaseTaskContext;
class __declspec(dllexport) hknpHybridBroadPhase;
struct __declspec(dllexport) hkAabb16;
class __declspec(dllexport) hkIntSpaceUtil;
class __declspec(dllexport) hkIntVector;
class __declspec(dllexport) hkTransformf;

#include <xmmintrin.h>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hkfourtransposedpointsf.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/geometry/aabb16/hkaabb16.h"
#include "havok/common/base/types/geometry/intspaceutil/hkintspaceutil.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/geometry/internal/algorithms/distance/hkcddistanceaabbaabb.h"
#include "havok/geometry/internal/algorithms/intersect/hkcdintersectrayaabb.inl"
#include "havok/physics/internal/collide/broadphase/hybrid/hknphybridaabbtree.h"
#include "havok/physics/internal/collide/broadphase/hybrid/hknphybridbroadphase.h"
#include "havok/physics/internal/collide/broadphase/hybrid/hknphybridbroadphasetasks.h"
#include "havok/physics/internal/collide/broadphase/hybrid/hknphybridbroadphaseutils.local.h"
#include "havok/physics/physics/collide/broadphase/hknpbroadphase.h"
#include "havok/physics/physics/collide/query/dispatcher/hknpcollisionquerydispatcher.h"
#include "havok/physics/physics/collide/shape/hknpshapequeryinterface.h"
#include "havok/source/common/base/algorithm/sort/hkradixsort.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/math/vector/hkfourtransposedpointsf.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/common/base/types/geometry/aabb16/hkaabb16.h"
#include "havok/source/common/base/types/geometry/intspaceutil/hkintspaceutil.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/geometry/internal/types/hkcdray.h"
#include "havok/source/physics/physics/collide/broadphase/hknpbroadphase.h"
#include "havok/source/physics/physics/collide/broadphase/hknpbroadphaseconfig.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/common/base/math/matrix/hktransformf.h"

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
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
int (*phkMath_countBitsSet)(unsigned int) = &hkMath::countBitsSet;
unsigned short (*phkMath_max2_unsigned_short_unsigned_int)(unsigned short, unsigned int) = &hkMath::max2<unsigned short, unsigned int>;
unsigned short (*phkMath_min2_unsigned_short_unsigned_int)(unsigned short, unsigned int) = &hkMath::min2<unsigned short, unsigned int>;
unsigned short (*phkMath_max2_unsigned_short_unsigned_short)(unsigned short, unsigned short) = &hkMath::max2<unsigned short, unsigned short>;
unsigned short (*phkMath_min2_unsigned_short_unsigned_short)(unsigned short, unsigned short) = &hkMath::min2<unsigned short, unsigned short>;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
unsigned int (*phkMath_max2_unsigned_int_unsigned_int)(unsigned int, unsigned int) = &hkMath::max2<unsigned int, unsigned int>;
unsigned int (*phkMath_min2_unsigned_int_unsigned_int)(unsigned int, unsigned int) = &hkMath::min2<unsigned int, unsigned int>;
template hknpBodyId * hkMemoryAllocator::_bufAlloc<hknpBodyId>(int &);
template void hkArrayUtil::construct<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *>(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<BuildWorkStruct>(BuildWorkStruct *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData>(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<TraverseHelper<unsigned int, unsigned int, hkAabb16>::LevelData>(TraverseHelper<unsigned int, unsigned int, hkAabb16>::LevelData *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<OptimizeStruct>(OptimizeStruct *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkRadixSort::SortData32>(hkRadixSort::SortData32 *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<UpdateWorkStruct>(UpdateWorkStruct *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *>(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node **, int, hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<OptimizeStruct>(OptimizeStruct *, int, OptimizeStruct const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<UpdateWorkStruct>(UpdateWorkStruct *, int, UpdateWorkStruct const &, hkTrait::TraitBool<0>);
template struct Emit<int (*)(unsigned int), &hkMath::countTrailingZeros<unsigned int>>;
template void hkArrayUtil::destruct<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *>(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *>(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<BuildWorkStruct>(BuildWorkStruct *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<TraverseHelper<unsigned int, unsigned int, hkAabb16>::LevelData>(TraverseHelper<unsigned int, unsigned int, hkAabb16>::LevelData *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<OptimizeStruct>(OptimizeStruct *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRadixSort::SortData32>(hkRadixSort::SortData32 *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<UpdateWorkStruct>(UpdateWorkStruct *, int, hkTrait::TraitBool<0>);
template OptimizeStruct const * hkAddByteOffsetConst<OptimizeStruct>(OptimizeStruct const *, __int64);
template UpdateWorkStruct const * hkAddByteOffsetConst<UpdateWorkStruct>(UpdateWorkStruct const *, __int64);
template unsigned char * hkAllocateStack<unsigned char>(int, char const *);
template KeyCenter2 * hkAllocateStack<KeyCenter2>(int, char const *);
template hkRadixSort::SortData32 * hkAllocateStack<hkRadixSort::SortData32>(int, char const *);
template TreeSortData * hkAllocateStack<TreeSortData>(int, char const *);
template hkAabb16 * hkAllocateStack<hkAabb16>(int, char const *);
template void hkDeallocateStack<unsigned char>(unsigned char *, int);
template void hkDeallocateStack<KeyCenter2>(KeyCenter2 *, int);
template void hkDeallocateStack<hkRadixSort::SortData32>(hkRadixSort::SortData32 *, int);
template void hkDeallocateStack<TreeSortData>(TreeSortData *, int);
template void hkDeallocateStack<hkAabb16>(hkAabb16 *, int);
template void hkAlgorithm::insertionSort<hkAabb16, hkAlgorithm::less<hkAabb16>>(hkAabb16 *, int, hkAlgorithm::less<hkAabb16>);
template void hkAlgorithm::quickSort<hkRadixSort::SortData32, Less>(hkRadixSort::SortData32 *, int, Less);
template void hkAlgorithm::quickSort<hkAabb16>(hkAabb16 *, int);
template void hkAlgorithm::quickSort<hkAabb16, hkAlgorithm::less<hkAabb16>>(hkAabb16 *, int, hkAlgorithm::less<hkAabb16>);
template void hkAlgorithm::quickSortRecursive<hkAabb16, hkAlgorithm::less<hkAabb16>>(hkAabb16 *, int, int, hkAlgorithm::less<hkAabb16>);
template void hkAabb16::setKey<unsigned int>(unsigned int);
template void hkAlgorithm::swap<hknpBodyId>(hknpBodyId &, hknpBodyId &);
template hkArray<int, hkContainerTempAllocator>::hkArray(int *, int, int);
template hkArray<unsigned int, hkContainerTempAllocator>::hkArray(unsigned int *, int, int);
template hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *, hkContainerHeapAllocator>::hkArray(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node **, int, int);
template hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *, hkContainerTempAllocator>::hkArray(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const **, int, int);
template hkArray<BuildWorkStruct, hkContainerTempAllocator>::hkArray();
template hkArray<TraverseHelper<unsigned int, unsigned int, hkAabb16>::LevelData, hkContainerTempAllocator>::hkArray(TraverseHelper<unsigned int, unsigned int, hkAabb16>::LevelData *, int, int);
template hkArray<OptimizeStruct, hkContainerTempAllocator>::hkArray(OptimizeStruct *, int, int);
template hkArray<hkRadixSort::SortData32, hkContainerHeapAllocator>::hkArray();
template hkArray<UpdateWorkStruct, hkContainerTempAllocator>::hkArray(UpdateWorkStruct *, int, int);
template hkArray<hkAabb16, hkContainerHeapAllocator>::hkArray(hkAabb16 *, int, int);
template hkArray<hknpBodyId, hkContainerTempAllocator>::hkArray(int);
template hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *>::hkArrayBase(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node **, int, int);
template hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *>::hkArrayBase(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const **, int, int);
template hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *>::hkArrayBase();
template hkArrayBase<BuildWorkStruct>::hkArrayBase();
template hkArrayBase<TraverseHelper<unsigned int, unsigned int, hkAabb16>::LevelData>::hkArrayBase(TraverseHelper<unsigned int, unsigned int, hkAabb16>::LevelData *, int, int);
template hkArrayBase<OptimizeStruct>::hkArrayBase(OptimizeStruct *, int, int);
template hkArrayBase<hkRadixSort::SortData32>::hkArrayBase();
template hkArrayBase<UpdateWorkStruct>::hkArrayBase(UpdateWorkStruct *, int, int);
template hkArrayBase<hkAabb16>::hkArrayBase(hkAabb16 *, int, int);
template hkFixedArray<unsigned int>::hkFixedArray();
template hkFixedArray<KeyCenter2>::hkFixedArray();
template hkFixedArray<TreeSortData>::hkFixedArray();
template hkFixedArray<hkAabb16>::hkFixedArray();
template hkFixedArray<hknpBodyId>::hkFixedArray();
template hkInplaceArray<char, 1024, hkContainerTempAllocator>::hkInplaceArray(int);
template hkInplaceArray<int, 128, hkContainerTempAllocator>::hkInplaceArray(int);
template hkInplaceArray<unsigned int, 64, hkContainerTempAllocator>::hkInplaceArray(int);
template hkInplaceArray<unsigned int, 128, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *, 32, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *, 128, hkContainerTempAllocator>::hkInplaceArray(int);
template hkInplaceArray<TraverseHelper<unsigned int, unsigned int, hkAabb16>::LevelData, 32, hkContainerTempAllocator>::hkInplaceArray(int);
template hkInplaceArray<UpdateWorkStruct, 64, hkContainerTempAllocator>::hkInplaceArray(int);
template hkInplaceArray<hknpBodyId, 64, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArrayAligned16<OptimizeStruct, 64, hkContainerTempAllocator>::hkInplaceArrayAligned16(int);
template hkInplaceArrayAligned16<hkAabb16, 64, hkContainerHeapAllocator>::hkInplaceArrayAligned16(int);
template hkLocalArray<unsigned char>::hkLocalArray(int);
template hkLocalArray<hkRadixSort::SortData32>::hkLocalArray(int);
template hkLocalBuffer<unsigned int>::hkLocalBuffer(int, char const *);
template hkLocalBuffer<KeyCenter2>::hkLocalBuffer(int, char const *);
template hkLocalBuffer<TreeSortData>::hkLocalBuffer(int, char const *);
template hkLocalBuffer<hkAabb16>::hkLocalBuffer(int, char const *);
template hkLocalBuffer<hknpBodyId>::hkLocalBuffer(int, char const *);
template hkPadSpu<KeyCenter2 *>::hkPadSpu();
template hkPadSpu<TreeSortData *>::hkPadSpu();
template hkPadSpu<hkAabb16 *>::hkPadSpu();
template hkPadSpu<hknpBodyId *>::hkPadSpu();
template hkRefPtr<hknpBroadPhaseConfig const>::hkRefPtr();
template hkArray<int, hkContainerTempAllocator>::~hkArray();
template hkArray<unsigned int, hkContainerTempAllocator>::~hkArray();
template hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *, hkContainerTempAllocator>::~hkArray();
template hkArray<BuildWorkStruct, hkContainerTempAllocator>::~hkArray();
template hkArray<TraverseHelper<unsigned int, unsigned int, hkAabb16>::LevelData, hkContainerTempAllocator>::~hkArray();
template hkArray<OptimizeStruct, hkContainerTempAllocator>::~hkArray();
template hkArray<hkRadixSort::SortData32, hkContainerHeapAllocator>::~hkArray();
template hkArray<UpdateWorkStruct, hkContainerTempAllocator>::~hkArray();
template hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *>::~hkArrayBase();
template hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *>::~hkArrayBase();
template hkArrayBase<BuildWorkStruct>::~hkArrayBase();
template hkArrayBase<TraverseHelper<unsigned int, unsigned int, hkAabb16>::LevelData>::~hkArrayBase();
template hkArrayBase<OptimizeStruct>::~hkArrayBase();
template hkArrayBase<hkRadixSort::SortData32>::~hkArrayBase();
template hkArrayBase<UpdateWorkStruct>::~hkArrayBase();
template hkInplaceArray<char, 1024, hkContainerTempAllocator>::~hkInplaceArray();
template hkInplaceArray<int, 128, hkContainerTempAllocator>::~hkInplaceArray();
template hkInplaceArray<unsigned int, 64, hkContainerTempAllocator>::~hkInplaceArray();
template hkInplaceArray<unsigned int, 128, hkContainerHeapAllocator>::~hkInplaceArray();
template hkInplaceArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *, 32, hkContainerHeapAllocator>::~hkInplaceArray();
template hkInplaceArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *, 128, hkContainerTempAllocator>::~hkInplaceArray();
template hkInplaceArray<TraverseHelper<unsigned int, unsigned int, hkAabb16>::LevelData, 32, hkContainerTempAllocator>::~hkInplaceArray();
template hkInplaceArray<UpdateWorkStruct, 64, hkContainerTempAllocator>::~hkInplaceArray();
template hkInplaceArray<hknpBodyId, 64, hkContainerHeapAllocator>::~hkInplaceArray();
template hkInplaceArrayAligned16<OptimizeStruct, 64, hkContainerTempAllocator>::~hkInplaceArrayAligned16();
template hkInplaceArrayAligned16<hkAabb16, 64, hkContainerHeapAllocator>::~hkInplaceArrayAligned16();
template hkLocalArray<unsigned char>::~hkLocalArray();
template hkLocalArray<hkRadixSort::SortData32>::~hkLocalArray();
template hkLocalBuffer<unsigned int>::~hkLocalBuffer();
template hkLocalBuffer<KeyCenter2>::~hkLocalBuffer();
template hkLocalBuffer<TreeSortData>::~hkLocalBuffer();
template hkLocalBuffer<hkAabb16>::~hkLocalBuffer();
template hkLocalBuffer<hknpBodyId>::~hkLocalBuffer();
template hkRefPtr<hknpBroadPhaseConfig const>::~hkRefPtr();
template void * hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::operator new(unsigned __int64);
template void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::operator delete(void *, unsigned __int64);
template void hkPadSpu<unsigned int *>::operator=(unsigned int *);
template void hkPadSpu<KeyCenter2 *>::operator=(KeyCenter2 *);
template void hkPadSpu<TreeSortData *>::operator=(TreeSortData *);
template void hkPadSpu<hkAabb16 *>::operator=(hkAabb16 *);
template void hkPadSpu<hknpBodyId *>::operator=(hknpBodyId *);
template void hkRefPtr<hknpBroadPhaseConfig const>::operator=(hknpBroadPhaseConfig const *);
template hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *& hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *>::operator[](int);
template hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *& hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *>::operator[](int);
template hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *const & hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *>::operator[](int) const;
template hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData & hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData>::operator[](int);
template hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData const & hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData>::operator[](int) const;
template TraverseHelper<unsigned int, unsigned int, hkAabb16>::LevelData & hkArrayBase<TraverseHelper<unsigned int, unsigned int, hkAabb16>::LevelData>::operator[](int);
template TraverseHelper<unsigned int, unsigned int, hkAabb16>::LevelData const & hkArrayBase<TraverseHelper<unsigned int, unsigned int, hkAabb16>::LevelData>::operator[](int) const;
template hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const & hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node>::operator[](int) const;
template OptimizeStruct & hkArrayBase<OptimizeStruct>::operator[](int);
template hkRadixSort::SortData32 & hkArrayBase<hkRadixSort::SortData32>::operator[](int);
template unsigned int & hkFixedArray<unsigned int>::operator[](int);
template KeyCenter2 & hkFixedArray<KeyCenter2>::operator[](int);
template TreeSortData & hkFixedArray<TreeSortData>::operator[](int);
template hkAabb16 & hkFixedArray<hkAabb16>::operator[](int);
template hknpBodyId & hkFixedArray<hknpBodyId>::operator[](int);
template struct EmitConversion<hkPadSpu<unsigned int *>, unsigned int *>;
template struct EmitConversion<hkPadSpu<KeyCenter2 *>, KeyCenter2 *>;
template struct EmitConversion<hkPadSpu<TreeSortData *>, TreeSortData *>;
template struct EmitConversion<hkPadSpu<hkAabb16 *>, hkAabb16 *>;
template struct EmitConversion<hkPadSpu<hknpBodyId *>, hknpBodyId *>;
template hknpBroadPhaseConfig const * hkRefPtr<hknpBroadPhaseConfig const>::operator->() const;
template unsigned int hkAlgorithm::less<hkAabb16>::operator()(hkAabb16 const &, hkAabb16 const &);
template void hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<BuildWorkStruct>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<TraverseHelper<unsigned int, unsigned int, hkAabb16>::LevelData>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<OptimizeStruct>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRadixSort::SortData32>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<UpdateWorkStruct>::_clearAndDeallocate(hkMemoryAllocator &);
template BuildWorkStruct & hkArrayBase<BuildWorkStruct>::_expandOne(hkMemoryAllocator &);
template hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData & hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *>::_pushBack(hkMemoryAllocator &, hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *const &);
template void hkArrayBase<OptimizeStruct>::_pushBack(hkMemoryAllocator &, OptimizeStruct const &);
template void hkArrayBase<UpdateWorkStruct>::_pushBack(hkMemoryAllocator &, UpdateWorkStruct const &);
template hkResult hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<BuildWorkStruct>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<TraverseHelper<unsigned int, unsigned int, hkAabb16>::LevelData>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkRadixSort::SortData32>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hknpBodyId>::_setDataUnchecked(hknpBodyId *, int, int);
template void hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<TraverseHelper<unsigned int, unsigned int, hkAabb16>::LevelData>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkRadixSort::SortData32>::_setSize(hkMemoryAllocator &, int);
template void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData::addFooter();
template hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *& hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *>::back();
template BuildWorkStruct & hkArrayBase<BuildWorkStruct>::back();
template OptimizeStruct & hkArrayBase<OptimizeStruct>::back();
template UpdateWorkStruct & hkArrayBase<UpdateWorkStruct>::back();
template unsigned char * hkArrayBase<unsigned char>::begin();
template hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData * hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData>::begin();
template hkRadixSort::SortData32 * hkArrayBase<hkRadixSort::SortData32>::begin();
template KeyCenter2 * hkFixedArray<KeyCenter2>::begin();
template TreeSortData * hkFixedArray<TreeSortData>::begin();
template hkAabb16 * hkFixedArray<hkAabb16>::begin();
template hknpBodyId * hkFixedArray<hknpBodyId>::begin();
template void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData::calcLeafAabb(hkAabb16 &) const;
template void hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *>::clear();
template void hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *>::clear();
template void hkArrayBase<BuildWorkStruct>::clear();
template void hkArrayBase<TraverseHelper<unsigned int, unsigned int, hkAabb16>::LevelData>::clear();
template void hkArrayBase<OptimizeStruct>::clear();
template void hkArrayBase<hkRadixSort::SortData32>::clear();
template void hkArrayBase<UpdateWorkStruct>::clear();
template void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData::clear();
template void hkArray<int, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<unsigned int, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<BuildWorkStruct, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<TraverseHelper<unsigned int, unsigned int, hkAabb16>::LevelData, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<OptimizeStruct, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<hkRadixSort::SortData32, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<UpdateWorkStruct, hkContainerTempAllocator>::clearAndDeallocate();
template void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::deallocateLeafDataIdx(unsigned int);
template void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::NodeManager::deleteNode(unsigned int);
template OptimizeStruct * hkArrayBase<OptimizeStruct>::expandByUnchecked(int);
template UpdateWorkStruct * hkArrayBase<UpdateWorkStruct>::expandByUnchecked(int);
template BuildWorkStruct & hkArray<BuildWorkStruct, hkContainerTempAllocator>::expandOne();
template hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData & hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData, hkContainerHeapAllocator>::expandOne();
template hkAabb16 & hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData::expandOne();
template int hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *>::getCapacity() const;
template int hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *>::getCapacity() const;
template int hkArrayBase<BuildWorkStruct>::getCapacity() const;
template int hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData>::getCapacity() const;
template int hkArrayBase<TraverseHelper<unsigned int, unsigned int, hkAabb16>::LevelData>::getCapacity() const;
template int hkArrayBase<OptimizeStruct>::getCapacity() const;
template int hkArrayBase<hkRadixSort::SortData32>::getCapacity() const;
template int hkArrayBase<UpdateWorkStruct>::getCapacity() const;
template hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node * hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::getChild(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *, int) const;
template unsigned int hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node::getChildIdx(int) const;
template int TraverseHelper<unsigned int, unsigned int, hkAabb16>::getLeftStartIdx(int) const;
template hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node * hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::getNode(unsigned int) const;
template hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const * hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::NodeManager::getNode(unsigned int) const;
template int TraverseHelper<unsigned int, unsigned int, hkAabb16>::getNumLeft(int) const;
template int hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::getNumObjPerLeaf() const;
template int TraverseHelper<unsigned int, unsigned int, hkAabb16>::getNumRight(int) const;
template int TraverseHelper<unsigned int, unsigned int, hkAabb16>::getRightStartIdx(int) const;
template hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node * hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::getRootNode() const;
template hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node * hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::getRootNodeNonZero() const;
template int hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *>::getSize() const;
template int hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *>::getSize() const;
template int hkArrayBase<BuildWorkStruct>::getSize() const;
template int hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData>::getSize() const;
template int hkArrayBase<OptimizeStruct>::getSize() const;
template int hkArrayBase<hkRadixSort::SortData32>::getSize() const;
template int hkArrayBase<UpdateWorkStruct>::getSize() const;
template struct Emit<hkVector4fComparison (*)(const hkcdRay &, const hkFourTransposedPointsf &, const hkFourTransposedPointsf &, const hkVector4f &), &hkcdIntersectRayAabbBundle>;
template struct Emit<const hkSimdFloat32 (*)(const hkVector4f &, const hkAabb &), &hkcdPointAaabbDistanceSquared>;
template struct Emit<hkVector4fComparison (*)(const hkVector4f &, const hkFourTransposedPointsf &, const hkFourTransposedPointsf &, const hkVector4f &), &hkcdRayDirectionAabbBundleIntersect>;
template void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData::incrementAge();
template hkBool hkArrayBase<unsigned int>::isEmpty() const;
template hkBool hkArrayBase<OptimizeStruct>::isEmpty() const;
template bool hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node::isLeaf() const;
template void hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *>::popBack(int);
template void hkArrayBase<BuildWorkStruct>::popBack(int);
template void hkArrayBase<OptimizeStruct>::popBack(int);
template void hkArrayBase<UpdateWorkStruct>::popBack(int);
template void hkArray<unsigned int, hkContainerTempAllocator>::pushBack(unsigned int const &);
template void hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *, hkContainerHeapAllocator>::pushBack(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *const &);
template void hkArray<OptimizeStruct, hkContainerTempAllocator>::pushBack(OptimizeStruct const &);
template void hkArray<UpdateWorkStruct, hkContainerTempAllocator>::pushBack(UpdateWorkStruct const &);
template void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData::quickSortAabbs();
template hkResult hkArray<BuildWorkStruct, hkContainerTempAllocator>::reserve(int);
template hkResult hkArray<hknpBodyId, hkContainerTempAllocator>::reserve(int);
template void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node::setChild(int, unsigned int);
template void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node::setLeafData(unsigned int);
template void hkArray<int, hkContainerTempAllocator>::setSize(int);
template void hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *, hkContainerTempAllocator>::setSize(int);
template void hkArray<TraverseHelper<unsigned int, unsigned int, hkAabb16>::LevelData, hkContainerTempAllocator>::setSize(int);
template void hkArray<hkRadixSort::SortData32, hkContainerHeapAllocator>::setSize(int);
template unsigned int * hkPadSpu<unsigned int *>::val() const;
template KeyCenter2 * hkPadSpu<KeyCenter2 *>::val() const;
template TreeSortData * hkPadSpu<TreeSortData *>::val() const;
template hkAabb16 * hkPadSpu<hkAabb16 *>::val() const;
template hknpBodyId * hkPadSpu<hknpBodyId *>::val() const;
template hkBool hkLocalArray<unsigned char>::wasReallocated() const;
template hkBool hkLocalArray<hkRadixSort::SortData32>::wasReallocated() const;
