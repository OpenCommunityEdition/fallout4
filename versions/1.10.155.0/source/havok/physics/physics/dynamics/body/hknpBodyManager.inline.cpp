// The inline functions and templates of headers that the original's compiler wrote out for hknpBodyManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkBitField;
class __declspec(dllexport) hknpBodyManager;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/bitfield/hkbitfield.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/dynamics/body/hknpbodymanager.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"
#include "havok/source/common/base/types/geometry/aabb16/hkaabb16.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodymanager.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyqualityid.h"

void (*phkMath_prefetch128)(const void *) = &hkMath::prefetch128;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
unsigned int (*phkMath_min2_unsigned_int_unsigned_int)(unsigned int, unsigned int) = &hkMath::min2<unsigned int, unsigned int>;
unsigned int (*phkMath_max2_unsigned_int_unsigned_int)(unsigned int, unsigned int) = &hkMath::max2<unsigned int, unsigned int>;
template unsigned char * hkMemoryAllocator::_blockAlloc<unsigned char>(int);
template void hkArrayUtil::construct<hkAabb16>(hkAabb16 *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpBodyManager::ScheduledBodyChange>(hknpBodyManager::ScheduledBodyChange *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkAabb16>(hkAabb16 *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpBody>(hknpBody *, int, hkTrait::TraitBool<1>);
template hknpBody * hkAlignedAllocate<hknpBody>(int, int, int);
template void hkAlignedDeallocate<hknpBody>(hknpBody *);
template unsigned char * hkMemHeapBlockAlloc<unsigned char>(int);
template void hkMemHeapBlockFree<unsigned char>(unsigned char *, int);
template hkArray<hknpBodyManager::ScheduledBodyChange, hkContainerHeapAllocator>::hkArray();
template hkArray<hkAabb16, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpBody, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpBodyManager::ScheduledBodyChange>::hkArrayBase();
template hkArrayBase<hkAabb16>::hkArrayBase();
template hkArrayBase<hknpBody>::hkArrayBase();
template hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::hkBitFieldBase(unsigned int *, int, int);
template hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>::hkBitFieldStorage(unsigned int *, int, int);
template hkMap<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>, hkContainerHeapAllocator>::hkMap(int);
template hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::hkMapBase(hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::InternalInitializer);
template hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::hkMapBase(void *, int);
template hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::hkMapBase();
template hkArray<hknpBodyManager::ScheduledBodyChange, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkAabb16, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpBody, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpBodyManager::ScheduledBodyChange>::~hkArrayBase();
template hkArrayBase<hkAabb16>::~hkArrayBase();
template hkArrayBase<hknpBody>::~hkArrayBase();
template hkMap<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>, hkContainerHeapAllocator>::~hkMap();
template hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::~hkMapBase();
template void * hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::operator new(unsigned __int64);
template void * hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::operator new(unsigned __int64, void *);
template void hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::operator delete(void *, void *);
template void hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::operator delete(void *, unsigned __int64);
template void * hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::operator new[](unsigned __int64, void *);
template void hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::operator delete[](void *, void *);
template void hkArrayBase<hknpBodyManager::ScheduledBodyChange>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkAabb16>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpBody>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkAabb16>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hknpBody>::_setData(hknpBody *, int, int, hkTrait::TraitBool<1>);
template void hkArrayBase<hknpBody>::_setDataUnchecked(hknpBody *, int, int);
template void hkArrayBase<hkAabb16>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkStringPtr>::_setSize(hkMemoryAllocator &, int, hkStringPtr const &);
template unsigned int * hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::accessWords();
template void hkFlags<hknpBodyManager::ScheduledBodyFlagsEnum, unsigned short>::andWith(unsigned short);
template hkAabb16 * hkArrayBase<hkAabb16>::begin();
template void hkArrayBase<hknpBodyManager::ScheduledBodyChange>::clear();
template void hkArrayBase<hkAabb16>::clear();
template void hkArrayBase<hknpBody>::clear();
template void hkFlags<hknpBodyManager::ScheduledBodyFlagsEnum, unsigned short>::clear();
template void hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::clear();
template void hkArray<hknpBodyManager::ScheduledBodyChange, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkAabb16, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpBody, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::clearAndDeallocate(hkMemoryAllocator &);
template unsigned int hkMapOperations<unsigned short>::equal(unsigned short, unsigned short);
template hknpBodyId * hkArrayBase<hknpBodyId>::expandByUnchecked(int);
template Dummy * hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::findKey(unsigned short) const;
template hkResult hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::get(unsigned short, hknpBodyManager::PropertyBuffer **) const;
template int hkArrayBase<hkAabb16>::getCapacity() const;
template int hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::getCapacity() const;
template Dummy * hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::getIterator() const;
template unsigned short hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::getKey(Dummy *) const;
template int hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::getMemSize() const;
template void * hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::getMemStart() const;
template Dummy * hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::getNext(Dummy *) const;
template int hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::getNumWords() const;
template int hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::getNumWordsRequired(int);
template int hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::getOffset() const;
template int hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::getSize() const;
template int hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::getSizeInBytesFor(int);
template hknpBodyManager::PropertyBuffer * hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::getValue(Dummy *) const;
template hknpBodyManager::PropertyBuffer * hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::getWithDefault(unsigned short, hknpBodyManager::PropertyBuffer *) const;
template unsigned int const * hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::getWords() const;
template hkBool hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::hasKey(unsigned short) const;
template unsigned int hkMapOperations<unsigned short>::hash(unsigned short, unsigned int);
template void hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::init(void *, int);
template unsigned int hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::insert(hkMemoryAllocator &, unsigned short, hknpBodyManager::PropertyBuffer *);
template void hkMapOperations<unsigned short>::invalidate(unsigned short &);
template hkBool hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::isOk() const;
template unsigned int hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::isPower2(unsigned int);
template bool hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant>::isValid() const;
template hkBool hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::isValid(Dummy *) const;
template unsigned int hkMapOperations<unsigned short>::isValid(unsigned short);
template hkResult hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::remove(unsigned short);
template hkResult hkArray<hknpBodyId, hkContainerHeapAllocator>::reserve(int);
template void hkMap<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>, hkContainerHeapAllocator>::reserve(int);
template void hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::reserve(hkMemoryAllocator &, int);
template hkResult hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::resizeTable(hkMemoryAllocator &, int);
template void hkArrayBase<hknpBody>::setDataUserFree(hknpBody *, int, int);
template void hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::setOwnedData(void *, int, int);
template void hkArray<hkAabb16, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkStringPtr, hkContainerHeapAllocator>::setSize(int, hkStringPtr const &);
template void hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::setValue(Dummy *, hknpBodyManager::PropertyBuffer *);
template unsigned int hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::tryInsert(hkMemoryAllocator &, unsigned short, hknpBodyManager::PropertyBuffer *, hkResult &);
template hkBool hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>>::wasReallocated() const;
