// The inline functions and templates of headers that the original's compiler wrote out for hknpMotionPropertiesLibrary.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hknpMotionPropertiesLibrary;
class __declspec(dllexport) hknpMotionProperties;
#endif

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/freelistarray/hkfreelistarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionmanager.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionproperties.h"
#ifdef BETAVERSION
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertieslibrary.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void hkArrayUtil::construct<hkFreeListArrayElement<hknpMotionProperties>>(hkFreeListArrayElement<hknpMotionProperties> *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkFreeListArrayElement<hknpMotionProperties>>(hkFreeListArrayElement<hknpMotionProperties> *, int, hkTrait::TraitBool<1>);
template unsigned int * hkAllocateStack<unsigned int>(int, char const *);
template void hkDeallocateStack<unsigned int>(unsigned int *, int);
template hkArray<hkFreeListArrayElement<hknpMotionProperties>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkFreeListArrayElement<hknpMotionProperties>, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkFreeListArrayElement<hknpMotionProperties>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkFreeListArrayElement<hknpMotionProperties>>::hkArrayBase();
template hkLocalArray<unsigned int>::hkLocalArray(int);
template hkArray<hkFreeListArrayElement<hknpMotionProperties>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkFreeListArrayElement<hknpMotionProperties>>::~hkArrayBase();
template hkLocalArray<unsigned int>::~hkLocalArray();
template hkFreeListArrayElement<hknpMotionProperties> & hkArrayBase<hkFreeListArrayElement<hknpMotionProperties>>::operator[](int);
template void hkArrayBase<hkFreeListArrayElement<hknpMotionProperties>>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkFreeListArrayElement<hknpMotionProperties>>::_reserveExactly(hkMemoryAllocator &, int);
template void hkArrayBase<hkFreeListArrayElement<hknpMotionProperties>>::clear();
template void hkArray<hkFreeListArrayElement<hknpMotionProperties>, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkFreeListArrayElement<hknpMotionProperties>>::getCapacity() const;
template int hkArrayBase<hkFreeListArrayElement<hknpMotionProperties>>::getSize() const;
template struct Emit<bool (hknpMotionManager::MotionIterator::*)() const, &hknpMotionManager::MotionIterator::isValid>;
template hkResult hkArray<hkFreeListArrayElement<hknpMotionProperties>, hkContainerHeapAllocator>::reserveExactly(int);
template hkBool hkLocalArray<unsigned int>::wasReallocated() const;
