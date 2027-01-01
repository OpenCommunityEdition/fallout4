// The inline functions and templates of headers that the original's compiler wrote out for hkgpConvexHull.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkgpConvexHull;
class __declspec(dllexport) hkSimdFloat32;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/internal/geometryprocessing/convexhull/hkgpconvexhull.h"

template void hkArray<int, hkContainerHeapAllocator>::append<int>(hkArrayBase<int> const &);
template void hkArrayUtil::construct<hkArray<int, hkContainerHeapAllocator>>(hkArray<int, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<int>(int *, int, int const *, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkgpConvexHull *>(hkgpConvexHull **, int, hkgpConvexHull *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkgpConvexHull *>(hkgpConvexHull **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkArray<int, hkContainerHeapAllocator>>(hkArray<int, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkAlgorithm::explicitStackQuickSort<unsigned int>(unsigned int *, int);
template hkSimdFloat32 const hkSimdFloat32::getConstant<22>();
template void hkMemUtil::memCpyOneAligned<32, 16>(void *, void const *);
template void hkAlgorithm::swap<int>(int &, int &);
template void hkAlgorithm::swap<hkSimdFloat32>(hkSimdFloat32 &, hkSimdFloat32 &);
template hkArray<unsigned int, hkContainerTempAllocator>::hkArray<unsigned int, hkContainerTempAllocator>();
template hkArray<hkArray<int, hkContainerHeapAllocator>, hkContainerHeapAllocator>::hkArray<hkArray<int, hkContainerHeapAllocator>, hkContainerHeapAllocator>();
template hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::hkArrayBase<hkArray<int, hkContainerHeapAllocator>>();
template hkInplaceArray<unsigned short, 32, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkArray<hkArray<int, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArray<hkArray<int, hkContainerHeapAllocator>, hkContainerHeapAllocator>();
template hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::~hkArrayBase<hkArray<int, hkContainerHeapAllocator>>();
template hkInplaceArray<unsigned short, 32, hkContainerHeapAllocator>::~hkInplaceArray<unsigned short, 32, hkContainerHeapAllocator>();
template hkgpConvexHull *& hkArrayBase<hkgpConvexHull *>::operator[](int);
template hkArray<int, hkContainerHeapAllocator> & hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::operator[](int);
template void hkArrayBase<int>::_append(hkMemoryAllocator &, int const *, int);
template void hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkgpConvexHull *>::_pushBack(hkMemoryAllocator &, hkgpConvexHull *const &);
template hkResult hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::_setSize(hkMemoryAllocator &, int);
template void hkArray<int, hkContainerHeapAllocator>::append(int const *, int);
template void hkArrayBase<hkgpConvexHull *>::clear();
template void hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::clear();
template void hkArray<hkArray<int, hkContainerHeapAllocator>, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkgpConvexHull *>::getCapacity() const;
template int hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::getCapacity() const;
template int hkArrayBase<hkgpConvexHull *>::getSize() const;
template int hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::getSize() const;
template unsigned __int64 hkPointerMap<unsigned __int64, unsigned __int64, hkContainerHeapAllocator>::getWithDefault(unsigned __int64, unsigned __int64) const;
template int hkArrayBase<unsigned int>::lastIndexOf(unsigned int const &) const;
template void hkArray<int, hkContainerTempAllocator>::pushBack(int const &);
template void hkArray<hkgpConvexHull *, hkContainerHeapAllocator>::pushBack(hkgpConvexHull *const &);
template void hkArrayBase<int>::pushBackUnchecked(int const &);
template hkResult hkPointerMap<unsigned __int64, unsigned __int64, hkContainerHeapAllocator>::remove(unsigned __int64);
template void hkArrayBase<hkgpConvexHull *>::removeAt(int);
template hkResult hkArray<unsigned char, hkContainerHeapAllocator>::reserve(int);
template hkResult hkArray<unsigned int, hkContainerTempAllocator>::reserve(int);
template void hkArray<hkArray<int, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int);
