// The inline functions and templates of headers that the original's compiler wrote out for hknpStaticCompoundShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpShapeKeyMask;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/collide/shape/hknpshapekeymask.h"
#ifdef BETAVERSION
#include "havok/source/common/base/types/hkbasetypes.h"
#endif

template unsigned __int64 * hkMemoryAllocator::_bufAlloc<unsigned __int64>(int &);
template void hkMemoryAllocator::_bufFree<unsigned __int64>(void *, int);
template void hkArrayUtil::constructWithArray<unsigned __int64>(unsigned __int64 *, int, unsigned __int64 const *, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hknpShapeKeyMask *>(hknpShapeKeyMask **, int, hknpShapeKeyMask *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<unsigned __int64>(unsigned __int64 *, int, unsigned __int64 const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpShapeKeyMask *>(hknpShapeKeyMask **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<unsigned __int64>(unsigned __int64 *, int, hkTrait::TraitBool<1>);
template hkSimdFloat32 const hkSimdFloat32::getConstant<27>();
template void hkMath::swap<unsigned __int64>(unsigned __int64 &, unsigned __int64 &);
template hkArray<unsigned int, hkContainerHeapAllocator>::hkArray<unsigned int, hkContainerHeapAllocator>();
template hkArray<hknpShapeKeyMask *, hkContainerHeapAllocator>::hkArray<hknpShapeKeyMask *, hkContainerHeapAllocator>();
template hkArray<unsigned __int64, hkContainerHeapAllocator>::hkArray(unsigned __int64 *, int, int);
template hkArray<unsigned __int64, hkContainerHeapAllocator>::hkArray<unsigned __int64, hkContainerHeapAllocator>();
template hkArrayBase<hknpShapeKeyMask *>::hkArrayBase<hknpShapeKeyMask *>();
template hkArrayBase<unsigned __int64>::hkArrayBase(unsigned __int64 *, int, int);
template hkArrayBase<unsigned __int64>::hkArrayBase<unsigned __int64>();
template hkInplaceArray<unsigned __int64, 64, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkArray<hknpShapeKeyMask *, hkContainerHeapAllocator>::~hkArray<hknpShapeKeyMask *, hkContainerHeapAllocator>();
template hkArray<unsigned __int64, hkContainerHeapAllocator>::~hkArray<unsigned __int64, hkContainerHeapAllocator>();
template hkArrayBase<hknpShapeKeyMask *>::~hkArrayBase<hknpShapeKeyMask *>();
template hkArrayBase<unsigned __int64>::~hkArrayBase<unsigned __int64>();
template hkInplaceArray<unsigned __int64, 64, hkContainerHeapAllocator>::~hkInplaceArray<unsigned __int64, 64, hkContainerHeapAllocator>();
template hkArray<unsigned __int64, hkContainerHeapAllocator> & hkArray<unsigned __int64, hkContainerHeapAllocator>::operator=(hkArray<unsigned __int64, hkContainerHeapAllocator> const &);
template hknpShapeKeyMask *& hkArrayBase<hknpShapeKeyMask *>::operator[](int);
template unsigned __int64 & hkArrayBase<unsigned __int64>::operator[](int);
template void hkArrayBase<unsigned __int64>::_append(hkMemoryAllocator &, unsigned __int64 const *, int);
template void hkArrayBase<hknpShapeKeyMask *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<unsigned __int64>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<unsigned __int64>::_pushBack(hkMemoryAllocator &, unsigned __int64 const &);
template hkResult hkArrayBase<hknpShapeKeyMask *>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<unsigned __int64>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<unsigned int>::_setSize(hkMemoryAllocator &, int, unsigned int const &);
template void hkArrayBase<hknpShapeKeyMask *>::_setSize(hkMemoryAllocator &, int, hknpShapeKeyMask *const &);
template void hkArrayBase<unsigned __int64>::_setSize(hkMemoryAllocator &, int, unsigned __int64 const &);
template void hkArray<unsigned __int64, hkContainerHeapAllocator>::append(unsigned __int64 const *, int);
template unsigned __int64 & hkArrayBase<unsigned __int64>::back();
template unsigned __int64 * hkArrayBase<unsigned __int64>::begin();
template void hkArrayBase<hknpShapeKeyMask *>::clear();
template void hkArrayBase<unsigned __int64>::clear();
template void hkArray<hknpShapeKeyMask *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<unsigned __int64, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<unsigned __int64>::copy(unsigned __int64 *, unsigned __int64 const *, int);
template hkArrayBase<unsigned __int64> & hkArrayBase<unsigned __int64>::copyFromArray(hkMemoryAllocator &, hkArrayBase<unsigned __int64> const &, hkTrait::TraitBool<1>);
template int hkArrayBase<hknpShapeKeyMask *>::getCapacity() const;
template int hkArrayBase<unsigned __int64>::getCapacity() const;
template int hkArrayBase<hknpShapeKeyMask *>::getSize() const;
template int hkArrayBase<unsigned __int64>::getSize() const;
template void hkArrayBase<unsigned __int64>::popBack(int);
template void hkArray<unsigned __int64, hkContainerHeapAllocator>::pushBack(unsigned __int64 const &);
template void hkArrayBase<unsigned __int64>::pushBackUnchecked(unsigned __int64 const &);
template void hkArrayBase<unsigned __int64>::removeAt(int);
template hkResult hkArray<unsigned __int64, hkContainerHeapAllocator>::reserve(int);
template void hkArray<unsigned int, hkContainerHeapAllocator>::setSize(int, unsigned int const &);
template void hkArray<hknpShapeKeyMask *, hkContainerHeapAllocator>::setSize(int, hknpShapeKeyMask *const &);
template void hkArray<unsigned __int64, hkContainerHeapAllocator>::setSize(int, unsigned __int64 const &);
template void hkArray<unsigned __int64, hkContainerHeapAllocator>::swap(hkArray<unsigned __int64, hkContainerHeapAllocator> &);

#ifdef BETAVERSION
template hkPadSpu<int>::hkPadSpu<int>();
template void hkPadSpu<int>::operator=(int);
#endif
