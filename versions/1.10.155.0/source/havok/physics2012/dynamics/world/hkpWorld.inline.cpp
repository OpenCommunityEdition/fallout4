// The inline functions and templates of headers that the original's compiler wrote out for hkpWorld.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkJob;
class __declspec(dllexport) hkpBroadPhaseBorderListener;
class __declspec(dllexport) hkpCollisionCallbackUtil;
class __declspec(dllexport) hkpConvexListFilter;
class __declspec(dllexport) hkpDefaultConvexListFilter;
class __declspec(dllexport) hkpPhantomBroadPhaseListener;
class __declspec(dllexport) hkpSimpleWorldRayCaster;
class __declspec(dllexport) hkpWorldRayCaster;
class __declspec(dllexport) hkpBroadPhaseCastCollector;
class __declspec(dllexport) hkpBroadPhaseListener;
class __declspec(dllexport) hkpCollidableCollidableFilter;
class __declspec(dllexport) hkpRayCollidableFilter;
class __declspec(dllexport) hkpRayShapeCollectionFilter;
class __declspec(dllexport) hkpShapeCollectionFilter;
class __declspec(dllexport) hkpWorldLinearCaster;
class __declspec(dllexport) hkpWorldPostSimulationListener;
class __declspec(dllexport) hkCriticalSection;
class __declspec(dllexport) hkpBroadPhaseBorder;
class __declspec(dllexport) hkpCollisionAgentConfig;
class __declspec(dllexport) hkpCollisionDispatcher;
class __declspec(dllexport) hkpDefaultWorldMaintenanceMgr;
class __declspec(dllexport) hkpEntityEntityBroadPhaseListener;
class __declspec(dllexport) hkpMtThreadStructure;
class __declspec(dllexport) hkpNullCollisionFilter;
class __declspec(dllexport) hkpNullContactMgrFactory;
class __declspec(dllexport) hkpPhysicsSystem;
class __declspec(dllexport) hkpProcessCollisionInput;
class __declspec(dllexport) hkpSimulationIsland;
class __declspec(dllexport) hkpTypedBroadPhaseDispatcher;
struct __declspec(dllexport) hkpViolatedConstraintArray;
class __declspec(dllexport) hkpWorldOperationQueue;
class __declspec(dllexport) hkpContactMgr;
class __declspec(dllexport) hkpContactMgrFactory;
class __declspec(dllexport) hkpNullContactMgr;
class __declspec(dllexport) hkpWorld;
class __declspec(dllexport) hkpSimulation;
class __declspec(dllexport) hkpConstraintInstance;
class __declspec(dllexport) hkpCdBodyPairCollector;
class __declspec(dllexport) hkpWorldExtension;
class __declspec(dllexport) hkpCdBody;
class __declspec(dllexport) hkpBroadPhase;
class __declspec(dllexport) hkpAction;
class __declspec(dllexport) hkpCollisionFilter;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/array/hksmallarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/debugutil/multithreadcheck/hkmultithreadcheck.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/thread/criticalsection/hkcriticalsection.h"
#include "havok/common/base/thread/jobqueue/hkjobqueue.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/types/physics/hkstepinfo.h"
#include "havok/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/physics/constraintsolver/solve/hkpsolverinfo.h"
#include "havok/physics2012/collide/agent/query/hkpcdbodypaircollector.h"
#include "havok/physics2012/collide/agent/query/hkplinearcastcollisioninput.h"
#include "havok/physics2012/dynamics/constraint/chain/hkpconstraintchaininstance.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"
#include "havok/source/common/base/thread/jobqueue/hkjobqueue.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraintsolver/solve/hkpsolverinfo.h"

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
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
float (*phkMath_sqrt)(const float) = &hkMath::sqrt;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template hkpSimulationIsland const ** hkMemoryAllocator::_bufAlloc<hkpSimulationIsland const *>(int &);










































template void hkArrayUtil::destruct<hkpSimulationIsland const *>(hkpSimulationIsland const **, int, hkTrait::TraitBool<1>);





template hkAabb * hkAllocateChunk<hkAabb>(int, int);









