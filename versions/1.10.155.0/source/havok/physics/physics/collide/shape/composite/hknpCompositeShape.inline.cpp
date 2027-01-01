// The inline functions and templates of headers that the original's compiler wrote out for hknpCompositeShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpCompositeShape;
class __declspec(dllexport) hkStringBuf;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstringbuf.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/collide/shape/composite/hknpcompositeshape.h"
#include "havok/physics/physics/collide/shape/composite/hknpsparsecompactmap.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/collide/shape/composite/hknpcompositeshape.h"
#include "havok/source/physics/physics/collide/shape/composite/hknpsparsecompactmap.h"

int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
template void hkArrayUtil::construct<char>(char *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hknpSparseCompactMapUtil::Entry>(hknpSparseCompactMapUtil::Entry *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<unsigned short>(unsigned short *, int, unsigned short const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpSparseCompactMapUtil::Entry>(hknpSparseCompactMapUtil::Entry *, int, hkTrait::TraitBool<0>);
template hkArray<char, hkContainerTempAllocator>::hkArray(char *, int, int);
template hkArray<unsigned short, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpSparseCompactMapUtil::Entry, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<unsigned short>::hkArrayBase();
template hkArrayBase<hknpSparseCompactMapUtil::Entry>::hkArrayBase();
template hkInplaceArray<char, 128, hkContainerTempAllocator>::hkInplaceArray(int);
template hkArray<char, hkContainerTempAllocator>::~hkArray();
template hkArray<hknpSparseCompactMapUtil::Entry, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpSparseCompactMapUtil::Entry>::~hkArrayBase();
template hkInplaceArray<char, 128, hkContainerTempAllocator>::~hkInplaceArray();
template char & hkArrayBase<char>::operator[](int);
template hknpSparseCompactMapUtil::Entry & hkArrayBase<hknpSparseCompactMapUtil::Entry>::operator[](int);
template void hkArrayBase<hknpSparseCompactMapUtil::Entry>::_clearAndDeallocate(hkMemoryAllocator &);
template hknpSparseCompactMapUtil::Entry & hkArrayBase<hknpSparseCompactMapUtil::Entry>::_expandOne(hkMemoryAllocator &);
template hkResult hkArrayBase<unsigned short>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hknpSparseCompactMapUtil::Entry>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<char>::_setSize(hkMemoryAllocator &, int);
template char const * hkArrayBase<char>::begin() const;
template void hkArrayBase<hknpSparseCompactMapUtil::Entry>::clear();
template void hkArray<char, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<hknpSparseCompactMapUtil::Entry, hkContainerHeapAllocator>::clearAndDeallocate();
template hknpSparseCompactMapUtil::Entry & hkArray<hknpSparseCompactMapUtil::Entry, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hknpSparseCompactMapUtil::Entry>::getCapacity() const;
template void hkArrayBase<unsigned short>::pushBackUnchecked(unsigned short const &);
template hkResult hkArray<unsigned short, hkContainerHeapAllocator>::reserve(int);
template hkResult hkArray<hknpSparseCompactMapUtil::Entry, hkContainerHeapAllocator>::reserve(int);
template void hkArray<char, hkContainerTempAllocator>::setSize(int);
