// The inline functions and templates of headers that the original's compiler wrote out for hkcdSimdTree.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkcdFourAabb;
class __declspec(dllexport) hkIntVector;

#include <new>
#include "external/depot/clients/bethesda/2014_1_0/source/geometry/internal/datastructures/simdtree/hkcdsimdtree.inl"
#include "external/depot/clients/bethesda/2014_1_0/source/geometry/internal/datastructures/simdtree/hkcdsimdtree.local.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/geometry/internal/datastructures/simdtree/hkcdsimdtree.h"
#include "havok/geometry/internal/types/hkcdfouraabb.h"
#include "havok/source/common/base/container/array/hkarray.h"

int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
template unsigned int hkVector4fComparison::allAreSet<15>() const;
template void hkArrayUtil::constructWithCopy<bool>(bool *, int, bool const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkcdDynamicSimdTree::Location>(hkcdDynamicSimdTree::Location *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<bool>(bool *, int, hkTrait::TraitBool<1>);
template int hkVector4f::getIndexOfMinComponent<4>() const;
template void hkVector4f::setHorizontalMin<4>(hkVector4f const &);
template void hkIntVector::setShiftLeft32<1>(hkIntVector const &);
template void hkIntVector::store<4, (hkMathIoMode)2>(unsigned int *) const;
template void hkMath::swap<hkcdSimdTreeUtils::Build::Range *>(hkcdSimdTreeUtils::Build::Range *&, hkcdSimdTreeUtils::Build::Range *&);
template void hkMath::swap<hkVector4f>(hkVector4f &, hkVector4f &);
template hkArray<hkcdSimdTree::Node, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<bool, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkcdSimdTree::Node>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<bool>::hkArrayBase();
template hkInplaceArray<int, 64, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkArray<bool, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<bool>::~hkArrayBase();
template hkInplaceArray<int, 64, hkContainerHeapAllocator>::~hkInplaceArray();
template hkcdDynamicSimdTree::Location & hkArrayBase<hkcdDynamicSimdTree::Location>::operator[](int);
template hkcdDynamicSimdTree::Location const & hkArrayBase<hkcdDynamicSimdTree::Location>::operator[](int) const;
template bool & hkArrayBase<bool>::operator[](int);
template void hkArrayBase<bool>::_clearAndDeallocate(hkMemoryAllocator &);
template hkcdSimdTree::Node * hkArrayBase<hkcdSimdTree::Node>::_expandBy(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkcdDynamicSimdTree::Location>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<bool>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<bool>::_setSize(hkMemoryAllocator &, int, bool const &);
template hkcdSimdTree::Node * hkArrayBase<hkcdSimdTree::Node>::begin();
template void hkArrayBase<hkcdDynamicSimdTree::Location>::clear();
template void hkArrayBase<bool>::clear();
template void hkArray<bool, hkContainerHeapAllocator>::clearAndDeallocate();
template hkcdSimdTree::Node * hkArray<hkcdSimdTree::Node, hkContainerHeapAllocator>::expandBy(int);
template int hkArrayBase<hkcdDynamicSimdTree::Location>::getCapacity() const;
template int hkArrayBase<bool>::getCapacity() const;
template int hkArrayBase<hkcdDynamicSimdTree::Location>::getSize() const;
template hkResult hkArray<hkcdDynamicSimdTree::Location, hkContainerHeapAllocator>::reserve(int);
template hkResult hkArray<hkcdSimdTree::Node, hkContainerHeapAllocator>::reserve(int);
template void hkArray<bool, hkContainerHeapAllocator>::setSize(int, bool const &);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hkcdSimdTree::TransposedAabb(); }
void EmitCall2(hkcdSimdTree::IParallelBuild::IRunnable *p) { p->hkcdSimdTree::IParallelBuild::IRunnable::~IRunnable(); }
#pragma inline_depth()
