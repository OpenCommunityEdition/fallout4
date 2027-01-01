// The inline functions and templates of headers that the original's compiler wrote out for hkSetReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkIntRealPair;
class __declspec(dllexport) hkSetIntFloatPair;
class __declspec(dllexport) hkSetUint32;
class __declspec(dllexport) hkSetUint64;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/container/set/hkset.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hkIntRealPair>(hkIntRealPair *, int, hkTrait::TraitBool<1>);
template hkArray<hkIntRealPair, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<unsigned __int64, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkIntRealPair>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<unsigned __int64>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkSet<unsigned int, hkContainerHeapAllocator, hkMapOperations<unsigned int>>::hkSet(hkFinishLoadedObjectFlag);
template hkSet<hkIntRealPair, hkContainerHeapAllocator, hkMapOperations<hkIntRealPair>>::hkSet(hkFinishLoadedObjectFlag);
template hkSet<unsigned __int64, hkContainerHeapAllocator, hkMapOperations<unsigned __int64>>::hkSet(hkFinishLoadedObjectFlag);
template hkArray<hkIntRealPair, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkIntRealPair>::~hkArrayBase();
template hkSet<unsigned int, hkContainerHeapAllocator, hkMapOperations<unsigned int>>::~hkSet();
template hkSet<hkIntRealPair, hkContainerHeapAllocator, hkMapOperations<hkIntRealPair>>::~hkSet();
template hkSet<unsigned __int64, hkContainerHeapAllocator, hkMapOperations<unsigned __int64>>::~hkSet();
template void * hkSet<unsigned int, hkContainerHeapAllocator, hkMapOperations<unsigned int>>::operator new(unsigned __int64, void *);
template void * hkSet<hkIntRealPair, hkContainerHeapAllocator, hkMapOperations<hkIntRealPair>>::operator new(unsigned __int64, void *);
template void * hkSet<unsigned __int64, hkContainerHeapAllocator, hkMapOperations<unsigned __int64>>::operator new(unsigned __int64, void *);
template void hkSet<unsigned int, hkContainerHeapAllocator, hkMapOperations<unsigned int>>::operator delete(void *, unsigned __int64);
template void hkSet<hkIntRealPair, hkContainerHeapAllocator, hkMapOperations<hkIntRealPair>>::operator delete(void *, unsigned __int64);
template void hkSet<unsigned __int64, hkContainerHeapAllocator, hkMapOperations<unsigned __int64>>::operator delete(void *, unsigned __int64);
template void hkArrayBase<hkIntRealPair>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkIntRealPair>::clear();
template void hkArray<hkIntRealPair, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkIntRealPair>::getCapacity() const;
