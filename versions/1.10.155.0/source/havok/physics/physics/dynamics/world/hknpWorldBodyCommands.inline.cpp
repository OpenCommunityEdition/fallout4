// The inline functions and templates of headers that the original's compiler wrote out for hknpWorldBodyCommands.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/hknptypes.h"
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/dynamics/body/hknpbodyqualitylibrary.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb16/hkaabb16.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodymanager.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyqualityid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"
#include "havok/source/physics/physics/dynamics/simulation/deactivation/hknpdeactivationmanager.h"
#include "havok/source/physics/physics/dynamics/simulation/deactivation/hknpdeactivationstate.h"
#endif

template void hkArrayUtil::construct<hknpBodyIdPair>(hknpBodyIdPair *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>>(hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> *, int, hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hknpBodyIdPair>(hknpBodyIdPair *, int, hknpBodyIdPair const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpBodyIdPair>(hknpBodyIdPair *, int, hkTrait::TraitBool<1>);
template hkSimdFloat32 const hkSimdFloat32::getConstant<2>();

#ifdef BETAVERSION
template hkSimdFloat32 const hkSimdFloat32::getConstant<36>();
template hkArray<hknpBodyId, hkContainerHeapAllocator>::hkArray(hknpBodyId *, int, int);
template hkArrayBase<hknpBodyId>::hkArrayBase(hknpBodyId *, int, int);
template hkFlags<hknpBodyManager::ScheduledBodyFlagsEnum, unsigned short>::hkFlags(unsigned short);
template hkFlags<hknpBodyManager::ScheduledBodyFlagsEnum, unsigned short>::hkFlags<hknpBodyManager::ScheduledBodyFlagsEnum, unsigned short>();
template hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant>::hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant>();
template hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>::hkHandle(int);
template hkInplaceArray<hknpBodyId, 32, hkContainerHeapAllocator>::~hkInplaceArray<hknpBodyId, 32, hkContainerHeapAllocator>();
template hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> & hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>::operator=(hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>);
template bool hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant>::operator!=(hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant>) const;
template bool hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>::operator!=(hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>) const;
template hknpDeactivatedIsland *& hkArrayBase<hknpDeactivatedIsland *>::operator[](int);
template hknpBodyManager::ScheduledBodyChange & hkArrayBase<hknpBodyManager::ScheduledBodyChange>::operator[](int);
template hknpBodyManager::ScheduledBodyChange const & hkArrayBase<hknpBodyManager::ScheduledBodyChange>::operator[](int) const;
template hkAabb16 & hkArrayBase<hkAabb16>::operator[](int);
template hknpBodyIdPair & hkArrayBase<hknpBodyIdPair>::operator[](int);
template hknpDeactivationState & hkArrayBase<hknpDeactivationState>::operator[](int);
template void hkArrayBase<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>>::_pushBack(hkMemoryAllocator &, hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> const &);
template hkResult hkArrayBase<hknpBodyIdPair>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hknpBodyIdPair>::_setSize(hkMemoryAllocator &, int);
template void hkFlags<void, int>::clear(int);
template unsigned short hkFlags<hknpBodyManager::ScheduledBodyFlagsEnum, unsigned short>::get() const;
template int hkFlags<void, int>::get() const;
template int hkArrayBase<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>>::getCapacity() const;
template int hkArrayBase<hknpBodyManager::ScheduledBodyChange>::getCapacity() const;
template int hkArrayBase<hknpBodyIdPair>::getCapacity() const;
template int hkArrayBase<hknpBodyManager::ScheduledBodyChange>::getSize() const;
template int hkArrayBase<hknpBodyIdPair>::getSize() const;
template bool hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>::isValid() const;
template void hkFlags<hknpBodyManager::ScheduledBodyFlagsEnum, unsigned short>::orWith(unsigned short);
template void hkArray<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>, hkContainerHeapAllocator>::pushBack(hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> const &);
template void hkArrayBase<hknpBodyIdPair>::pushBackUnchecked(hknpBodyIdPair const &);
template hkResult hkArray<hknpBodyIdPair, hkContainerHeapAllocator>::reserve(int);
template void hkArray<hknpBodyIdPair, hkContainerHeapAllocator>::setSize(int);
template hknpBodyQualityLibrary * hkRefPtr<hknpBodyQualityLibrary>::val() const;
template unsigned char hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant>::value() const;
template unsigned short hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>::value() const;
#endif
