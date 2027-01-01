// The inline functions and templates of headers that the original's compiler wrote out for hknpWorldSnapshot.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionid.h"
#include "havok/source/physics/physics/hknptypes.h"
#endif

#ifdef BETAVERSION
template void hkArrayUtil::constructWithCopy<hkReferencedObject *>(hkReferencedObject **, int, hkReferencedObject *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkReferencedObject *>(hkReferencedObject **, int, hkTrait::TraitBool<1>);
template void hkReferencedObject::removeReferences<hkReferencedObject>(hkReferencedObject const *const *, int, int);
template hkArray<hkReferencedObject *, hkContainerHeapAllocator>::hkArray<hkReferencedObject *, hkContainerHeapAllocator>();
template hkArray<hknpMotionId, hkContainerHeapAllocator>::hkArray<hknpMotionId, hkContainerHeapAllocator>();
template hkArrayBase<hkReferencedObject *>::hkArrayBase<hkReferencedObject *>();
template hkArray<hkReferencedObject *, hkContainerHeapAllocator>::~hkArray<hkReferencedObject *, hkContainerHeapAllocator>();
template hkArray<hknpMotionId, hkContainerHeapAllocator>::~hkArray<hknpMotionId, hkContainerHeapAllocator>();
template hkArrayBase<hkReferencedObject *>::~hkArrayBase<hkReferencedObject *>();
template hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> & hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant>::operator=(hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant>);
template void hkArrayBase<hkReferencedObject *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkReferencedObject *>::_pushBack(hkMemoryAllocator &, hkReferencedObject *const &);
template hkReferencedObject ** hkArrayBase<hkReferencedObject *>::begin();
template void hkArrayBase<hkReferencedObject *>::clear();
template void hkArray<hkReferencedObject *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpMotionId, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkReferencedObject *>::getCapacity() const;
template int hkArrayBase<hkReferencedObject *>::getSize() const;
template int hkArrayBase<hknpMotionId>::getSize() const;
template void hkArray<hkReferencedObject *, hkContainerHeapAllocator>::pushBack(hkReferencedObject *const &);
template hkStreamWriter * hkRefPtr<hkStreamWriter>::val() const;
#endif
