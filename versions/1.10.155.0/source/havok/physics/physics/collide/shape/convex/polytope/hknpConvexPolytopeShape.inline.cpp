// The inline functions and templates of headers that the original's compiler wrote out for hknpConvexPolytopeShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkSimdFloat32;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/relarray/hkrelarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/internal/geometryprocessing/convexhull/hkgpconvexhull.h"

template void hkMemUtil::memCpy<1>(void *, void const *, int);
template hkArray<unsigned char, hkContainerHeapAllocator>::hkArray(unsigned char *, int, int);
template hkArrayBase<unsigned char>::hkArrayBase(unsigned char *, int, int);
template hkInplaceArray<unsigned char, 64, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkRefPtr<hkgpConvexHull>::hkRefPtr<hkgpConvexHull>();
template hkInplaceArray<unsigned char, 64, hkContainerHeapAllocator>::~hkInplaceArray<unsigned char, 64, hkContainerHeapAllocator>();
template hkRefPtr<hkgpConvexHull>::~hkRefPtr<hkgpConvexHull>();
template void hkRefPtr<hkgpConvexHull>::operator=(hkgpConvexHull *);
template unsigned char const & hkRelArray<unsigned char>::operator[](int) const;
template hkgpConvexHull * hkRefPtr<hkgpConvexHull>::operator->() const;
template void hkArrayBase<unsigned char>::_setSize(hkMemoryAllocator &, int);
template int * hkArrayBase<int>::begin();
template unsigned char const * hkRelArray<unsigned char>::begin() const;
template unsigned short hkRelArray<unsigned char>::getOffset() const;
template unsigned short hkRelArray<unsigned char>::getSize() const;
template void hkRefPtr<hkgpConvexHull>::setAndDontIncrementRefCount(hkgpConvexHull *);
template void hkArray<unsigned char, hkContainerHeapAllocator>::setSize(int);
