// The inline functions and templates of headers that the original's compiler wrote out for hkbnpPhysicsInterface.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace hkSerializeUtil { struct __declspec(dllexport) SaveOptions; }
struct __declspec(dllexport) hkSimplePropertyValue;
class __declspec(dllexport) hkbPhysicsInterface;
class __declspec(dllexport) hkFixedBlockStreamAllocator;
class __declspec(dllexport) hkbnpCharacterProxyController;
class __declspec(dllexport) hkbnpCharacterRigidBodyController;
class __declspec(dllexport) hkbnpRagdollPoweredConstraintController;
class __declspec(dllexport) hkbnpRagdollRigidBodyController;
class __declspec(dllexport) hknpGroupCollisionFilter;
class __declspec(dllexport) hknpWorld;
class __declspec(dllexport) hkbnpPhysicsInterface;
struct __declspec(dllexport) hknpCharacterProxyCinfo;
struct __declspec(dllexport) hknpCharacterRigidBodyCinfo;
class __declspec(dllexport) hknpShapeViewer;
class __declspec(dllexport) hknpMotionManager;
class __declspec(dllexport) hkpRagdollConstraintData;

#include <xmmintrin.h>
#include "havok/behavior/physicsbridge/charactercontroller/proxy/hkbnpcharacterproxycontroller.h"
#include "havok/behavior/physicsbridge/charactercontroller/rigidbody/hkbnpcharacterrigidbodycontroller.h"
#include "havok/behavior/physicsbridge/hkbnpphysicsinterface.h"
#include "havok/behavior/physicsbridge/hkbnpphysicsinterface.local.h"
#include "havok/behavior/physicsbridge/ragdollcontroller/powered/hkbnpragdollpoweredconstraintcontroller.h"
#include "havok/behavior/physicsbridge/ragdollcontroller/rigidbody/hkbnpragdollrigidbodycontroller.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/blockstream/allocator/fixed/hkfixedblockstreamallocator.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/thread/task/hktaskqueue.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hksignalslots.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/types/properties/hksimpleproperty.h"
#include "havok/common/serialize/resource/hkobjectresource.h"
#include "havok/common/serialize/util/hkserializeutil.h"
#include "havok/physics/constraint/data/ragdoll/hkpragdollconstraintdata.h"
#include "havok/physics/physics/collide/filter/group/hknpgroupcollisionfilter.h"
#include "havok/physics/physics/dynamics/body/hknpbodymanager.h"
#include "havok/physics/physics/dynamics/body/hknpbodyqualitylibrary.h"
#include "havok/physics/physics/dynamics/motion/hknpmotioncinfo.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionmanager.h"
#include "havok/physics/physics/dynamics/world/commands/hknpinternalcommands.h"
#include "havok/physics/physics/dynamics/world/hknpstepinput.h"
#include "havok/physics/physics/dynamics/world/hknpworld.h"
#include "havok/physics/physics/dynamics/world/hknpworldsignals.h"
#include "havok/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxycinfo.h"
#include "havok/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbodycinfo.h"
#include "havok/physics/physics/extensions/viewers/shape/hknpshapeviewer.h"
#include "havok/source/behavior/physicsbridge/hkbnpphysicsinterface.h"
#include "havok/source/behavior/utilities/physics/hkbphysicsbasetypes.h"
#include "havok/source/behavior/utilities/physics/interface/hkbphysicsinterface.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/container/commandstream/hkcommandstream.h"
#include "havok/source/common/base/thread/pool/hkthreadpool.h"
#include "havok/source/common/base/thread/task/hktaskqueue.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkptrandint.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/base/types/hksignalslots.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/common/base/types/properties/hksimpleproperty.h"
#include "havok/source/common/serialize/util/hkserializeutil.h"
#include "havok/source/physics/constraint/data/ragdoll/hkpragdollconstraintdata.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintid.h"
#include "havok/source/physics/physics/dynamics/material/hknpmateriallibrary.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionmanager.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertieslibrary.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxycinfo.h"
#include "havok/source/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbodycinfo.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hkbnpPhysicsInterface *, char const *);
template hkSignal2<hknpWorld *, hknpBodyId>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hkbnpPhysicsInterface *, char const *);
template hkSignal3<hknpWorld *, hknpBodyCinfo const *, hknpBodyId>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hkbnpPhysicsInterface *, char const *);
template void hkArrayUtil::constructWithCopy<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *>(hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> **, int, hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkbnpRefCountedId<hknpBodyId> *>(hkbnpRefCountedId<hknpBodyId> **, int, hkbnpRefCountedId<hknpBodyId> *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *>(hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbnpRefCountedId<hknpBodyId> *>(hkbnpRefCountedId<hknpBodyId> **, int, hkTrait::TraitBool<1>);
template void hkReferencedObject::removeReferences<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>>(hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> const *const *, int, int);
template void hkReferencedObject::removeReferences<hkbnpRefCountedId<hknpBodyId>>(hkbnpRefCountedId<hknpBodyId> const *const *, int, int);
template void hknpWorld::setBodyProperty<hkSimplePropertyValue>(hknpBodyId, unsigned short, hkSimplePropertyValue const &);
template void hknpWorld::setBodyProperty<hkbnpStoredMotionInfo>(hknpBodyId, unsigned short, hkbnpStoredMotionInfo const &);
template hkSignal3<hknpWorld *, hknpBodyCinfo const *, hknpBodyId>::Slot * hkSignal3<hknpWorld *, hknpBodyCinfo const *, hknpBodyId>::subscribe<hkbnpPhysicsInterface, void (hkbnpPhysicsInterface::*)(hknpWorld *, hknpBodyCinfo const *, hknpBodyId)>(hkbnpPhysicsInterface *, void (hkbnpPhysicsInterface::*)(hknpWorld *, hknpBodyCinfo const *, hknpBodyId), char const *);
template hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::Slot * hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::subscribe<hkbnpPhysicsInterface, void (hkbnpPhysicsInterface::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>)>(hkbnpPhysicsInterface *, void (hkbnpPhysicsInterface::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>), char const *);
template hkSignal2<hknpWorld *, hknpBodyId>::Slot * hkSignal2<hknpWorld *, hknpBodyId>::subscribe<hkbnpPhysicsInterface, void (hkbnpPhysicsInterface::*)(hknpWorld *, hknpBodyId)>(hkbnpPhysicsInterface *, void (hkbnpPhysicsInterface::*)(hknpWorld *, hknpBodyId), char const *);
template hkSignal3<hknpWorld *, hknpBodyCinfo const *, hknpBodyId>::MemberSlot<hkbnpPhysicsInterface, void (hkbnpPhysicsInterface::*)(hknpWorld *, hknpBodyCinfo const *, hknpBodyId)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hkbnpPhysicsInterface *, void (hkbnpPhysicsInterface::*)(hknpWorld *, hknpBodyCinfo const *, hknpBodyId), char const *);
template hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::MemberSlot<hkbnpPhysicsInterface, void (hkbnpPhysicsInterface::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hkbnpPhysicsInterface *, void (hkbnpPhysicsInterface::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>), char const *);
template hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hkbnpPhysicsInterface, void (hkbnpPhysicsInterface::*)(hknpWorld *, hknpBodyId)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hkbnpPhysicsInterface *, void (hkbnpPhysicsInterface::*)(hknpWorld *, hknpBodyId), char const *);
template hkArray<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbnpRefCountedId<hknpBodyId> *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *>::hkArrayBase();
template hkArrayBase<hkbnpRefCountedId<hknpBodyId> *>::hkArrayBase();
template hkFlags<hkSerializeUtil::SaveOptionBits, int>::hkFlags(int);
template hkRefPtr<hkTaskQueue>::hkRefPtr();
template hkRefPtr<hkThreadPool>::hkRefPtr();
template hkRefPtr<hknpGroupCollisionFilter>::hkRefPtr();
template hkRefPtr<hknpWorld>::hkRefPtr();
template hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::hkbnpRefCountedId(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>);
template hkbnpRefCountedId<hknpBodyId>::hkbnpRefCountedId(hknpBodyId);
template hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5, 5, 5, 16>>::hknpGroupCollisionFilterBase();
template hkSignal3<hknpWorld *, hknpBodyCinfo const *, hknpBodyId>::MemberSlot<hkbnpPhysicsInterface, void (hkbnpPhysicsInterface::*)(hknpWorld *, hknpBodyCinfo const *, hknpBodyId)>::~MemberSlot();
template hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::MemberSlot<hkbnpPhysicsInterface, void (hkbnpPhysicsInterface::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>)>::~MemberSlot();
template hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hkbnpPhysicsInterface, void (hkbnpPhysicsInterface::*)(hknpWorld *, hknpBodyId)>::~MemberSlot();
template hkArray<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbnpRefCountedId<hknpBodyId> *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *>::~hkArrayBase();
template hkArrayBase<hkbnpRefCountedId<hknpBodyId> *>::~hkArrayBase();
template hkRefPtr<hkTaskQueue>::~hkRefPtr();
template hkRefPtr<hkThreadPool>::~hkRefPtr();
template hkRefPtr<hknpGroupCollisionFilter>::~hkRefPtr();
template hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5, 5, 5, 16>>::~hknpGroupCollisionFilterBase();
template hkSignal3<hknpWorld *, hknpBodyCinfo const *, hknpBodyId>::Slot::~Slot();
template void * hkSignal3<hknpWorld *, hknpBodyCinfo const *, hknpBodyId>::MemberSlot<hkbnpPhysicsInterface, void (hkbnpPhysicsInterface::*)(hknpWorld *, hknpBodyCinfo const *, hknpBodyId)>::operator new(unsigned __int64);
template void * hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::MemberSlot<hkbnpPhysicsInterface, void (hkbnpPhysicsInterface::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>)>::operator new(unsigned __int64);
template void * hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hkbnpPhysicsInterface, void (hkbnpPhysicsInterface::*)(hknpWorld *, hknpBodyId)>::operator new(unsigned __int64);
template void * hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::operator new(unsigned __int64);
template void * hkbnpRefCountedId<hknpBodyId>::operator new(unsigned __int64);
template void hkSignal3<hknpWorld *, hknpBodyCinfo const *, hknpBodyId>::MemberSlot<hkbnpPhysicsInterface, void (hkbnpPhysicsInterface::*)(hknpWorld *, hknpBodyCinfo const *, hknpBodyId)>::operator delete(void *, unsigned __int64);
template void hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::MemberSlot<hkbnpPhysicsInterface, void (hkbnpPhysicsInterface::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>)>::operator delete(void *, unsigned __int64);
template void hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hkbnpPhysicsInterface, void (hkbnpPhysicsInterface::*)(hknpWorld *, hknpBodyId)>::operator delete(void *, unsigned __int64);
template void hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::operator delete(void *, unsigned __int64);
template void hkbnpRefCountedId<hknpBodyId>::operator delete(void *, unsigned __int64);
template void hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5, 5, 5, 16>>::operator delete(void *, unsigned __int64);
template void hkSignal3<hknpWorld *, hknpBodyCinfo const *, hknpBodyId>::Slot::operator delete(void *, unsigned __int64);
template void hkRefPtr<hkTaskQueue>::operator=(hkTaskQueue *);
template void hkRefPtr<hkThreadPool>::operator=(hkThreadPool *);
template void hkRefPtr<hknpWorld>::operator=(hknpWorld *);
template hkBool hkEnum<hkbShapeSetup::Type, signed char>::operator==(hkbShapeSetup::Type) const;
template bool hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>::operator==(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>) const;
template hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *& hkArrayBase<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *>::operator[](int);
template hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *const & hkArrayBase<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *>::operator[](int) const;
template hkbnpRefCountedId<hknpBodyId> *& hkArrayBase<hkbnpRefCountedId<hknpBodyId> *>::operator[](int);
template hkbnpRefCountedId<hknpBodyId> *const & hkArrayBase<hkbnpRefCountedId<hknpBodyId> *>::operator[](int) const;
template struct EmitConversion<hkEnum<hkbConstraintSetup::Type, signed char>, hkbConstraintSetup::Type>;
template struct EmitConversion<hkEnum<hkbRagdollControllerSetup::Type, signed char>, hkbRagdollControllerSetup::Type>;
template struct EmitConversion<hkRefPtr<hknpShape const>, hknpShape const *>;
template struct EmitConversion<hkRefPtr<hkTaskQueue>, hkTaskQueue *>;
template struct EmitConversion<hkRefPtr<hkThreadPool>, hkThreadPool *>;
template struct EmitConversion<hkRefPtr<hknpGroupCollisionFilter>, hknpGroupCollisionFilter *>;
template hkTaskQueue * hkRefPtr<hkTaskQueue>::operator->() const;
template hkThreadPool * hkRefPtr<hkThreadPool>::operator->() const;
template void hkArrayBase<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbnpRefCountedId<hknpBodyId> *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *>::_pushBack(hkMemoryAllocator &, hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *const &);
template void hkArrayBase<hkbnpRefCountedId<hknpBodyId> *>::_pushBack(hkMemoryAllocator &, hkbnpRefCountedId<hknpBodyId> *const &);
template hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> ** hkArrayBase<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *>::begin();
template hkbnpRefCountedId<hknpBodyId> ** hkArrayBase<hkbnpRefCountedId<hknpBodyId> *>::begin();
template void hkSignal3<hknpWorld *, hknpBodyCinfo const *, hknpBodyId>::MemberSlot<hkbnpPhysicsInterface, void (hkbnpPhysicsInterface::*)(hknpWorld *, hknpBodyCinfo const *, hknpBodyId)>::call(hknpWorld *, hknpBodyCinfo const *, hknpBodyId);
template void hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::MemberSlot<hkbnpPhysicsInterface, void (hkbnpPhysicsInterface::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>)>::call(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>);
template void hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hkbnpPhysicsInterface, void (hkbnpPhysicsInterface::*)(hknpWorld *, hknpBodyId)>::call(hknpWorld *, hknpBodyId);
template void hkArrayBase<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *>::clear();
template void hkArrayBase<hkbnpRefCountedId<hknpBodyId> *>::clear();
template void hkArray<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbnpRefCountedId<hknpBodyId> *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *>::getCapacity() const;
template int hkArrayBase<hkbnpRefCountedId<hknpBodyId> *>::getCapacity() const;
template int hkArrayBase<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *>::getSize() const;
template int hkArrayBase<hkbnpRefCountedId<hknpBodyId> *>::getSize() const;
template int hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5, 5, 5, 16>>::getSystemGroupFromFilterInfo(unsigned int);
template bool hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5, 5, 5, 16>>::isCollisionEnabled(hknpCollisionQueryType::Enum, unsigned char) const;
template bool hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5, 5, 5, 16>>::isCollisionEnabled(hknpCollisionQueryType::Enum, hknpBodyId, hknpBodyId) const;
template void hkArray<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *, hkContainerHeapAllocator>::pushBack(hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *const &);
template void hkArray<hkbnpRefCountedId<hknpBodyId> *, hkContainerHeapAllocator>::pushBack(hkbnpRefCountedId<hknpBodyId> *const &);
template void hkArrayBase<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>> *>::removeAt(int);
template void hkArrayBase<hkbnpRefCountedId<hknpBodyId> *>::removeAt(int);
template void hkRefPtr<hknpShape const>::setAndDontIncrementRefCount(hknpShape const *);
template void hkRefPtr<hkBlockStreamAllocator>::setAndDontIncrementRefCount(hkBlockStreamAllocator *);
template void hkRefPtr<hknpGroupCollisionFilter>::setAndDontIncrementRefCount(hknpGroupCollisionFilter *);
template hkTaskQueue * hkRefPtr<hkTaskQueue>::val() const;
template hkThreadPool * hkRefPtr<hkThreadPool>::val() const;
template hknpGroupCollisionFilter * hkRefPtr<hknpGroupCollisionFilter>::val() const;

template struct Emit<void (hknpWorld::*)(hknpBodyId, unsigned short), &hknpWorld::clearBodyProperty>;