template hkArray<hkpConstraintListener *, hkContainerHeapAllocator>::hkArray();



template hkArray<hkpEntity *, hkContainerTempAllocator>::hkArray();







template hkArray<hkpSimulationIsland *, hkContainerHeapAllocator>::hkArray();

template hkArray<hkpWorldExtension *, hkContainerHeapAllocator>::hkArray();


template hkArray<hkpWorldPostSimulationListener *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkpSimulationIsland const *, hkContainerHeapAllocator>::hkArray(int);





template hkArrayBase<hkpConstraintListener *>::hkArrayBase();










template hkArrayBase<hkpSimulationIsland *>::hkArrayBase();

template hkArrayBase<hkpWorldExtension *>::hkArrayBase();


template hkArrayBase<hkpWorldPostSimulationListener *>::hkArrayBase();
template hkArrayBase<hkpSimulationIsland const *>::hkArrayBase();





template hkEnum<hkJobSpuType, unsigned char>::hkEnum(hkJobSpuType);
template hkEnum<hkJobType, unsigned char>::hkEnum(hkJobType);


template hkInplaceArray<hkpEntity *, 4, hkContainerHeapAllocator>::hkInplaceArray(int);





template hkPadSpu<hkpCollisionDispatcher *>::hkPadSpu();

template hkPadSpu<hkpCollisionFilter const *>::hkPadSpu();
template hkPadSpu<hkpConvexListFilter const *>::hkPadSpu();


template hkRefPtr<hkpCollisionFilter>::hkRefPtr(hkRefPtr<hkpCollisionFilter> const &);
template hkRefPtr<hkpConvexListFilter>::hkRefPtr(hkRefPtr<hkpConvexListFilter> const &);




template hkArray<hkpConstraintListener *, hkContainerHeapAllocator>::~hkArray();


template hkArray<hkpEntity *, hkContainerTempAllocator>::~hkArray();






template hkArray<hkpSimulationIsland *, hkContainerHeapAllocator>::~hkArray();

template hkArray<hkpWorldExtension *, hkContainerHeapAllocator>::~hkArray();


template hkArray<hkpWorldPostSimulationListener *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkpSimulationIsland const *, hkContainerHeapAllocator>::~hkArray();






template hkArrayBase<hkpConstraintListener *>::~hkArrayBase();






