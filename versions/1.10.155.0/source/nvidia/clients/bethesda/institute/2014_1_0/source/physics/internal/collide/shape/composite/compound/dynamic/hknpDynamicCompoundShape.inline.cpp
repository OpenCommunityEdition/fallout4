// The inline functions and templates of headers that the original's compiler wrote out for hknpDynamicCompoundShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/shape/hknpshapekeymask.h"
#include "havok/source/physics/physics/collide/shape/hknpshapetype.h"
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/types/hktrait.h"
#endif

template unsigned short * hkAllocateStack<unsigned short>(int, char const *);
template void hkDeallocateStack<unsigned short>(unsigned short *, int);
template void hkMemUtil::memCpyOneAligned<2, 2>(void *, void const *);
template hkArray<unsigned short, hkContainerHeapAllocator>::hkArray(unsigned short *, int, int);
template hkArrayBase<unsigned short>::hkArrayBase(unsigned short *, int, int);
template hkInplaceArray<unsigned short, 64, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkLocalArray<unsigned short>::hkLocalArray(int);
template hkInplaceArray<unsigned short, 64, hkContainerHeapAllocator>::~hkInplaceArray<unsigned short, 64, hkContainerHeapAllocator>();
template hkLocalArray<unsigned short>::~hkLocalArray<unsigned short>();
template hkBool hkEnum<hknpCollisionDispatchType::Enum, unsigned char>::operator!=(hknpCollisionDispatchType::Enum) const;
template hknpShapeKeyMask *const & hkArrayBase<hknpShapeKeyMask *>::operator[](int) const;
template unsigned short & hkArrayBase<unsigned short>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<unsigned short>::_setSize(hkMemoryAllocator &, int, unsigned short const &);
template unsigned short & hkArrayBase<unsigned short>::back();
template unsigned short * hkArrayBase<unsigned short>::begin();
template unsigned short & hkArray<unsigned short, hkContainerHeapAllocator>::expandOne();
template void hkArrayBase<unsigned short>::popBack(int);
template void hkArrayBase<unsigned short>::removeAt(int);
template void hkArray<unsigned short, hkContainerHeapAllocator>::setSize(int, unsigned short const &);
template void hkArray<unsigned short, hkContainerHeapAllocator>::swap(hkArray<unsigned short, hkContainerHeapAllocator> &);
template hkBool hkLocalArray<unsigned short>::wasReallocated() const;

#ifdef BETAVERSION
template void hkArrayUtil::constructWithArray<unsigned short>(unsigned short *, int, unsigned short const *, hkTrait::TraitBool<1>);
template void hkArrayBase<unsigned short>::_append(hkMemoryAllocator &, unsigned short const *, int);
template void hkArray<unsigned short, hkContainerHeapAllocator>::append(unsigned short const *, int);
#endif
