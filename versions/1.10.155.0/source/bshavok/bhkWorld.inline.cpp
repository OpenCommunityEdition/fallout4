// The inline functions and templates of headers that the original's compiler wrote out for bhkWorld.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclBSWorld;
class __declspec(dllexport) hknpBSShapeCodec;
class __declspec(dllexport) hclSimpleWindAction;
class __declspec(dllexport) hclWorld;
class __declspec(dllexport) hkBlockStreamAllocator;
class __declspec(dllexport) hkMemorySystem;
class __declspec(dllexport) hkTaskQueue;
class __declspec(dllexport) hkbnpPhysicsInterface;
class __declspec(dllexport) hknpBSBroadPhaseConfig;
class __declspec(dllexport) hknpBSWorld;
class __declspec(dllexport) hknpBackfaceCollisionModifier;
class __declspec(dllexport) hknpCollisionFilter;
class __declspec(dllexport) hknpPhysicsSystem;
class __declspec(dllexport) bhkWorld;
struct __declspec(dllexport) WindUpdateData;
class __declspec(dllexport) bhkIWorldStepListener;
class __declspec(dllexport) bhkCollisionFilter;
namespace BSClothUtils { class __declspec(dllexport) BSTransformSet; }
class __declspec(dllexport) bhkMultithreadedSystem;
class __declspec(dllexport) bhkNPCollisionObject;
class __declspec(dllexport) bhkTrapListener;
struct __declspec(dllexport) hknpEvent;
struct __declspec(dllexport) hkTaskGraph;
class __declspec(dllexport) hclClothData;
class __declspec(dllexport) hclClothInstance;
class __declspec(dllexport) hknpBodyManager;
struct __declspec(dllexport) hknpRayCastQueryResult;
class __declspec(dllexport) hclBSClothParameterizedWindAction;