template hkArrayBase<hkpPhantom *>::~hkArrayBase();
template hkArrayBase<hkpPhantomListener *>::~hkArrayBase();
template hkArrayBase<hkpSimulationIsland *>::~hkArrayBase();
template hkArrayBase<hkpWorldDeletionListener *>::~hkArrayBase();
template hkArrayBase<hkpWorldExtension *>::~hkArrayBase();
template hkArrayBase<hkpWorldPostCollideListener *>::~hkArrayBase();
template hkArrayBase<hkpWorldPostIntegrateListener *>::~hkArrayBase();
template hkArrayBase<hkpWorldPostSimulationListener *>::~hkArrayBase();
template hkArrayBase<hkpSimulationIsland const *>::~hkArrayBase();
template hkArrayBase<hkpEndOfStepCallbackUtil::Collision>::~hkArrayBase();
template hkArrayBase<hkpEndOfStepCallbackUtil::NewCollision>::~hkArrayBase();
template hkArrayBase<hkpBroadPhaseHandlePair>::~hkArrayBase();
template hkInplaceArray<hkpAgentNnEntry *, 32, hkContainerHeapAllocator>::~hkInplaceArray();
template hkInplaceArray<hkpEntity *, 4, hkContainerHeapAllocator>::~hkInplaceArray();
template hkInplaceArray<hkpBroadPhaseHandlePair, 128, hkContainerHeapAllocator>::~hkInplaceArray();
template hkLocalArray<hkpBroadPhaseHandle *>::~hkLocalArray();
template hkLocalArray<hkpBroadPhaseHandlePair>::~hkLocalArray();
template void hkEnum<hkpWorldCinfo::SimulationType, int>::operator=(hkpWorldCinfo::SimulationType);
template void hkEnum<hkJobSpuType, unsigned char>::operator=(hkJobSpuType);
template void hkEnum<hkpCollisionFilter::hkpFilterType, unsigned int>::operator=(hkpCollisionFilter::hkpFilterType);
template void hkEnum<hkpUpdateCollectionFilterMode, unsigned char>::operator=(hkpUpdateCollectionFilterMode);
template void hkEnum<hkpUpdateCollisionFilterOnWorldMode, unsigned char>::operator=(hkpUpdateCollisionFilterOnWorldMode);
template void hkPadSpu<hkpCollisionQualityInfo *>::operator=(hkpCollisionQualityInfo *);
template void hkPadSpu<hkpCollisionDispatcher *>::operator=(hkpCollisionDispatcher *);
template void hkPadSpu<hkpCollisionFilter const *>::operator=(hkpCollisionFilter const *);
template void hkPadSpu<hkpConvexListFilter const *>::operator=(hkpConvexListFilter const *);
template void hkRefPtr<hkWorldMemoryAvailableWatchDog>::operator=(hkRefPtr<hkWorldMemoryAvailableWatchDog> const &);
template void hkRefPtr<hkWorldMemoryAvailableWatchDog>::operator=(hkWorldMemoryAvailableWatchDog *);
template void hkRefPtr<hkpCollisionFilter>::operator=(hkpCollisionFilter *);
template void hkRefPtr<hkpConvexListFilter>::operator=(hkpConvexListFilter *);
template hkBool hkEnum<hkpWorldCinfo::BroadPhaseType, signed char>::operator==(hkpWorldCinfo::BroadPhaseType) const;
template hkBool hkEnum<hkpWorldCinfo::ContactPointGeneration, signed char>::operator==(hkpWorldCinfo::ContactPointGeneration) const;
template hkBool hkEnum<hkpWorldCinfo::SimulationType, int>::operator==(hkpWorldCinfo::SimulationType) const;
template hkBool hkEnum<hkpWorldCinfo::BroadPhaseBorderBehaviour, signed char>::operator!=(hkpWorldCinfo::BroadPhaseBorderBehaviour) const;
template hkBool hkEnum<hkpWorldCinfo::BroadPhaseType, signed char>::operator!=(hkpWorldCinfo::BroadPhaseType) const;
template hkBool hkEnum<hkpWorldCinfo::SimulationType, signed char>::operator!=(hkpWorldCinfo::SimulationType) const;
template hkpAgentNnSector *& hkArrayBase<hkpAgentNnSector *>::operator[](int);
template hkpAction *const & hkArrayBase<hkpAction *>::operator[](int) const;
template hkpActionListener *& hkArrayBase<hkpActionListener *>::operator[](int);
template hkpBroadPhaseHandle *& hkArrayBase<hkpBroadPhaseHandle *>::operator[](int);
template hkpConstraintListener *& hkArrayBase<hkpConstraintListener *>::operator[](int);
template hkpContactImpulseLimitBreachedListener *& hkArrayBase<hkpContactImpulseLimitBreachedListener *>::operator[](int);
template hkpContactListener *& hkArrayBase<hkpContactListener *>::operator[](int);
template hkpEntity *const & hkArrayBase<hkpEntity *>::operator[](int) const;
template hkpEntityListener *& hkArrayBase<hkpEntityListener *>::operator[](int);
template hkpIslandActivationListener *& hkArrayBase<hkpIslandActivationListener *>::operator[](int);
template hkpIslandPostCollideListener *& hkArrayBase<hkpIslandPostCollideListener *>::operator[](int);
template hkpIslandPostIntegrateListener *& hkArrayBase<hkpIslandPostIntegrateListener *>::operator[](int);
template hkpPhantom *& hkArrayBase<hkpPhantom *>::operator[](int);
template hkpPhantom *const & hkArrayBase<hkpPhantom *>::operator[](int) const;
template hkpPhantomListener *& hkArrayBase<hkpPhantomListener *>::operator[](int);
template hkpSimulationIsland *& hkArrayBase<hkpSimulationIsland *>::operator[](int);
template hkpSimulationIsland *const & hkArrayBase<hkpSimulationIsland *>::operator[](int) const;
template hkpWorldDeletionListener *& hkArrayBase<hkpWorldDeletionListener *>::operator[](int);
template hkpWorldExtension *& hkArrayBase<hkpWorldExtension *>::operator[](int);
template hkpWorldExtension *const & hkArrayBase<hkpWorldExtension *>::operator[](int) const;
template hkpWorldPostCollideListener *& hkArrayBase<hkpWorldPostCollideListener *>::operator[](int);
template hkpWorldPostIntegrateListener *& hkArrayBase<hkpWorldPostIntegrateListener *>::operator[](int);
template hkpWorldPostSimulationListener *& hkArrayBase<hkpWorldPostSimulationListener *>::operator[](int);
template hkpSimulationIsland const *& hkArrayBase<hkpSimulationIsland const *>::operator[](int);
template hkpLinkedCollidable::CollisionEntry & hkArrayBase<hkpLinkedCollidable::CollisionEntry>::operator[](int);
template hkpBroadPhaseHandlePair & hkArrayBase<hkpBroadPhaseHandlePair>::operator[](int);
template struct EmitConversion<hkEnum<hkpConstraintAtom::AtomType, unsigned short>, hkpConstraintAtom::AtomType>;
template struct EmitConversion<hkEnum<hkpWorldCinfo::BroadPhaseBorderBehaviour, signed char>, hkpWorldCinfo::BroadPhaseBorderBehaviour>;
template struct EmitConversion<hkEnum<hkpWorldCinfo::ContactPointGeneration, signed char>, hkpWorldCinfo::ContactPointGeneration>;
template struct EmitConversion<hkEnum<hkpWorldCinfo::SimulationType, signed char>, hkpWorldCinfo::SimulationType>;
template struct EmitConversion<hkEnum<hkpWorldCinfo::SimulationType, int>, hkpWorldCinfo::SimulationType>;
template struct EmitConversion<hkRefPtr<hkWorldMemoryAvailableWatchDog>, hkWorldMemoryAvailableWatchDog *>;
template struct EmitConversion<hkRefPtr<hkpCollisionFilter>, hkpCollisionFilter *>;
template struct EmitConversion<hkRefPtr<hkpConvexListFilter>, hkpConvexListFilter *>;
template hkpCollisionDispatcher * hkPadSpu<hkpCollisionDispatcher *>::operator->() const;
template void hkArrayBase<hkpEntity *>::_append(hkMemoryAllocator &, hkpEntity *const *, int);
template void hkArrayBase<hkpAgentNnEntry *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpActionListener *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpBroadPhaseHandle *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpConstraintListener *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpContactImpulseLimitBreachedListener *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpContactListener *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpEntityListener *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpIslandActivationListener *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpIslandPostCollideListener *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpIslandPostIntegrateListener *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpPhantom *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpPhantomListener *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpSimulationIsland *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpWorldDeletionListener *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpWorldExtension *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpWorldPostCollideListener *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpWorldPostIntegrateListener *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpWorldPostSimulationListener *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpSimulationIsland const *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpEndOfStepCallbackUtil::Collision>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpEndOfStepCallbackUtil::NewCollision>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpBroadPhaseHandlePair>::_clearAndDeallocate(hkMemoryAllocator &);
template hkpBroadPhaseHandlePair & hkArrayBase<hkpBroadPhaseHandlePair>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkpAgentNnEntry *>::_pushBack(hkMemoryAllocator &, hkpAgentNnEntry *const &);
template void hkArrayBase<hkpActionListener *>::_pushBack(hkMemoryAllocator &, hkpActionListener *const &);
template void hkArrayBase<hkpConstraintListener *>::_pushBack(hkMemoryAllocator &, hkpConstraintListener *const &);
template void hkArrayBase<hkpContactImpulseLimitBreachedListener *>::_pushBack(hkMemoryAllocator &, hkpContactImpulseLimitBreachedListener *const &);
template void hkArrayBase<hkpContactListener *>::_pushBack(hkMemoryAllocator &, hkpContactListener *const &);
template void hkArrayBase<hkpEntity *>::_pushBack(hkMemoryAllocator &, hkpEntity *const &);
template void hkArrayBase<hkpEntityListener *>::_pushBack(hkMemoryAllocator &, hkpEntityListener *const &);
template void hkArrayBase<hkpIslandActivationListener *>::_pushBack(hkMemoryAllocator &, hkpIslandActivationListener *const &);
template void hkArrayBase<hkpIslandPostCollideListener *>::_pushBack(hkMemoryAllocator &, hkpIslandPostCollideListener *const &);
template void hkArrayBase<hkpIslandPostIntegrateListener *>::_pushBack(hkMemoryAllocator &, hkpIslandPostIntegrateListener *const &);
template void hkArrayBase<hkpPhantom *>::_pushBack(hkMemoryAllocator &, hkpPhantom *const &);
template void hkArrayBase<hkpPhantomListener *>::_pushBack(hkMemoryAllocator &, hkpPhantomListener *const &);
template void hkArrayBase<hkpPhysicsSystem *>::_pushBack(hkMemoryAllocator &, hkpPhysicsSystem *const &);
template void hkArrayBase<hkpSimulationIsland *>::_pushBack(hkMemoryAllocator &, hkpSimulationIsland *const &);
template void hkArrayBase<hkpWorldDeletionListener *>::_pushBack(hkMemoryAllocator &, hkpWorldDeletionListener *const &);
template void hkArrayBase<hkpWorldExtension *>::_pushBack(hkMemoryAllocator &, hkpWorldExtension *const &);
template void hkArrayBase<hkpWorldPostCollideListener *>::_pushBack(hkMemoryAllocator &, hkpWorldPostCollideListener *const &);
template void hkArrayBase<hkpWorldPostIntegrateListener *>::_pushBack(hkMemoryAllocator &, hkpWorldPostIntegrateListener *const &);
template void hkArrayBase<hkpWorldPostSimulationListener *>::_pushBack(hkMemoryAllocator &, hkpWorldPostSimulationListener *const &);
template hkResult hkArrayBase<hkpEntity *>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkpBroadPhaseHandle *>::_reserveExactly(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkAabb>::_reserveExactly(hkMemoryAllocator &, int);
template void hkArrayBase<hkpSimulationIsland const *>::_setDataUnchecked(hkpSimulationIsland const **, int, int);
template void hkArray<hkpEntity *, hkContainerTempAllocator>::append(hkpEntity *const *, int);
template hkpEntity *const * hkArrayBase<hkpEntity *>::begin() const;
template hkpPhantom *const * hkArrayBase<hkpPhantom *>::begin() const;
template hkpRigidBody *const * hkArrayBase<hkpRigidBody *>::begin() const;
template hkpSimulationIsland *const * hkArrayBase<hkpSimulationIsland *>::begin() const;
template hkpSimulationIsland const ** hkArrayBase<hkpSimulationIsland const *>::begin();
template hkpBroadPhaseHandlePair * hkArrayBase<hkpBroadPhaseHandlePair>::begin();
template void hkArrayBase<hkpAgentNnEntry *>::clear();
template void hkArrayBase<hkpActionListener *>::clear();
template void hkArrayBase<hkpBroadPhaseHandle *>::clear();
template void hkArrayBase<hkpConstraintListener *>::clear();
template void hkArrayBase<hkpContactImpulseLimitBreachedListener *>::clear();
template void hkArrayBase<hkpContactListener *>::clear();
template void hkArrayBase<hkpEntityListener *>::clear();
template void hkArrayBase<hkpIslandActivationListener *>::clear();
template void hkArrayBase<hkpIslandPostCollideListener *>::clear();
template void hkArrayBase<hkpIslandPostIntegrateListener *>::clear();
template void hkArrayBase<hkpPhantom *>::clear();
template void hkArrayBase<hkpPhantomListener *>::clear();
template void hkArrayBase<hkpSimulationIsland *>::clear();
template void hkArrayBase<hkpWorldDeletionListener *>::clear();
template void hkArrayBase<hkpWorldExtension *>::clear();
template void hkArrayBase<hkpWorldPostCollideListener *>::clear();
template void hkArrayBase<hkpWorldPostIntegrateListener *>::clear();
template void hkArrayBase<hkpWorldPostSimulationListener *>::clear();
template void hkArrayBase<hkpSimulationIsland const *>::clear();
template void hkArrayBase<hkpEndOfStepCallbackUtil::Collision>::clear();
template void hkArrayBase<hkpEndOfStepCallbackUtil::NewCollision>::clear();
template void hkArrayBase<hkpBroadPhaseHandlePair>::clear();
template void hkArray<hkpAgentNnEntry *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkpActionListener *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkpBroadPhaseHandle *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkpBroadPhaseHandle *, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<hkpConstraintListener *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkpContactImpulseLimitBreachedListener *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkpContactListener *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkpEntity *, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<hkpEntityListener *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkpIslandActivationListener *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkpIslandPostCollideListener *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkpIslandPostIntegrateListener *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkpPhantom *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkpPhantomListener *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkpSimulationIsland *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkpWorldDeletionListener *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkpWorldExtension *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkpWorldPostCollideListener *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkpWorldPostIntegrateListener *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkpWorldPostSimulationListener *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkpSimulationIsland const *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkpEndOfStepCallbackUtil::Collision, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkpEndOfStepCallbackUtil::NewCollision, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<hkpSimulationIsland const *>::copy(hkpSimulationIsland const **, hkpSimulationIsland const *const *, int);
template hkpSimulationIsland *const * hkArrayBase<hkpSimulationIsland *>::end() const;
template hkAabb * hkArrayBase<hkAabb>::expandByUnchecked(int);
template hkpBroadPhaseHandlePair & hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator>::expandOne();
template struct Emit<const hkArray<hkpAction *, hkContainerHeapAllocator> & (hkpPhysicsSystem::*)() const, &hkpPhysicsSystem::getActions>;
template struct Emit<const hkArray<hkpAction *, hkContainerHeapAllocator> & (hkpSimulationIsland::*)() const, &hkpSimulationIsland::getActions>;
template struct Emit<const hkArray<hkpSimulationIsland *, hkContainerHeapAllocator> & (hkpWorld::*)() const, &hkpWorld::getActiveSimulationIslands>;
template int hkArrayBase<hkpAgentNnEntry *>::getCapacity() const;
template int hkArrayBase<hkpActionListener *>::getCapacity() const;
template int hkArrayBase<hkpBroadPhaseHandle *>::getCapacity() const;
template int hkArrayBase<hkpConstraintListener *>::getCapacity() const;
template int hkArrayBase<hkpContactImpulseLimitBreachedListener *>::getCapacity() const;
template int hkArrayBase<hkpContactListener *>::getCapacity() const;
template int hkArrayBase<hkpEntityListener *>::getCapacity() const;
template int hkArrayBase<hkpIslandActivationListener *>::getCapacity() const;
template int hkArrayBase<hkpIslandPostCollideListener *>::getCapacity() const;
template int hkArrayBase<hkpIslandPostIntegrateListener *>::getCapacity() const;
template int hkArrayBase<hkpPhantom *>::getCapacity() const;
template int hkArrayBase<hkpPhantomListener *>::getCapacity() const;
template int hkArrayBase<hkpPhysicsSystem *>::getCapacity() const;
template int hkArrayBase<hkpSimulationIsland *>::getCapacity() const;
template int hkArrayBase<hkpWorldDeletionListener *>::getCapacity() const;
template int hkArrayBase<hkpWorldExtension *>::getCapacity() const;
template int hkArrayBase<hkpWorldPostCollideListener *>::getCapacity() const;
template int hkArrayBase<hkpWorldPostIntegrateListener *>::getCapacity() const;
template int hkArrayBase<hkpWorldPostSimulationListener *>::getCapacity() const;
template int hkArrayBase<hkpSimulationIsland const *>::getCapacity() const;
template int hkArrayBase<hkpEndOfStepCallbackUtil::Collision>::getCapacity() const;
template int hkArrayBase<hkpEndOfStepCallbackUtil::NewCollision>::getCapacity() const;
template int hkArrayBase<hkpBroadPhaseHandlePair>::getCapacity() const;
template struct Emit<const hkArray<hkpEntity *, hkContainerHeapAllocator> & (hkpSimulationIsland::*)() const, &hkpSimulationIsland::getEntities>;
template struct Emit<const hkArray<hkpSimulationIsland *, hkContainerHeapAllocator> & (hkpWorld::*)() const, &hkpWorld::getInactiveSimulationIslands>;
template struct Emit<const hkArray<hkpPhantom *, hkContainerHeapAllocator> & (hkpPhysicsSystem::*)() const, &hkpPhysicsSystem::getPhantoms>;
template struct Emit<const hkArray<hkpPhantom *, hkContainerHeapAllocator> & (hkpWorld::*)() const, &hkpWorld::getPhantoms>;
template int hkArrayBase<hkpAgentNnEntry *>::getSize() const;
template int hkArrayBase<hkpAgentNnSector *>::getSize() const;
template int hkArrayBase<hkpAction *>::getSize() const;
template int hkArrayBase<hkpBroadPhaseHandle *>::getSize() const;
template int hkArrayBase<hkpPhantom *>::getSize() const;
template int hkArrayBase<hkpSimulationIsland *>::getSize() const;
template int hkArrayBase<hkpWorldExtension *>::getSize() const;
template int hkArrayBase<hkpSimulationIsland const *>::getSize() const;
template int hkArrayBase<hkpBroadPhaseHandlePair>::getSize() const;
template int hkArrayBase<hkpActionListener *>::indexOf(hkpActionListener *const &, int, int) const;
template int hkArrayBase<hkpConstraintListener *>::indexOf(hkpConstraintListener *const &, int, int) const;
template int hkArrayBase<hkpContactImpulseLimitBreachedListener *>::indexOf(hkpContactImpulseLimitBreachedListener *const &, int, int) const;
template int hkArrayBase<hkpContactListener *>::indexOf(hkpContactListener *const &, int, int) const;
template int hkArrayBase<hkpEntity *>::indexOf(hkpEntity *const &, int, int) const;
template int hkArrayBase<hkpEntityListener *>::indexOf(hkpEntityListener *const &, int, int) const;
template int hkArrayBase<hkpIslandActivationListener *>::indexOf(hkpIslandActivationListener *const &, int, int) const;
template int hkArrayBase<hkpIslandPostCollideListener *>::indexOf(hkpIslandPostCollideListener *const &, int, int) const;
template int hkArrayBase<hkpIslandPostIntegrateListener *>::indexOf(hkpIslandPostIntegrateListener *const &, int, int) const;
template int hkArrayBase<hkpPhantom *>::indexOf(hkpPhantom *const &, int, int) const;
template int hkArrayBase<hkpPhantomListener *>::indexOf(hkpPhantomListener *const &, int, int) const;
template int hkArrayBase<hkpWorldDeletionListener *>::indexOf(hkpWorldDeletionListener *const &, int, int) const;
template int hkArrayBase<hkpWorldExtension *>::indexOf(hkpWorldExtension *const &, int, int) const;
template int hkArrayBase<hkpWorldPostCollideListener *>::indexOf(hkpWorldPostCollideListener *const &, int, int) const;
template int hkArrayBase<hkpWorldPostIntegrateListener *>::indexOf(hkpWorldPostIntegrateListener *const &, int, int) const;
template int hkArrayBase<hkpWorldPostSimulationListener *>::indexOf(hkpWorldPostSimulationListener *const &, int, int) const;
template int hkSmallArray<hkpAction *>::indexOf(hkpAction *const &) const;
template void hkArrayBase<hkpAgentNnEntry *>::popBack(int);
template void hkArrayBase<hkpSimulationIsland *>::popBack(int);
template void hkArray<hkpAgentNnEntry *, hkContainerHeapAllocator>::pushBack(hkpAgentNnEntry *const &);
template void hkArray<hkpActionListener *, hkContainerHeapAllocator>::pushBack(hkpActionListener *const &);
template void hkArray<hkpConstraintListener *, hkContainerHeapAllocator>::pushBack(hkpConstraintListener *const &);
template void hkArray<hkpContactImpulseLimitBreachedListener *, hkContainerHeapAllocator>::pushBack(hkpContactImpulseLimitBreachedListener *const &);
template void hkArray<hkpContactListener *, hkContainerHeapAllocator>::pushBack(hkpContactListener *const &);
template void hkArray<hkpEntity *, hkContainerHeapAllocator>::pushBack(hkpEntity *const &);
template void hkArray<hkpEntityListener *, hkContainerHeapAllocator>::pushBack(hkpEntityListener *const &);
template void hkArray<hkpIslandActivationListener *, hkContainerHeapAllocator>::pushBack(hkpIslandActivationListener *const &);
template void hkArray<hkpIslandPostCollideListener *, hkContainerHeapAllocator>::pushBack(hkpIslandPostCollideListener *const &);
template void hkArray<hkpIslandPostIntegrateListener *, hkContainerHeapAllocator>::pushBack(hkpIslandPostIntegrateListener *const &);
template void hkArray<hkpPhantom *, hkContainerHeapAllocator>::pushBack(hkpPhantom *const &);
template void hkArray<hkpPhantomListener *, hkContainerHeapAllocator>::pushBack(hkpPhantomListener *const &);
template void hkArray<hkpPhysicsSystem *, hkContainerHeapAllocator>::pushBack(hkpPhysicsSystem *const &);
template void hkArray<hkpSimulationIsland *, hkContainerHeapAllocator>::pushBack(hkpSimulationIsland *const &);
template void hkArray<hkpWorldDeletionListener *, hkContainerHeapAllocator>::pushBack(hkpWorldDeletionListener *const &);
template void hkArray<hkpWorldExtension *, hkContainerHeapAllocator>::pushBack(hkpWorldExtension *const &);
template void hkArray<hkpWorldPostCollideListener *, hkContainerHeapAllocator>::pushBack(hkpWorldPostCollideListener *const &);
template void hkArray<hkpWorldPostIntegrateListener *, hkContainerHeapAllocator>::pushBack(hkpWorldPostIntegrateListener *const &);
template void hkArray<hkpWorldPostSimulationListener *, hkContainerHeapAllocator>::pushBack(hkpWorldPostSimulationListener *const &);
template void hkArrayBase<hkpBroadPhaseHandle *>::pushBackUnchecked(hkpBroadPhaseHandle *const &);
template void hkArrayBase<hkpEntity *>::removeAt(int);
template void hkArrayBase<hkpPhantom *>::removeAt(int);
template void hkArrayBase<hkpWorldExtension *>::removeAt(int);
template void hkArrayBase<hkpBroadPhaseHandlePair>::removeAt(int);
template hkResult hkArray<hkpEntity *, hkContainerHeapAllocator>::reserve(int);
template hkResult hkArray<hkpEntity *, hkContainerTempAllocator>::reserve(int);
template hkResult hkArray<hkpBroadPhaseHandle *, hkContainerTempAllocator>::reserveExactly(int);
template hkResult hkArray<hkAabb, hkContainerHeapAllocator>::reserveExactly(int);
template void hkArrayBase<hkpBroadPhaseHandle *>::setSizeUnchecked(int);
template void hkArrayBase<hkAabb>::setSizeUnchecked(int);
template hkWorldMemoryAvailableWatchDog * hkRefPtr<hkWorldMemoryAvailableWatchDog>::val() const;
template hkpCollisionFilter * hkRefPtr<hkpCollisionFilter>::val() const;
template hkpConvexListFilter * hkRefPtr<hkpConvexListFilter>::val() const;
template hkBool hkLocalArray<hkpBroadPhaseHandle *>::wasReallocated() const;
template hkBool hkLocalArray<hkpBroadPhaseHandlePair>::wasReallocated() const;
