// The inline functions and templates of headers that the original's compiler wrote out for hknpMotionPropertiesLibrary.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpMotionPropertiesLibrary;
class __declspec(dllexport) hknpMotionProperties;
class __declspec(dllexport) hknpMotion;

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/dynamics/body/hknpbodyqualitylibrary.h"
#include "havok/physics/physics/dynamics/world/commands/hknpinternalcommands.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/container/commandstream/hkcommandstream.h"
#include "havok/source/common/base/container/freelistarray/hkfreelistarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"
#include "havok/source/physics/physics/dynamics/material/hknpmateriallibrary.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotion.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionmanager.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionproperties.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertieslibrary.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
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
template hkFreeListArray<hknpMotionProperties, hknpMotionPropertiesId, 8, hknpMotionProperties::FreeListArrayOperations>::hkFreeListArray(hkFinishLoadedObjectFlag);
template hkFreeListArray<hknpMotionProperties, hknpMotionPropertiesId, 8, hknpMotionProperties::FreeListArrayOperations>::hkFreeListArray();
template hkLocalArray<unsigned int>::hkLocalArray(int);
template hkArray<hkFreeListArrayElement<hknpMotionProperties>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkFreeListArrayElement<hknpMotionProperties>>::~hkArrayBase();
template hkBitFieldBase<hkBitFieldStorage<hkLocalArray<unsigned int>>>::~hkBitFieldBase();
template hkBitFieldStorage<hkLocalArray<unsigned int>>::~hkBitFieldStorage();
template hkFreeListArray<hknpMotionProperties, hknpMotionPropertiesId, 8, hknpMotionProperties::FreeListArrayOperations>::~hkFreeListArray();
template hkLocalArray<unsigned int>::~hkLocalArray();
template hkFreeListArrayElement<hknpMotionProperties> & hkArrayBase<hkFreeListArrayElement<hknpMotionProperties>>::operator[](int);
template hknpMotionProperties & hkFreeListArray<hknpMotionProperties, hknpMotionPropertiesId, 8, hknpMotionProperties::FreeListArrayOperations>::operator[](hknpMotionPropertiesId);
template void hkFreeListArray<hknpMotionProperties, hknpMotionPropertiesId, 8, hknpMotionProperties::FreeListArrayOperations>::_clear(hkTrait::TraitBool<1>);
template void hkArrayBase<hkFreeListArrayElement<hknpMotionProperties>>::_clearAndDeallocate(hkMemoryAllocator &);
template unsigned int hkFreeListArray<hknpMotionProperties, hknpMotionPropertiesId, 8, hknpMotionProperties::FreeListArrayOperations>::_isAllocated(hknpMotionPropertiesId, hkTrait::TraitBool<1>) const;
template hkResult hkArrayBase<hkFreeListArrayElement<hknpMotionProperties>>::_reserveExactly(hkMemoryAllocator &, int);
template void hkBitFieldBase<hkBitFieldStorage<hkLocalArray<unsigned int>>>::assignAll(int);
template hknpMotion const * hkArrayBase<hknpMotion>::begin() const;
template void hkArrayBase<hkFreeListArrayElement<hknpMotionProperties>>::clear();
template void hkFreeListArray<hknpMotionProperties, hknpMotionPropertiesId, 8, hknpMotionProperties::FreeListArrayOperations>::clear();
template void hkArray<hkFreeListArrayElement<hknpMotionProperties>, hkContainerHeapAllocator>::clearAndDeallocate();
template hkFreeListArrayElement<hknpMotionProperties> * hkArrayBase<hkFreeListArrayElement<hknpMotionProperties>>::expandByUnchecked(int);
template int hkBitFieldBase<hkBitFieldStorage<hkLocalArray<unsigned int>>>::get(int) const;
template int hkArrayBase<hkFreeListArrayElement<hknpMotionProperties>>::getCapacity() const;
template int hkFreeListArray<hknpMotionProperties, hknpMotionPropertiesId, 8, hknpMotionProperties::FreeListArrayOperations>::getCapacity() const;
template int hkBitFieldStorage<hkLocalArray<unsigned int>>::getOffset() const;
template int hkArrayBase<hkFreeListArrayElement<hknpMotionProperties>>::getSize() const;
template hkArray<hknpMotionProperties, hkContainerHeapAllocator> const & hkFreeListArray<hknpMotionProperties, hknpMotionPropertiesId, 8, hknpMotionProperties::FreeListArrayOperations>::getStorage() const;
template unsigned int hkFreeListArray<hknpMotionProperties, hknpMotionPropertiesId, 8, hknpMotionProperties::FreeListArrayOperations>::isAllocated(hknpMotionPropertiesId) const;
template struct Emit<bool (hknpMotionManager::MotionIterator::*)() const, &hknpMotionManager::MotionIterator::isValid>;
template hkResult hkArray<hkFreeListArrayElement<hknpMotionProperties>, hkContainerHeapAllocator>::reserveExactly(int);
template void hkBitFieldBase<hkBitFieldStorage<hkLocalArray<unsigned int>>>::set(int);
template hkBool hkLocalArray<unsigned int>::wasReallocated() const;

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
#endif