#include <xmmintrin.h>
#include "bscore/bsautolock.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstlocklessqueue.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkautoworldmark.h"
#include "bshavok/bhkbipedorientationcontroller.h"
#include "bshavok/bhkcharproxycontroller.h"
#include "bshavok/bhkcharproxymanager.h"
#include "bshavok/bhkcharrigidbodycontroller.h"
#include "bshavok/bhkcharrigidbodymanager.h"
#include "bshavok/bhkcollisionfilter.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhkiworldsteplistener.h"
#include "bshavok/bhkmemory.h"
#include "bshavok/bhkmultithreadedsystem.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkworld.h"
#include "bshavok/bhkworld.local.h"
#include "bshavok/bsclothutils.h"
#include "bshavok/hclbsclothparameterizedwindaction.h"
#include "bshavok/hknpbackfacecollisionmodifier.h"
#include "bshavok/hknpbsbroadphaseconfig.h"
#include "bshavok/hknpbsshapecodec.h"
#include "bsmain/bsnodevisitation.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermultimap/hkmultimap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/dynamics/solver/hknpsolverdata.h"
#include "havok/physics/physics/dynamics/world/commands/hknpcommands.h"
#include "havok/source/behavior/physicsbridge/hkbnpphysicsinterface.h"
#include "havok/source/cloth/cloth/action/simplewind/hclsimplewindaction.h"
#include "havok/source/cloth/cloth/cloth/hclclothdata.h"
#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/cloth/cloth/job/fullcloth/hclfullclothjob.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/cloth/cloth/state/hclclothstate.h"
#include "havok/source/cloth/cloth/transformset/hcltransformset.h"
#include "havok/source/cloth/cloth/world/hclworld.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaseblock.h"
#include "havok/source/common/base/container/pointermultimap/hkmultimap.h"
#include "havok/source/common/base/memory/system/hkmemorysystem.h"
#include "havok/source/common/base/thread/task/hktaskgraph.h"
#include "havok/source/common/base/thread/task/hktaskqueue.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkptrandint.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/base/types/hksignalslots.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/physics/physics/collide/broadphase/hknpbroadphaseconfig.h"
#include "havok/source/physics/physics/collide/filter/hknpcollisionfilter.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionresult.h"
#include "havok/source/physics/physics/collide/shape/decorator/scaled/hknpscaledconvexshape.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodymanager.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyqualityid.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintcinfo.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintid.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintmanager.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionmanager.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpevents.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxy.h"
#include "havok/source/physics/physics/extensions/physicssystem/hknpphysicssystem.h"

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
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template hkSignal2<hknpWorld *, hknpBodyId>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, bhkTrapListener *, char const *);
template hkSignal2<hknpWorld *, hknpSolverData *>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpBSWorld *, char const *);
template hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpBSWorld *, char const *);
template hkSignal2<hknpWorld *, hknpBodyId>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpBSWorld *, char const *);
template hkSignal3<hknpWorld *, hknpConstraintCinfo const *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpBSWorld *, char const *);
template hkSignal2<hknpWorld *, hknpBodyManager *>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, void *, char const *);
template hkSignal2<hknpWorld *, hknpConstraintManager *>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, void *, char const *);
template hkSignal2<hknpWorld *, hknpMotionManager *>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, void *, char const *);
template unsigned int BSCRC32::CRC<hknpBSWorld *>(hknpBSWorld *const &, unsigned int);
template unsigned int BSCRC32::CRC<hknpBSWorld *>(hknpBSWorld *const &, unsigned int, BSIntToType<8>);
template unsigned int Find<bhkIWorldStepListener *, ArrayEqualFunctor<bhkIWorldStepListener *, bhkIWorldStepListener *>, BSTArrayHeapAllocator, bhkIWorldStepListener *>(BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator> const &, bhkIWorldStepListener *const &, unsigned int, ArrayEqualFunctor<bhkIWorldStepListener *, bhkIWorldStepListener *> const &);
template unsigned int Find<bhkIWorldStepListener *, BSTArrayHeapAllocator, bhkIWorldStepListener *>(BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator> const &, bhkIWorldStepListener *const &);
template void BSTScatterTableBase<BSTScatterTableTraits<bhkCharProxyController *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkCharProxyController *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkCharProxyController *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (bhkCharProxyController *const &, unsigned int const &)>(void (&)(bhkCharProxyController *const &, unsigned int const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<bhkCharRigidBodyController *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkCharRigidBodyController *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkCharRigidBodyController *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (bhkCharRigidBodyController *const &, unsigned int const &)>(void (&)(bhkCharRigidBodyController *const &, unsigned int const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::KillTable<void (hknpBSWorld *const &, hknpBSWorld *const &)>(void (&)(hknpBSWorld *const &, hknpBSWorld *const &), bool);
template int BSTScatterTableKernel<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::SetAtIfNotPresent<BSTScatterTableKernel<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy> *, unsigned int, hknpBSWorld *const &, hknpBSWorld *const &, BSTScatterTableKernel<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::SetAtIfNotPresentImpl<BSTScatterTableKernel<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(hknpBSWorld *const &, hknpBSWorld *const &, BSTScatterTableKernel<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template void hkArrayUtil::destruct<hknpCharacterProxy::ObjectInteraction>(hknpCharacterProxy::ObjectInteraction *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclFullClothJob>(hclFullClothJob *, int, hkTrait::TraitBool<0>);
template BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0> * hkAlignedAllocate<BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0>>(int, int, int);
template void hkAlignedDeallocate<BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0>>(BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0> *);
template bhkIWorldStepListener *&& std::move<bhkIWorldStepListener *&>(bhkIWorldStepListener *&);
template DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand> && std::move<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand> &>(DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand> &);
template DeferredPhysicsWorld::Command<hknpSetBodyMassCommand> && std::move<DeferredPhysicsWorld::Command<hknpSetBodyMassCommand> &>(DeferredPhysicsWorld::Command<hknpSetBodyMassCommand> &);
template DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand> && std::move<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand> &>(DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand> &);
template DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand> && std::move<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand> &>(DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand> &);
template DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand> && std::move<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand> &>(DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand> &);
template hkSignal2<hknpWorld *, hknpBodyManager *>::Slot * hkSignal2<hknpWorld *, hknpBodyManager *>::subscribe<void (*)(hknpWorld *, hknpBodyManager *)>(void (*)(hknpWorld *, hknpBodyManager *), char const *);
template hkSignal2<hknpWorld *, hknpConstraintManager *>::Slot * hkSignal2<hknpWorld *, hknpConstraintManager *>::subscribe<void (*)(hknpWorld *, hknpConstraintManager *)>(void (*)(hknpWorld *, hknpConstraintManager *), char const *);
template hkSignal2<hknpWorld *, hknpMotionManager *>::Slot * hkSignal2<hknpWorld *, hknpMotionManager *>::subscribe<void (*)(hknpWorld *, hknpMotionManager *)>(void (*)(hknpWorld *, hknpMotionManager *), char const *);
template hkSignal2<hknpWorld *, hknpBodyId>::Slot * hkSignal2<hknpWorld *, hknpBodyId>::subscribe<bhkTrapListener, void (bhkTrapListener::*)(hknpWorld *, hknpBodyId)>(bhkTrapListener *, void (bhkTrapListener::*)(hknpWorld *, hknpBodyId), char const *);
template hkSignal2<hknpWorld *, hknpSolverData *>::Slot * hkSignal2<hknpWorld *, hknpSolverData *>::subscribe<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld *, hknpSolverData *)>(hknpBSWorld *, void (hknpBSWorld::*)(hknpWorld *, hknpSolverData *), char const *);
template hkSignal3<hknpWorld *, hknpConstraintCinfo const *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::Slot * hkSignal3<hknpWorld *, hknpConstraintCinfo const *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::subscribe<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld *, hknpConstraintCinfo const *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>)>(hknpBSWorld *, void (hknpBSWorld::*)(hknpWorld *, hknpConstraintCinfo const *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>), char const *);
template hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::Slot * hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::subscribe<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>)>(hknpBSWorld *, void (hknpBSWorld::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>), char const *);
template hkSignal2<hknpWorld *, hknpBodyId>::Slot * hkSignal2<hknpWorld *, hknpBodyId>::subscribe<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld *, hknpBodyId)>(hknpBSWorld *, void (hknpBSWorld::*)(hknpWorld *, hknpBodyId), char const *);
template BSAutoLock<BSReadWriteLock, ::BSAutoLockReadLockPolicy>::BSAutoLock(BSReadWriteLock *);
template BSTArray<bhkCharProxyController *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<bhkCharRigidBodyController *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray();
template BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyMassCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray();
template BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray();
template BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray();
template BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray();
template BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray();
template BSTArray<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray();
template BSTArray<DeferredPhysicsWorld::ThreadLocalCommands, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<hkRefPtr<hclBSClothParameterizedWindAction>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>>::BSTArrayConstIterator(DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand> const *);
template BSTArrayConstIterator<DeferredPhysicsWorld::Command<hknpSetBodyMassCommand>>::BSTArrayConstIterator(DeferredPhysicsWorld::Command<hknpSetBodyMassCommand> const *);
template BSTArrayConstIterator<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>>::BSTArrayConstIterator(DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand> const *);
template BSTArrayConstIterator<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>>::BSTArrayConstIterator(DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand> const *);
template BSTArrayConstIterator<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>>::BSTArrayConstIterator(DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand> const *);
template BSTArrayConstIterator<DeferredPhysicsWorld::ThreadLocalCommands>::BSTArrayConstIterator(DeferredPhysicsWorld::ThreadLocalCommands const *);
template BSTArrayConstIterator<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>>::BSTArrayConstIterator(BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> const *);
template BSTArrayConstIterator<hkRefPtr<hclClothInstance>>::BSTArrayConstIterator(hkRefPtr<hclClothInstance> const *);
template BSTArrayIterator<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>>::BSTArrayIterator(DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand> *);
template BSTArrayIterator<DeferredPhysicsWorld::Command<hknpSetBodyMassCommand>>::BSTArrayIterator(DeferredPhysicsWorld::Command<hknpSetBodyMassCommand> *);
template BSTArrayIterator<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>>::BSTArrayIterator(DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand> *);
template BSTArrayIterator<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>>::BSTArrayIterator(DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand> *);
template BSTArrayIterator<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>>::BSTArrayIterator(DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand> *);
template BSTArrayIterator<DeferredPhysicsWorld::ThreadLocalCommands>::BSTArrayIterator(DeferredPhysicsWorld::ThreadLocalCommands *);
template BSTArrayIterator<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>>::BSTArrayIterator(BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> *);
template BSTDefaultScatterTable<bhkCharProxyController *, unsigned int>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<bhkCharRigidBodyController *, unsigned int>::BSTDefaultScatterTable();
template BSTHashMap<bhkCharProxyController *, unsigned int, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<bhkCharRigidBodyController *, unsigned int, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<bhkCharProxyController *, unsigned int, BSTDefaultScatterTable<bhkCharProxyController *, unsigned int>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<bhkCharRigidBodyController *, unsigned int, BSTDefaultScatterTable<bhkCharRigidBodyController *, unsigned int>>>::BSTHashMapBase();
template BSTScatterTable<bhkCharProxyController *, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<bhkCharRigidBodyController *, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<bhkCharProxyController *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkCharProxyController *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkCharProxyController *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<bhkCharRigidBodyController *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkCharRigidBodyController *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkCharRigidBodyController *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<bhkCharProxyController *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultHashPolicy<bhkCharRigidBodyController *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultHashPolicy<hknpBSWorld *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>::BSTScatterTableEntry(BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy> *, hknpBSWorld *const &, hknpBSWorld *const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkCharProxyController *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkCharRigidBodyController *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<bhkCharProxyController *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkCharProxyController *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkCharProxyController *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<bhkCharRigidBodyController *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkCharRigidBodyController *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkCharRigidBodyController *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableKernel();
template BSTSet<hknpBSWorld *, ::BSTScatterTableDefaultHashPolicy>::BSTSet();
template BSTSetBase<BSTSetTraits<hknpBSWorld *, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::BSTSetBase();
template BSTSetKeyValuePolicy<hknpBSWorld *, hknpBSWorld *>::BSTSetKeyValuePolicy(hknpBSWorld *const &, hknpBSWorld *const &);
template BSTSingletonSDM<hknpBSShapeCodec, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<hknpBackfaceCollisionModifier, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<hknpBSShapeCodec, BSTSingletonSDMOpStaticBuffer<hknpBSShapeCodec>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<hknpBackfaceCollisionModifier, BSTSingletonSDMOpStaticBuffer<hknpBackfaceCollisionModifier>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<hknpBSShapeCodec>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<hknpBackfaceCollisionModifier>::BSTSingletonSDMOpStaticBuffer();
template DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>::Command(DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand> const &);
template DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>::Command(DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand> const &);
template DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>::Command(DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand> const &);
template hkSignal2<hknpWorld *, hknpBodyManager *>::GlobalSlot<void (*)(hknpWorld *, hknpBodyManager *)>::GlobalSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, void (*)(hknpWorld *, hknpBodyManager *), char const *);
template hkSignal2<hknpWorld *, hknpConstraintManager *>::GlobalSlot<void (*)(hknpWorld *, hknpConstraintManager *)>::GlobalSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, void (*)(hknpWorld *, hknpConstraintManager *), char const *);
template hkSignal2<hknpWorld *, hknpMotionManager *>::GlobalSlot<void (*)(hknpWorld *, hknpMotionManager *)>::GlobalSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, void (*)(hknpWorld *, hknpMotionManager *), char const *);
template hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<bhkTrapListener, void (bhkTrapListener::*)(hknpWorld *, hknpBodyId)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, bhkTrapListener *, void (bhkTrapListener::*)(hknpWorld *, hknpBodyId), char const *);
template hkSignal2<hknpWorld *, hknpSolverData *>::MemberSlot<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld *, hknpSolverData *)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpBSWorld *, void (hknpBSWorld::*)(hknpWorld *, hknpSolverData *), char const *);
template hkSignal3<hknpWorld *, hknpConstraintCinfo const *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::MemberSlot<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld *, hknpConstraintCinfo const *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpBSWorld *, void (hknpBSWorld::*)(hknpWorld *, hknpConstraintCinfo const *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>), char const *);
template hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::MemberSlot<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpBSWorld *, void (hknpBSWorld::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>), char const *);
template hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld *, hknpBodyId)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpBSWorld *, void (hknpBSWorld::*)(hknpWorld *, hknpBodyId), char const *);
template BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0>::PtrMultiProdCons();
template bhkBlockStreamAllocator<2048>::bhkBlockStreamAllocator();
template hkArray<hclFullClothJob, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclFullClothJob>::hkArrayBase();
template hkRefPtr<hclBSClothParameterizedWindAction>::hkRefPtr();
template hkRefPtr<hclBSWorld>::hkRefPtr();
template hkRefPtr<hknpBSWorld>::hkRefPtr(hkRefPtr<hknpBSWorld> const &);
template hkRefPtr<hknpScaledConvexShape>::hkRefPtr(hkRefPtr<hknpScaledConvexShape> const &);
template hkRefPtr<hknpScaledConvexShape>::hkRefPtr(hknpScaledConvexShape *);
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy> const *);
#endif
template BSTArray<bhkCharProxyController *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<bhkCharRigidBodyController *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray();
template BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyMassCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray();
template BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray();
template BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray();
template BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray();
template BSTArray<bhkCharRigidBodyManager::AddConstraintImmediateCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray();
template BSTArray<bhkCharProxyManager::AddDynamicBodyContactCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray();
template BSTArray<bhkCharProxyManager::DeferredHkObjectInteractionsCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray();
template BSTArray<bhkCharProxyManager::HandleBumpedCharacterCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray();
template BSTArray<bhkCharRigidBodyManager::HandleBumpedCharacterCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray();
template BSTArray<bhkCharRigidBodyManager::SetCharRBLinVelCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray();
template BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray();
template BSTArray<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray();
template BSTArray<DeferredPhysicsWorld::ThreadLocalCommands, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<bhkCharProxyManager::TriggerVolumeEventCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray();
template BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<hkRefPtr<hclBSClothParameterizedWindAction>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<DeferredPhysicsWorld::Command<hknpSetBodyMassCommand>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<DeferredPhysicsWorld::ThreadLocalCommands>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<hkRefPtr<hclClothInstance>>::~BSTArrayConstIterator();
template BSTArrayIterator<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>>::~BSTArrayIterator();
template BSTArrayIterator<DeferredPhysicsWorld::Command<hknpSetBodyMassCommand>>::~BSTArrayIterator();
template BSTArrayIterator<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>>::~BSTArrayIterator();
template BSTArrayIterator<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>>::~BSTArrayIterator();
template BSTArrayIterator<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>>::~BSTArrayIterator();
template BSTArrayIterator<DeferredPhysicsWorld::ThreadLocalCommands>::~BSTArrayIterator();
template BSTArrayIterator<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>>::~BSTArrayIterator();
template BSTDefaultScatterTable<bhkCharProxyController *, unsigned int>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<bhkCharRigidBodyController *, unsigned int>::~BSTDefaultScatterTable();
template BSTHashMap<bhkCharProxyController *, unsigned int, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<bhkCharRigidBodyController *, unsigned int, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<bhkCharProxyController *, unsigned int, BSTDefaultScatterTable<bhkCharProxyController *, unsigned int>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<bhkCharRigidBodyController *, unsigned int, BSTDefaultScatterTable<bhkCharRigidBodyController *, unsigned int>>>::~BSTHashMapBase();
template BSTScatterTable<bhkCharProxyController *, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<bhkCharRigidBodyController *, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<bhkCharProxyController *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkCharProxyController *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkCharProxyController *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<bhkCharRigidBodyController *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkCharRigidBodyController *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkCharRigidBodyController *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<bhkCharProxyController *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultHashPolicy<bhkCharRigidBodyController *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultHashPolicy<hknpBSWorld *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<bhkCharProxyController *, unsigned int, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<bhkCharRigidBodyController *, unsigned int, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkCharProxyController *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkCharRigidBodyController *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<bhkCharProxyController *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkCharProxyController *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkCharProxyController *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<bhkCharRigidBodyController *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkCharRigidBodyController *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkCharRigidBodyController *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableKernel();
template BSTSet<hknpBSWorld *, ::BSTScatterTableDefaultHashPolicy>::~BSTSet();
template BSTSetBase<BSTSetTraits<hknpBSWorld *, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::~BSTSetBase();
template BSTSetKeyValuePolicy<hknpBSWorld *, hknpBSWorld *>::~BSTSetKeyValuePolicy();
template BSTSingletonSDM<hknpBSShapeCodec, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<hknpBackfaceCollisionModifier, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<hknpBSShapeCodec, BSTSingletonSDMOpStaticBuffer<hknpBSShapeCodec>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<hknpBackfaceCollisionModifier, BSTSingletonSDMOpStaticBuffer<hknpBackfaceCollisionModifier>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<hknpBSShapeCodec>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<hknpBackfaceCollisionModifier>::~BSTSingletonSDMOpStaticBuffer();
template DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>::~Command();
template hkSignal2<hknpWorld *, hknpBodyManager *>::GlobalSlot<void (*)(hknpWorld *, hknpBodyManager *)>::~GlobalSlot();
template hkSignal2<hknpWorld *, hknpConstraintManager *>::GlobalSlot<void (*)(hknpWorld *, hknpConstraintManager *)>::~GlobalSlot();
template hkSignal2<hknpWorld *, hknpMotionManager *>::GlobalSlot<void (*)(hknpWorld *, hknpMotionManager *)>::~GlobalSlot();
template hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<bhkTrapListener, void (bhkTrapListener::*)(hknpWorld *, hknpBodyId)>::~MemberSlot();
template hkSignal2<hknpWorld *, hknpSolverData *>::MemberSlot<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld *, hknpSolverData *)>::~MemberSlot();
template hkSignal3<hknpWorld *, hknpConstraintCinfo const *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::MemberSlot<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld *, hknpConstraintCinfo const *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>)>::~MemberSlot();
template hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::MemberSlot<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>)>::~MemberSlot();
template hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld *, hknpBodyId)>::~MemberSlot();
template bhkBlockStreamAllocator<2048>::~bhkBlockStreamAllocator();
template hkArray<hknpCharacterProxy::ObjectInteraction, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclFullClothJob, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpCharacterProxy::ObjectInteraction>::~hkArrayBase();
template hkArrayBase<hclFullClothJob>::~hkArrayBase();
template hkRefPtr<hclBSClothParameterizedWindAction>::~hkRefPtr();
template hkRefPtr<hclBSWorld>::~hkRefPtr();
template hkRefPtr<hknpScaledConvexShape>::~hkRefPtr();
template BSTScatterTableBase<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::~ConstIterator();
template hkSignal2<hknpWorld *, hknpBodyManager *>::Slot::~Slot();
template hkSignal2<hknpWorld *, hknpConstraintManager *>::Slot::~Slot();
template hkSignal2<hknpWorld *, hknpMotionManager *>::Slot::~Slot();
template hkSignal3<hknpWorld *, hknpConstraintCinfo const *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::Slot::~Slot();
template void * DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>::operator new(unsigned __int64, void *);
template void * DeferredPhysicsWorld::Command<hknpSetBodyMassCommand>::operator new(unsigned __int64, void *);
template void * DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>::operator new(unsigned __int64, void *);
template void * DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>::operator new(unsigned __int64, void *);
template void * DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>::operator new(unsigned __int64, void *);
template void * hkSignal2<hknpWorld *, hknpBodyManager *>::GlobalSlot<void (*)(hknpWorld *, hknpBodyManager *)>::operator new(unsigned __int64);
template void * hkSignal2<hknpWorld *, hknpConstraintManager *>::GlobalSlot<void (*)(hknpWorld *, hknpConstraintManager *)>::operator new(unsigned __int64);
template void * hkSignal2<hknpWorld *, hknpMotionManager *>::GlobalSlot<void (*)(hknpWorld *, hknpMotionManager *)>::operator new(unsigned __int64);
template void * hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<bhkTrapListener, void (bhkTrapListener::*)(hknpWorld *, hknpBodyId)>::operator new(unsigned __int64);
template void * hkSignal2<hknpWorld *, hknpSolverData *>::MemberSlot<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld *, hknpSolverData *)>::operator new(unsigned __int64);
template void * hkSignal3<hknpWorld *, hknpConstraintCinfo const *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::MemberSlot<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld *, hknpConstraintCinfo const *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>)>::operator new(unsigned __int64);
template void * hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::MemberSlot<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>)>::operator new(unsigned __int64);
template void * hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld *, hknpBodyId)>::operator new(unsigned __int64);
template void * hkRefPtr<hclBSClothParameterizedWindAction>::operator new(unsigned __int64, void *);
template void DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>::operator delete(void *);
template void hkSignal2<hknpWorld *, hknpBodyManager *>::GlobalSlot<void (*)(hknpWorld *, hknpBodyManager *)>::operator delete(void *, unsigned __int64);
template void hkSignal2<hknpWorld *, hknpConstraintManager *>::GlobalSlot<void (*)(hknpWorld *, hknpConstraintManager *)>::operator delete(void *, unsigned __int64);
template void hkSignal2<hknpWorld *, hknpMotionManager *>::GlobalSlot<void (*)(hknpWorld *, hknpMotionManager *)>::operator delete(void *, unsigned __int64);
template void hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<bhkTrapListener, void (bhkTrapListener::*)(hknpWorld *, hknpBodyId)>::operator delete(void *, unsigned __int64);
template void hkSignal2<hknpWorld *, hknpSolverData *>::MemberSlot<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld *, hknpSolverData *)>::operator delete(void *, unsigned __int64);
template void hkSignal3<hknpWorld *, hknpConstraintCinfo const *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::MemberSlot<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld *, hknpConstraintCinfo const *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>)>::operator delete(void *, unsigned __int64);
template void hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::MemberSlot<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>)>::operator delete(void *, unsigned __int64);
template void hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld *, hknpBodyId)>::operator delete(void *, unsigned __int64);
template void hkRefPtr<hclBSClothParameterizedWindAction>::operator delete(void *, unsigned __int64);
template void hkSignal2<hknpWorld *, hknpBodyManager *>::Slot::operator delete(void *, unsigned __int64);
template void hkSignal2<hknpWorld *, hknpConstraintManager *>::Slot::operator delete(void *, unsigned __int64);
template void hkSignal2<hknpWorld *, hknpMotionManager *>::Slot::operator delete(void *, unsigned __int64);
template void hkSignal3<hknpWorld *, hknpConstraintCinfo const *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::Slot::operator delete(void *, unsigned __int64);
template BSAutoLock<BSReadWriteLock, ::BSAutoLockReadLockPolicy> & BSAutoLock<BSReadWriteLock, ::BSAutoLockReadLockPolicy>::operator=(BSReadWriteLock &);
template BSTAtomicValue<int volatile> & BSTAtomicValue<int volatile>::operator=(int);
template BSTAtomicValue<unsigned int volatile> & BSTAtomicValue<unsigned int volatile>::operator=(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor::operator=(hknpBSWorld *const &);
template bool BSTArrayConstIterator<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>>::operator!=(BSTArrayConstIterator<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>> const &) const;
template bool BSTArrayConstIterator<DeferredPhysicsWorld::Command<hknpSetBodyMassCommand>>::operator!=(BSTArrayConstIterator<DeferredPhysicsWorld::Command<hknpSetBodyMassCommand>> const &) const;
template bool BSTArrayConstIterator<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>>::operator!=(BSTArrayConstIterator<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>> const &) const;
template bool BSTArrayConstIterator<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>>::operator!=(BSTArrayConstIterator<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>> const &) const;
template bool BSTArrayConstIterator<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>>::operator!=(BSTArrayConstIterator<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>> const &) const;
template bool BSTArrayConstIterator<DeferredPhysicsWorld::ThreadLocalCommands>::operator!=(BSTArrayConstIterator<DeferredPhysicsWorld::ThreadLocalCommands> const &) const;
template bool BSTArrayConstIterator<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>>::operator!=(BSTArrayConstIterator<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>> const &) const;
template bool BSTArrayConstIterator<hkRefPtr<hclClothInstance>>::operator!=(BSTArrayConstIterator<hkRefPtr<hclClothInstance>> const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator const &) const;
template bhkIWorldStepListener *& BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>::operator[](unsigned int);
template bhkIWorldStepListener *const & BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template DeferredPhysicsWorld::ThreadLocalCommands & BSTArray<DeferredPhysicsWorld::ThreadLocalCommands, BSTArrayHeapAllocator>::operator[](unsigned int);
template hkRefPtr<hclBSClothParameterizedWindAction> & BSTArray<hkRefPtr<hclBSClothParameterizedWindAction>, BSTArrayHeapAllocator>::operator[](unsigned int);
template hclTransformSet *& hkArrayBase<hclTransformSet *>::operator[](int);
template hclClothState const *const & hkArrayBase<hclClothState const *>::operator[](int) const;
template hclOperator const *const & hkArrayBase<hclOperator const *>::operator[](int) const;
template hclFullClothJob & hkArrayBase<hclFullClothJob>::operator[](int);
template struct EmitConversion<hkRefPtr<hknpBSWorld const>, hknpBSWorld const *>;
template struct EmitConversion<hkRefPtr<hclBSClothParameterizedWindAction>, hclBSClothParameterizedWindAction *>;
template struct EmitConversion<hkRefPtr<hclClothInstance>, hclClothInstance *>;
template hknpBSWorld const * hkRefPtr<hknpBSWorld const>::operator->() const;
template hclBSClothParameterizedWindAction * hkRefPtr<hclBSClothParameterizedWindAction>::operator->() const;
template hclBSWorld * hkRefPtr<hclBSWorld>::operator->() const;
template hknpScaledConvexShape * hkRefPtr<hknpScaledConvexShape>::operator->() const;
template hkRefPtr<hclClothInstance> const & BSTArrayConstIterator<hkRefPtr<hclClothInstance>>::operator*() const;
template DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand> & BSTArrayIterator<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>>::operator*() const;
template DeferredPhysicsWorld::Command<hknpSetBodyMassCommand> & BSTArrayIterator<DeferredPhysicsWorld::Command<hknpSetBodyMassCommand>>::operator*() const;
template DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand> & BSTArrayIterator<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>>::operator*() const;
template DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand> & BSTArrayIterator<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>>::operator*() const;
template DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand> & BSTArrayIterator<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>>::operator*() const;
template DeferredPhysicsWorld::ThreadLocalCommands & BSTArrayIterator<DeferredPhysicsWorld::ThreadLocalCommands>::operator*() const;
template BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> & BSTArrayIterator<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>>::operator*() const;
template BSTArrayConstIterator<hkRefPtr<hclClothInstance>> & BSTArrayConstIterator<hkRefPtr<hclClothInstance>>::operator++();
template BSTArrayIterator<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>> & BSTArrayIterator<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>>::operator++();
template BSTArrayIterator<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>> & BSTArrayIterator<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>>::operator++();
template BSTArrayIterator<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>> & BSTArrayIterator<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>>::operator++();
template BSTArrayIterator<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>> & BSTArrayIterator<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>>::operator++();
template BSTArrayIterator<DeferredPhysicsWorld::ThreadLocalCommands> & BSTArrayIterator<DeferredPhysicsWorld::ThreadLocalCommands>::operator++();
template BSTArrayIterator<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>> & BSTArrayIterator<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>>::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator++();
template bool ArrayEqualFunctor<bhkIWorldStepListener *, bhkIWorldStepListener *>::operator()(bhkIWorldStepListener *const &, bhkIWorldStepListener *const &) const;
template unsigned int BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>::Add(bhkIWorldStepListener *&&);
template unsigned int BSTArray<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::Add(DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand> &&);
template unsigned int BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::Add(DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand> &&);
template unsigned int BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::Add(DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand> &&);
template void BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0>::Add(hkBlockStreamBase::Block *);
template bool BSTSetBase<BSTSetTraits<hknpBSWorld *, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::AddElementUnique(hknpBSWorld *const &);
template unsigned int BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized();
template unsigned int BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized();
template unsigned int BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized();
template unsigned int BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized();
template BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>::Allocate(unsigned int) const;
template struct Emit<int (*)(volatile int *, int), &BSAtomicAdd>;
template struct Emit<int (*)(int *, int), &BSAtomicSubtract>;
template struct Emit<int (*)(volatile int *, int), &BSAtomicSubtract>;
template BSTScatterTableBase<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::BeginImpl() const;
template void BSTArray<bhkCharProxyController *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<bhkCharRigidBodyController *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear(bool);
template void BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyMassCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear(bool);
template void BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear(bool);
template void BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear(bool);
template void BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear(bool);
template void BSTArray<bhkCharRigidBodyManager::AddConstraintImmediateCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear(bool);
template void BSTArray<bhkCharProxyManager::AddDynamicBodyContactCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear(bool);
template void BSTArray<bhkCharProxyManager::DeferredHkObjectInteractionsCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear(bool);
template void BSTArray<bhkCharProxyManager::HandleBumpedCharacterCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear(bool);
template void BSTArray<bhkCharRigidBodyManager::HandleBumpedCharacterCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear(bool);
template void BSTArray<bhkCharRigidBodyManager::SetCharRBLinVelCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear(bool);
template void BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear(bool);
template void BSTArray<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear(bool);
template void BSTArray<DeferredPhysicsWorld::ThreadLocalCommands, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<bhkCharProxyManager::TriggerVolumeEventCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear(bool);
template void BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<hkRefPtr<hclBSClothParameterizedWindAction>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTSetBase<BSTSetTraits<hknpBSWorld *, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::Clear(bool);
template void BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0>::Clear();
template void BSTScatterTableBase<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::ClearImpl(bool);
template void BSTArray<DeferredPhysicsWorld::ThreadLocalCommands, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<hkRefPtr<hclBSClothParameterizedWindAction>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::ConstructEntry(BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy> *, hknpBSWorld *const &, hknpBSWorld *const &);
template bhkBipedOrientationController * BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController>::Create();
template bhkCollisionFilter * BSTSingletonSDMOpStaticBuffer<bhkCollisionFilter>::Create();
template bhkMultithreadedSystem * BSTSingletonSDMOpStaticBuffer<bhkMultithreadedSystem>::Create();
template hknpBSShapeCodec * BSTSingletonSDMOpStaticBuffer<hknpBSShapeCodec>::Create();
template hknpBackfaceCollisionModifier * BSTSingletonSDMOpStaticBuffer<hknpBackfaceCollisionModifier>::Create();
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkCharProxyController *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<bhkCharProxyController *, unsigned int, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkCharRigidBodyController *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<bhkCharRigidBodyController *, unsigned int, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>::Deallocate(BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy> *) const;
template int volatile BSTAtomicValue<int volatile>::Decrement();
template void BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController>::Destroy(bhkBipedOrientationController *);
template void BSTSingletonSDMOpStaticBuffer<bhkCollisionFilter>::Destroy(bhkCollisionFilter *);
template void BSTSingletonSDMOpStaticBuffer<bhkMultithreadedSystem>::Destroy(bhkMultithreadedSystem *);
template void BSTSingletonSDMOpStaticBuffer<hknpBSShapeCodec>::Destroy(hknpBSShapeCodec *);
template void BSTSingletonSDMOpStaticBuffer<hknpBackfaceCollisionModifier>::Destroy(hknpBackfaceCollisionModifier *);
template void BSTScatterTableKernel<BSTScatterTableTraits<bhkCharProxyController *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkCharProxyController *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkCharProxyController *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<bhkCharProxyController *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<bhkCharRigidBodyController *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkCharRigidBodyController *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkCharRigidBodyController *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<bhkCharRigidBodyController *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::DestructEntry(BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy> *);
template void BSTArray<bhkCharProxyController *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<bhkCharRigidBodyController *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyMassCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<bhkCharRigidBodyManager::AddConstraintImmediateCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<bhkCharProxyManager::AddDynamicBodyContactCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<bhkCharProxyManager::DeferredHkObjectInteractionsCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<bhkCharProxyManager::HandleBumpedCharacterCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<bhkCharRigidBodyManager::HandleBumpedCharacterCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<bhkCharRigidBodyManager::SetCharRBLinVelCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<DeferredPhysicsWorld::ThreadLocalCommands, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<bhkCharProxyManager::TriggerVolumeEventCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<hkRefPtr<hclBSClothParameterizedWindAction>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::EndImpl() const;
template int volatile BSTAtomicValue<int volatile>::Get() const;
template BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::GetNewEntry(BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy> *);
template int BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0>::GetNumElements() const;
template BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::GetOccupied(BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy> const *);
template unsigned int BSTScatterTableDefaultHashPolicy<hknpBSWorld *>::Hash(hknpBSWorld *const &) const;
template BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy> *, unsigned int);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::HashToIndex(unsigned int) const;
template void BSTSingletonSDM<bhkBipedOrientationController, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<bhkCollisionFilter, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<bhkMultithreadedSystem, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<hknpBSShapeCodec, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<hknpBackfaceCollisionModifier, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<bhkBipedOrientationController, BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<bhkCollisionFilter, BSTSingletonSDMOpStaticBuffer<bhkCollisionFilter>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<bhkMultithreadedSystem, BSTSingletonSDMOpStaticBuffer<bhkMultithreadedSystem>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<hknpBSShapeCodec, BSTSingletonSDMOpStaticBuffer<hknpBSShapeCodec>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<hknpBackfaceCollisionModifier, BSTSingletonSDMOpStaticBuffer<hknpBackfaceCollisionModifier>>>::InitSDM();
template void BSTScatterTableKernel<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::InitializeTable(BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy> *);
template void BSTSingletonSDM<bhkBipedOrientationController, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<bhkCollisionFilter, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<bhkMultithreadedSystem, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<hknpBSShapeCodec, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<hknpBackfaceCollisionModifier, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<bhkBipedOrientationController, BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<bhkCollisionFilter, BSTSingletonSDMOpStaticBuffer<bhkCollisionFilter>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<bhkMultithreadedSystem, BSTSingletonSDMOpStaticBuffer<bhkMultithreadedSystem>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<hknpBSShapeCodec, BSTSingletonSDMOpStaticBuffer<hknpBSShapeCodec>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<hknpBackfaceCollisionModifier, BSTSingletonSDMOpStaticBuffer<hknpBackfaceCollisionModifier>>>::KillSDM();
template void BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template hkBlockStreamBase::Block * BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0>::Next();
template void BSTScatterTableKernel<BSTScatterTableTraits<bhkCharProxyController *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkCharProxyController *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkCharProxyController *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(bhkCharProxyController *const &, unsigned int const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<bhkCharRigidBodyController *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkCharRigidBodyController *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkCharRigidBodyController *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(bhkCharRigidBodyController *const &, unsigned int const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpFunctor(hknpBSWorld *const &, hknpBSWorld *const &);
template void * BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<bhkCollisionFilter>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<bhkMultithreadedSystem>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<hknpBSShapeCodec>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<hknpBackfaceCollisionModifier>::QBuffer();
template hknpBSShapeCodec & BSTSingletonSDM<hknpBSShapeCodec, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template hknpBSShapeCodec & BSTSingletonSDMBase<BSTSDMTraits<hknpBSShapeCodec, BSTSingletonSDMOpStaticBuffer<hknpBSShapeCodec>>>::QInstance();
template bhkBipedOrientationController *& BSTSingletonSDMBase<BSTSDMTraits<bhkBipedOrientationController, BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController>>>::QInstancePtr();
template hknpBSShapeCodec *& BSTSingletonSDMBase<BSTSDMTraits<hknpBSShapeCodec, BSTSingletonSDMOpStaticBuffer<hknpBSShapeCodec>>>::QInstancePtr();
template bool bhkBlockStreamAllocator<2048>::QIsRootBlock(hkBlockStreamBase::Block const *) const;
template bhkCharProxyController *const & BSTScatterTableDefaultKVStorage<bhkCharProxyController *, unsigned int>::QKey() const;
template bhkCharRigidBodyController *const & BSTScatterTableDefaultKVStorage<bhkCharRigidBodyController *, unsigned int>::QKey() const;
template bhkCharProxyController *const & BSTScatterTableEntry<bhkCharProxyController *, unsigned int, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template bhkCharRigidBodyController *const & BSTScatterTableEntry<bhkCharRigidBodyController *, unsigned int, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template hknpBSWorld *const & BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>::QKey() const;
template hknpBSWorld *const & BSTSetKeyValuePolicy<hknpBSWorld *, hknpBSWorld *>::QKey() const;
template BSTScatterTableEntry<bhkCharProxyController *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<bhkCharProxyController *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkCharProxyController *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkCharProxyController *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<bhkCharRigidBodyController *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<bhkCharRigidBodyController *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkCharRigidBodyController *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkCharRigidBodyController *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::QTerminatorAddr();
template unsigned int const & BSTScatterTableDefaultKVStorage<bhkCharProxyController *, unsigned int>::QValue() const;
template unsigned int const & BSTScatterTableDefaultKVStorage<bhkCharRigidBodyController *, unsigned int>::QValue() const;
template unsigned int const & BSTScatterTableEntry<bhkCharProxyController *, unsigned int, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template unsigned int const & BSTScatterTableEntry<bhkCharRigidBodyController *, unsigned int, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template hknpBSWorld *const & BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>::QValue() const;
template hknpBSWorld *const & BSTSetKeyValuePolicy<hknpBSWorld *, hknpBSWorld *>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::Rehash();
template void BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template bool BSTScatterTableKernel<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::SetAt(BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy> *, unsigned int, BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::SetAtIfNotPresentImpl(hknpBSWorld *const &, hknpBSWorld *const &);
template struct Emit<void (*)(bool), &bhkAutoWorldMark::SetHavokStepMTSection>;
template bool BSTArray<DeferredPhysicsWorld::ThreadLocalCommands, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::SetTableCounters(unsigned int);
template void BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0>::Sync(BSIntToType<0>);
template bool BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0>::TryAdd(hkBlockStreamBase::Block *);
template void hkArrayBase<hknpCharacterProxy::ObjectInteraction>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclFullClothJob>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkSignal1<hknpBodyQualityId>::_fire(hknpBodyQualityId);
template hkResult hkArrayBase<hclFullClothJob>::_reserve(hkMemoryAllocator &, int);
template BSTArrayIterator<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>> BSTArray<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::begin();
template BSTArrayIterator<DeferredPhysicsWorld::Command<hknpSetBodyMassCommand>> BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyMassCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::begin();
template BSTArrayIterator<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>> BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::begin();
template BSTArrayIterator<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>> BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::begin();
template BSTArrayIterator<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>> BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::begin();
template BSTArrayIterator<DeferredPhysicsWorld::ThreadLocalCommands> BSTArray<DeferredPhysicsWorld::ThreadLocalCommands, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>> BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<hkRefPtr<hclClothInstance>> BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>::begin() const;
template hclClothInstance ** hkArrayBase<hclClothInstance *>::begin();
template hclSimClothInstance ** hkArrayBase<hclSimClothInstance *>::begin();
template hclTransformSet ** hkArrayBase<hclTransformSet *>::begin();
template hclFullClothJob * hkArrayBase<hclFullClothJob>::begin();
template void bhkBlockStreamAllocator<2048>::blockAllocBatch(hkBlockStreamBase::Block **, int);
template void bhkBlockStreamAllocator<2048>::blockFreeBatch(hkBlockStreamBase::Block **, int);
template void hkSignal2<hknpWorld *, hknpBodyManager *>::GlobalSlot<void (*)(hknpWorld *, hknpBodyManager *)>::call(hknpWorld *, hknpBodyManager *);
template void hkSignal2<hknpWorld *, hknpConstraintManager *>::GlobalSlot<void (*)(hknpWorld *, hknpConstraintManager *)>::call(hknpWorld *, hknpConstraintManager *);
template void hkSignal2<hknpWorld *, hknpMotionManager *>::GlobalSlot<void (*)(hknpWorld *, hknpMotionManager *)>::call(hknpWorld *, hknpMotionManager *);
template void hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<bhkTrapListener, void (bhkTrapListener::*)(hknpWorld *, hknpBodyId)>::call(hknpWorld *, hknpBodyId);
template void hkSignal2<hknpWorld *, hknpSolverData *>::MemberSlot<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld *, hknpSolverData *)>::call(hknpWorld *, hknpSolverData *);
template void hkSignal3<hknpWorld *, hknpConstraintCinfo const *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::MemberSlot<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld *, hknpConstraintCinfo const *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>)>::call(hknpWorld *, hknpConstraintCinfo const *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>);
template void hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::MemberSlot<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>)>::call(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>);
template void hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld *, hknpBodyId)>::call(hknpWorld *, hknpBodyId);
template void hkArrayBase<hknpCharacterProxy::ObjectInteraction>::clear();
template void hkArrayBase<hclFullClothJob>::clear();
template void hkArray<hknpCharacterProxy::ObjectInteraction, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclFullClothJob, hkContainerHeapAllocator>::clearAndDeallocate();
template BSTArrayIterator<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>> BSTArray<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::end();
template BSTArrayIterator<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>> BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::end();
template BSTArrayIterator<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>> BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::end();
template BSTArrayIterator<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>> BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::end();
template BSTArrayIterator<DeferredPhysicsWorld::ThreadLocalCommands> BSTArray<DeferredPhysicsWorld::ThreadLocalCommands, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>> BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<hkRefPtr<hclClothInstance>> BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>::end() const;
template unsigned int const * hkArrayBase<unsigned int>::end() const;
template hclClothInstance ** hkArrayBase<hclClothInstance *>::end();
template hclSimClothInstance ** hkArrayBase<hclSimClothInstance *>::end();
template hclTransformSet ** hkArrayBase<hclTransformSet *>::end();
template hclFullClothJob * hkArrayBase<hclFullClothJob>::end();
template unsigned int hkMultiMapOperations<unsigned int>::equal(unsigned int, unsigned int);
template void bhkBlockStreamAllocator<2048>::freeAllRemainingAllocations();
template int bhkBlockStreamAllocator<2048>::getBytesUsed() const;
template int hkArrayBase<hclFullClothJob>::getCapacity() const;
template int bhkBlockStreamAllocator<2048>::getMaxBytesUsed() const;
template void bhkBlockStreamAllocator<2048>::getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &) const;
template Dummy * hkMultiMap<unsigned int, unsigned int, hkMultiMapOperations<unsigned int>, hkContainerHeapAllocator>::getNext(Dummy *, unsigned int) const;
template int hkArrayBase<hclClothInstance *>::getSize() const;
template int hkArrayBase<hclTransformSet *>::getSize() const;
template int hkArrayBase<hclFullClothJob>::getSize() const;
template unsigned int hkMultiMap<unsigned int, unsigned int, hkMultiMapOperations<unsigned int>, hkContainerHeapAllocator>::getValue(Dummy *) const;
template unsigned int hkMultiMapOperations<unsigned int>::hash(unsigned int, unsigned int);
template int hkArrayBase<hclClothInstance *>::indexOf(hclClothInstance *const &, int, int) const;
template void hkMultiMapOperations<unsigned int>::invalidate(unsigned int &);
template hkBool hkArrayBase<hclTransformSet *>::isEmpty() const;
template hkBool hkMultiMap<unsigned int, unsigned int, hkMultiMapOperations<unsigned int>, hkContainerHeapAllocator>::isValid(Dummy *) const;
template unsigned int hkMultiMapOperations<unsigned int>::isValid(unsigned int);
template unsigned int hkSignal2<hknpWorld *, hknpBodyManager *>::GlobalSlot<void (*)(hknpWorld *, hknpBodyManager *)>::matchMethod(void const *, int) const;
template unsigned int hkSignal2<hknpWorld *, hknpConstraintManager *>::GlobalSlot<void (*)(hknpWorld *, hknpConstraintManager *)>::matchMethod(void const *, int) const;
template unsigned int hkSignal2<hknpWorld *, hknpMotionManager *>::GlobalSlot<void (*)(hknpWorld *, hknpMotionManager *)>::matchMethod(void const *, int) const;
template unsigned int hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<bhkTrapListener, void (bhkTrapListener::*)(hknpWorld *, hknpBodyId)>::matchMethod(void const *, int) const;
template unsigned int hkSignal2<hknpWorld *, hknpSolverData *>::MemberSlot<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld *, hknpSolverData *)>::matchMethod(void const *, int) const;
template unsigned int hkSignal3<hknpWorld *, hknpConstraintCinfo const *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::MemberSlot<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld *, hknpConstraintCinfo const *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>)>::matchMethod(void const *, int) const;
template unsigned int hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::MemberSlot<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>)>::matchMethod(void const *, int) const;
template unsigned int hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld *, hknpBodyId)>::matchMethod(void const *, int) const;
template hkResult hkArray<hclFullClothJob, hkContainerHeapAllocator>::reserve(int);
template void hkRefPtr<hclBSClothParameterizedWindAction>::setAndDontIncrementRefCount(hclBSClothParameterizedWindAction *);
template void hkRefPtr<hclBSWorld>::setAndDontIncrementRefCount(hclBSWorld *);
template void hkRefPtr<hkTaskQueue>::setAndDontIncrementRefCount(hkTaskQueue *);
template void hkRefPtr<hkbnpPhysicsInterface>::setAndDontIncrementRefCount(hkbnpPhysicsInterface *);
template void hkRefPtr<hknpBSWorld>::setAndDontIncrementRefCount(hknpBSWorld *);
template void hkRefPtr<hknpBroadPhaseConfig>::setAndDontIncrementRefCount(hknpBroadPhaseConfig *);
template struct Emit<void (hknpWorld::*)(hknpBodyId, hknpWorld::RebuildCachesMode), &hknpWorld::setBodyKeyframed>;
template struct Emit<void (hknpWorld::*)(hknpBodyId, hknpWorld::RebuildCachesMode), &hknpWorld::setBodyStatic>;
template hknpBSWorld const * hkRefPtr<hknpBSWorld const>::val() const;
template hclBSClothParameterizedWindAction * hkRefPtr<hclBSClothParameterizedWindAction>::val() const;
template hclClothInstance * hkRefPtr<hclClothInstance>::val() const;

#ifdef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBSWorld *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<hknpBSWorld *, hknpBSWorld *, ::BSTSetKeyValuePolicy> const *, unsigned int);
template void DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>::operator delete(void *, void *);
template void DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>::operator delete(void *, void *);
template void DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>::operator delete(void *, void *);
template void DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>::operator delete(void *, void *);
template void hkRefPtr<hclBSClothParameterizedWindAction>::operator delete(void *, void *);
template bool BSTArray<hkRefPtr<hclBSClothParameterizedWindAction>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template hkBool hkArrayBase<hclFullClothJob>::isEmpty() const;
#endif
