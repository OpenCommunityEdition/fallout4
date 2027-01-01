// The inline functions and templates of headers that the original's compiler wrote out for hkbnpPhysicsInterface.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkFixedBlockStreamAllocator;
class __declspec(dllexport) hkbnpRagdollPoweredConstraintController;
class __declspec(dllexport) hkbnpRagdollRigidBodyController;

#include "havok/behavior/physicsbridge/hkbnpphysicsinterface.h"
#include "havok/behavior/physicsbridge/ragdollcontroller/powered/hkbnpragdollpoweredconstraintcontroller.h"
#include "havok/behavior/physicsbridge/ragdollcontroller/rigidbody/hkbnpragdollrigidbodycontroller.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/blockstream/allocator/fixed/hkfixedblockstreamallocator.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/thread/pool/hkthreadpool.h"
#include "havok/source/common/base/thread/task/hktaskqueue.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/serialize/util/hkserializeutil.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintid.h"

template void hkArrayUtil::constructWithCopy<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *>(hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> **, int, hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkbnpRefCountedId<hknpBodyId> *>(hkbnpRefCountedId<hknpBodyId> **, int, hkbnpRefCountedId<hknpBodyId> *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *>(hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbnpRefCountedId<hknpBodyId> *>(hkbnpRefCountedId<hknpBodyId> **, int, hkTrait::TraitBool<1>);
template void hkReferencedObject::removeReferences<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>>(hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> const *const *, int, int);
template void hkReferencedObject::removeReferences<hkbnpRefCountedId<hknpBodyId>>(hkbnpRefCountedId<hknpBodyId> const *const *, int, int);
template hkArray<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *, hkContainerHeapAllocator>::hkArray<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *, hkContainerHeapAllocator>();
template hkArray<hkbnpRefCountedId<hknpBodyId> *, hkContainerHeapAllocator>::hkArray<hkbnpRefCountedId<hknpBodyId> *, hkContainerHeapAllocator>();
template hkArrayBase<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *>::hkArrayBase<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *>();
template hkArrayBase<hkbnpRefCountedId<hknpBodyId> *>::hkArrayBase<hkbnpRefCountedId<hknpBodyId> *>();
template hkFlags<hkSerializeUtil::SaveOptionBits, int>::hkFlags(int);
template hkRefPtr<hkTaskQueue>::hkRefPtr<hkTaskQueue>();
template hkRefPtr<hkThreadPool>::hkRefPtr<hkThreadPool>();
template hkArray<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *, hkContainerHeapAllocator>::~hkArray<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *, hkContainerHeapAllocator>();
template hkArray<hkbnpRefCountedId<hknpBodyId> *, hkContainerHeapAllocator>::~hkArray<hkbnpRefCountedId<hknpBodyId> *, hkContainerHeapAllocator>();
template hkArrayBase<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *>::~hkArrayBase<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *>();
template hkArrayBase<hkbnpRefCountedId<hknpBodyId> *>::~hkArrayBase<hkbnpRefCountedId<hknpBodyId> *>();
template hkRefPtr<hkTaskQueue>::~hkRefPtr<hkTaskQueue>();
template hkRefPtr<hkThreadPool>::~hkRefPtr<hkThreadPool>();
template void * hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::operator new(unsigned __int64);
template void * hkbnpRefCountedId<hknpBodyId>::operator new(unsigned __int64);
template void hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::operator delete(void *, unsigned __int64);
template void hkbnpRefCountedId<hknpBodyId>::operator delete(void *, unsigned __int64);
template void hkRefPtr<hkTaskQueue>::operator=(hkTaskQueue *);
template void hkRefPtr<hkThreadPool>::operator=(hkThreadPool *);
template bool hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>::operator==(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>) const;
template hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *& hkArrayBase<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *>::operator[](int);
template hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *const & hkArrayBase<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *>::operator[](int) const;
template hkbnpRefCountedId<hknpBodyId> *& hkArrayBase<hkbnpRefCountedId<hknpBodyId> *>::operator[](int);
template hkbnpRefCountedId<hknpBodyId> *const & hkArrayBase<hkbnpRefCountedId<hknpBodyId> *>::operator[](int) const;
template hkTaskQueue * hkRefPtr<hkTaskQueue>::operator->() const;
template hkThreadPool * hkRefPtr<hkThreadPool>::operator->() const;
template void hkArrayBase<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbnpRefCountedId<hknpBodyId> *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *>::_pushBack(hkMemoryAllocator &, hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *const &);
template void hkArrayBase<hkbnpRefCountedId<hknpBodyId> *>::_pushBack(hkMemoryAllocator &, hkbnpRefCountedId<hknpBodyId> *const &);
template hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> ** hkArrayBase<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *>::begin();
template hkbnpRefCountedId<hknpBodyId> ** hkArrayBase<hkbnpRefCountedId<hknpBodyId> *>::begin();
template void hkArrayBase<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *>::clear();
template void hkArrayBase<hkbnpRefCountedId<hknpBodyId> *>::clear();
template void hkArray<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbnpRefCountedId<hknpBodyId> *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *>::getCapacity() const;
template int hkArrayBase<hkbnpRefCountedId<hknpBodyId> *>::getCapacity() const;
template int hkArrayBase<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *>::getSize() const;
template int hkArrayBase<hkbnpRefCountedId<hknpBodyId> *>::getSize() const;
template void hkArray<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *, hkContainerHeapAllocator>::pushBack(hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *const &);
template void hkArray<hkbnpRefCountedId<hknpBodyId> *, hkContainerHeapAllocator>::pushBack(hkbnpRefCountedId<hknpBodyId> *const &);
template void hkArrayBase<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *>::removeAt(int);
template void hkArrayBase<hkbnpRefCountedId<hknpBodyId> *>::removeAt(int);
template void hkRefPtr<hkBlockStreamAllocator>::setAndDontIncrementRefCount(hkBlockStreamAllocator *);
template hkTaskQueue * hkRefPtr<hkTaskQueue>::val() const;
template hkThreadPool * hkRefPtr<hkThreadPool>::val() const;
