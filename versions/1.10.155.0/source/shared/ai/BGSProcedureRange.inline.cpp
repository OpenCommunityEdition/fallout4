// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureRange.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bssimplelist.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstbtree.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsingleton.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshtriangle.h"
#include "bspathfinding/bsnavmeshvertex.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingnode.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bspathfinding/bspathmanager.h"
#include "bspathfinding/imovementparameters.h"
#include "bspathfinding/movementmessagenewpath.h"
#include "bspathfinding/movementparameters.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/camera/playercamera.h"
#include "game/dialogue/menutopic.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/common/base/thread/thread/hkthreadlocaldata.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterialid.h"
#include "shared/ai/bgspackagedata.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsprocedurerange.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/misc/xgamesetting.h"
#ifdef BETAVERSION
#include "bspathfinding/bsnavmeshrender.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<MovementParameters, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator!=<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template BGSPackageDataInt * BSBetaDyncast<BGSPackageDataInt *, IPackageData *>(IPackageData *);
template void BSClamp<float>(float &, float, float);
template float BSLimit<float>(float, float, float);
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ClearNode<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node **, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ConditionalRemoveAtImpl<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor>(BSFixedString const &, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor &);
template void BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<MovementMessageUpdateRequestImmediate> *const &>(unsigned int, unsigned int, BSTEventSink<MovementMessageUpdateRequestImmediate> *const &);
template void BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::ConstructItems<BGSProcedureRangeExecState::WaypointRecord const &>(unsigned int, unsigned int, BGSProcedureRangeExecState::WaypointRecord const &);
template void BSTArray<BSPathingNode, BSTArrayHeapAllocator>::ConstructItems<BSPathingNode const &>(unsigned int, unsigned int, BSPathingNode const &);
template unsigned int Find<BSTEventSink<MovementMessageUpdateRequestImmediate> *, ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTEventSink<MovementMessageUpdateRequestImmediate> *>, BSTArrayHeapAllocator, BSTEventSink<MovementMessageUpdateRequestImmediate> *>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator> const &, BSTEventSink<MovementMessageUpdateRequestImmediate> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTEventSink<MovementMessageUpdateRequestImmediate> *> const &);
template unsigned int Find<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator, BSTEventSink<MovementMessageUpdateRequestImmediate> *>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator> const &, BSTEventSink<MovementMessageUpdateRequestImmediate> *const &);
template int BGSProcedureBase::GetParam<BGSPackageDataInt, int>(BGSProcessContext &, unsigned int, int) const;
template bool BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::InsertEntry<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *&, BSFixedString const &, Setting *const &, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::InsertEntryAtRoot<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor>(BSFixedString const &, Setting *const &, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTEventSink<MovementMessageUpdateRequestImmediate> *>, BSTArrayHeapAllocator, BSTEventSink<MovementMessageUpdateRequestImmediate> *>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator> const &, BSTEventSink<MovementMessageUpdateRequestImmediate> *const &, ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTEventSink<MovementMessageUpdateRequestImmediate> *> const &);
template bool IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator, BSTEventSink<MovementMessageUpdateRequestImmediate> *>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator> const &, BSTEventSink<MovementMessageUpdateRequestImmediate> *const &);
template bool BSPathingStreamRead::Read<float>(float &);
template bool BSPathingStreamRead::Read<BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>>(BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount> &);
template bool BSPathingStreamRead::Read<BSPathingLocation>(BSPathingLocation &);
template bool BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::RemoveEntry<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *&, BSFixedString const &, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor &);
template bool BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::RemoveEntry<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *, unsigned int &, BSFixedString const &, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor &);
template void BGSSaveGameBuffer::SaveSimpleData<int>(int);
template bool BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Search<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ExtractValueFunctor>(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node const *, BSFixedString const &, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ExtractValueFunctor &);
template bool BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::SearchAtRoot<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ExtractValueFunctor>(BSFixedString const &, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ExtractValueFunctor &) const;
template bool BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::SetAtImpl<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor>(BSFixedString const &, Setting *const &, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor &);
template bool BSPathingStreamWrite::Write<float>(float const &);
template bool BSPathingStreamWrite::Write<BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>>(BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSPathingStreamWrite::Write<BSPathingLocation>(BSPathingLocation const &);
template bool hkAtomic::compareAndSwap<unsigned int>(unsigned int volatile *, unsigned int const &, unsigned int const &);
template hkSimdFloat32 const hkSimdFloat32::getConstant<34>();
template hkVector4ComparisonMask::Mask hkVector4fComparison::getMask<7>() const;
template AutoRegisterCreator<BGSProcedureRange, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRange, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BGSPackageDataTypeCheck<BGSPackageDataInt, BGSPackageDataInt>::BGSPackageDataTypeCheck();
template BSAutoLock<BSReadWriteLock, ::BSAutoLockReadLockPolicy>::BSAutoLock(BSReadWriteLock &);
template BSAutoLock<BSSpinLock, ::BSAutoLockDefaultPolicy>::BSAutoLock(BSSpinLock &);
template BSAutoLockDefaultPolicy<BSSpinLock>::BSAutoLockDefaultPolicy();
template BSAutoLockReadLockPolicy<BSReadWriteLock>::BSAutoLockReadLockPolicy();
template BSSimpleList<Setting *>::BSSimpleList(Setting *const &);
template BSSimpleList<Setting *>::BSSimpleList();
template BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::BSTArrayAllocatorFunctor(BSTArrayHeapAllocator *);
template BSTArrayConstIterator<BSNavmeshWaypoint>::BSTArrayConstIterator(BSNavmeshWaypoint const *);
template BSTArrayConstIterator<BGSProcedureRangeExecState::WaypointRecord>::BSTArrayConstIterator(BGSProcedureRangeExecState::WaypointRecord const *);
template BSTArrayIterator<BSNavmeshWaypoint>::BSTArrayIterator(BSNavmeshWaypoint *);
template BSTArrayIterator<BGSProcedureRangeExecState::WaypointRecord>::BSTArrayIterator(BGSProcedureRangeExecState::WaypointRecord *);
template BSTBTree<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::BSTBTree(unsigned int);
template BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::BSTBTreePolicy(unsigned int);
template BSTDerivedCreator<BGSProcedureRange, IProcedure>::BSTDerivedCreator();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, Setting *, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>>>::BSTHashMapBase(unsigned int);
template BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTSmartPointer<BSActorPathingMessageQueue, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSActorPathingMessageQueue *);
template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<MovementParameters, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MovementParameters *);
template BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor>::PreviousValueInvokedDetect(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor &);
template SettingCollection<Setting>::SettingCollection();
template SettingCollectionList<Setting>::SettingCollectionList();
template SettingCollectionMap<Setting>::SettingCollectionMap(unsigned int);
template SettingT<GameSettingCollection>::SettingT(char const *, unsigned int);
template SettingT<GameSettingCollection>::SettingT(char const *, float);
template SettingT<INISettingCollection>::SettingT(char const *, float);
template SettingT<INISettingCollection>::SettingT(char const *, bool);
template hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>::hkHandle(int);
template hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>::hkHandle();
template hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>::hkHandle(int);
template hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>::hkHandle();
template hkPadSpu<unsigned int>::hkPadSpu();
template hkPadSpu<float>::hkPadSpu();
template hkPadSpu<unsigned __int64>::hkPadSpu();
template SettingCollectionMap<Setting>::Entry::Entry(SettingCollectionMap<Setting>::Entry const &);
template SettingCollectionMap<Setting>::Entry::Entry();
template BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::EntryAccum::EntryAccum();
template BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ExtractValueFunctor::ExtractValueFunctor(Setting *&);
template BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template AutoRegisterCreator<BGSProcedureRange, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRange, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BGSPackageDataTypeCheck<BGSPackageDataInt, BGSPackageDataInt>::~BGSPackageDataTypeCheck();
template BSAutoLock<BSReadWriteLock, ::BSAutoLockReadLockPolicy>::~BSAutoLock();
template BSAutoLock<BSSpinLock, ::BSAutoLockDefaultPolicy>::~BSAutoLock();
template BSAutoLockDefaultPolicy<BSSpinLock>::~BSAutoLockDefaultPolicy();
template BSAutoLockReadLockPolicy<BSReadWriteLock>::~BSAutoLockReadLockPolicy();
template BSSimpleList<Setting *>::~BSSimpleList();
template BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::~BSTArrayAllocatorFunctor();
template BSTArrayConstIterator<BSNavmeshWaypoint>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BGSProcedureRangeExecState::WaypointRecord>::~BSTArrayConstIterator();
template BSTArrayIterator<BSNavmeshWaypoint>::~BSTArrayIterator();
template BSTArrayIterator<BGSProcedureRangeExecState::WaypointRecord>::~BSTArrayIterator();
template BSTBTree<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::~BSTBTree();
template BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::~BSTBTreePolicy();
template BSTDerivedCreator<BGSProcedureRange, IProcedure>::~BSTDerivedCreator();
template BSTEventSink<MovementMessageUpdateRequestImmediate>::~BSTEventSink();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, Setting *, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>>>::~BSTHashMapBase();
template BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTSmartPointer<BSActorPathingMessageQueue, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<MovementParameters, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template SettingCollection<Setting>::~SettingCollection();
template SettingCollectionList<Setting>::~SettingCollectionList();
template SettingCollectionMap<Setting>::~SettingCollectionMap();
template SettingT<GameSettingCollection>::~SettingT();
template SettingT<INISettingCollection>::~SettingT();
template SettingCollectionMap<Setting>::Entry::~Entry();
template BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::EntryAccum::~EntryAccum();
template BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSPathingSolution *);
template BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<MovementParameters, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<MovementParameters, ::BSTSmartPointerIntrusiveRefCount>::operator=(MovementParameters *);
template BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor> const & BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor>::operator=(Setting *const &);
template hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant> & hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>::operator=(hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>);
template hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> & hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>::operator=(hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>);
template void hkPadSpu<unsigned int>::operator=(unsigned int);
template void hkPadSpu<float>::operator=(float);
template void hkPadSpu<unsigned __int64>::operator=(unsigned __int64);
template SettingCollectionMap<Setting>::Entry const & SettingCollectionMap<Setting>::Entry::operator=(SettingCollectionMap<Setting>::Entry const &);
template BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::EntryAccum const & BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::EntryAccum::operator=(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor::operator=(Setting *const &);
template bool BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<BSNavmeshWaypoint>::operator!=(BSTArrayConstIterator<BSNavmeshWaypoint> const &) const;
template bool BSTArrayConstIterator<BGSProcedureRangeExecState::WaypointRecord>::operator!=(BSTArrayConstIterator<BGSProcedureRangeExecState::WaypointRecord> const &) const;
template bool BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BSTEventSink<MovementMessageUpdateRequestImmediate> *const & BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSNavmeshTriangle const & BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSNavmeshVertex const & BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSProcedureRangeExecState::WaypointRecord & BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSProcedureRangeExecState::WaypointRecord const & BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSPathingNode & BSTArray<BSPathingNode, BSTArrayHeapAllocator>::operator[](unsigned int);
template bool ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTEventSink<MovementMessageUpdateRequestImmediate> *>::operator()(BSTEventSink<MovementMessageUpdateRequestImmediate> *const &, BSTEventSink<MovementMessageUpdateRequestImmediate> *const &) const;
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ExtractValueFunctor::operator()(Setting *const &);
template BSContainer::ForEachResult BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor::operator()(BSFixedString const &, Setting *const &);
template IMovementParameters * BSTSmartPointerIntrusiveRefCount<IMovementParameters>::Acquire(IMovementParameters *);
template MovementParameters * BSTSmartPointerIntrusiveRefCount<MovementParameters>::Acquire(MovementParameters *);
template unsigned int BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator>::Add(BSTEventSink<MovementMessageUpdateRequestImmediate> *const &);
template unsigned int BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::Add(BGSProcedureRangeExecState::WaypointRecord const &);
template void SettingCollectionList<Setting>::Add(Setting *);
template void BSSimpleList<Setting *>::AddHead(Setting *const &, BSSimpleList<Setting *> * (*)(Setting *, void *), void *);
template unsigned int BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::EntryAccum::AdoptNodeEntry(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *, unsigned int);
template bool BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::Allocate(unsigned int, unsigned int) const;
template BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::Clear(bool);
template void BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ClearImpl(bool);
template bool SettingCollection<Setting>::Close();
template void BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::Deallocate() const;
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::DeleteNode(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *, bool);
template void BSTDerivedCreator<BGSProcedureRange, IProcedure>::Destroy(IProcedure const *) const;
template void BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::End() const;
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, Setting *, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>>>::GetAt(BSFixedString const &, Setting *&) const;
template bool BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::GetAtImpl(BSFixedString const &, Setting *&) const;
template BSFixedString const & BGSPackageDataTypeCheck<BGSPackageDataInt, BGSPackageDataInt>::GetDefaultTypeName() const;
template Setting *const & BSSimpleList<Setting *>::GetItem() const;
template BSSimpleList<Setting *> * BSSimpleList<Setting *>::GetNext() const;
template BSPathingRequest * BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template BSPathingSolution * BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template BSFixedString const & BGSPackageDataTypeCheck<BGSPackageDataInt, BGSPackageDataInt>::GetTypeName() const;
template BSSimpleList<Setting *> * SettingCollectionList<Setting>::Head();
template void SettingT<GameSettingCollection>::InitCollection();
template void SettingT<INISettingCollection>::InitCollection();
template bool BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSPathingNode, BSTArrayHeapAllocator>::Insert(unsigned int, BSPathingNode const &);
template bool BSTArray<BSPathingNode, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template bool BSSimpleList<Setting *>::IsEmpty() const;
template void BSAutoLockDefaultPolicy<BSSpinLock>::Lock(BSSpinLock &);
template void BSAutoLockReadLockPolicy<BSReadWriteLock>::Lock(BSReadWriteLock &);
template BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node * BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NewNode();
template BSSimpleList<Setting *> * SettingCollectionList<Setting>::Next(BSSimpleList<Setting *> *);
template bool SettingCollection<Setting>::Open(bool);
template char const * BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const * BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template unsigned int BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::QAllocSize() const;
template GameSettingCollection & SettingT<GameSettingCollection>::QCollection();
template INISettingCollection & SettingT<INISettingCollection>::QCollection();
template struct Emit<const BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> & (BSPathingRequest::*)() const, &BSPathingRequest::QDefaultParameters>;
template bool BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template BSPathing & BSTSingletonExplicit<BSPathing>::QInstance();
template BGSRangeFormationsSingleton & BSTSingletonSDM<BGSRangeFormationsSingleton, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template MenuTopicManager & BSTSingletonSDM<MenuTopicManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template PlayerCamera & BSTSingletonSDM<PlayerCamera, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BGSRangeFormationsSingleton & BSTSingletonSDMBase<BSTSDMTraits<BGSRangeFormationsSingleton, BSTSingletonSDMOpStaticBuffer<BGSRangeFormationsSingleton>>>::QInstance();
template MenuTopicManager & BSTSingletonSDMBase<BSTSDMTraits<MenuTopicManager, BSTSingletonSDMOpStaticBuffer<MenuTopicManager>>>::QInstance();
template PlayerCamera & BSTSingletonSDMBase<BSTSDMTraits<PlayerCamera, BSTSingletonSDMOpStaticBuffer<PlayerCamera>>>::QInstance();
template BGSRangeFormationsSingleton *& BSTSingletonSDMBase<BSTSDMTraits<BGSRangeFormationsSingleton, BSTSingletonSDMOpStaticBuffer<BGSRangeFormationsSingleton>>>::QInstancePtr();
template MenuTopicManager *& BSTSingletonSDMBase<BSTSDMTraits<MenuTopicManager, BSTSingletonSDMOpStaticBuffer<MenuTopicManager>>>::QInstancePtr();
template PlayerCamera *& BSTSingletonSDMBase<BSTSDMTraits<PlayerCamera, BSTSingletonSDMOpStaticBuffer<PlayerCamera>>>::QInstancePtr();
template BGSPackageDataTypeCheck<BGSPackageDataInt, BGSPackageDataInt> const * BGSPackageDataTypeCheck<BGSPackageDataInt, BGSPackageDataInt>::QInstanceS();
template BSFixedString const & SettingCollectionMap<Setting>::Entry::QKey() const;
template BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node * BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node::QLeftEntryNode(unsigned int) const;
template struct Emit<const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & (MovementMessageNewPath::*)() const, &MovementMessageNewPath::QPath>;
template BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node * BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node::QRightEntryNode(unsigned int) const;
template BSFixedString const & BGSTypedItem<BGSProcedureRangeExecState, IProcedureTreeExecState>::QType() const;
template Setting * SettingCollectionMap<Setting>::Entry::QValue() const;
template BSPathing *& BSTSingletonExplicit<BSPathing>::QinstancePtr();
template bool SettingCollection<Setting>::ReadSettings();
template bool SettingCollectionList<Setting>::ReadSettings();
template bool SettingCollectionMap<Setting>::ReadSettings();
template bool SettingCollection<Setting>::ReadSettingsFromProfile();
template void BSTEventSource<MovementMessageUpdateRequestImmediate>::RegisterSink(BSTEventSink<MovementMessageUpdateRequestImmediate> *);
template void BSTSmartPointerIntrusiveRefCount<BSNavmesh>::Release(BSNavmesh *);
template void BSTSmartPointerIntrusiveRefCount<IMovementParameters>::Release(IMovementParameters *);
template void BSTSmartPointerIntrusiveRefCount<MovementParameters>::Release(MovementParameters *);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, Setting *, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>>>::Remove(BSFixedString const &);
template void BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template bool BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::RemoveImpl(BSFixedString const &);
template bool BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node::SetFromAccum(unsigned int, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::EntryAccum const &);
template bool BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void SettingCollectionMap<Setting>::Entry::SetValue(Setting *);
template void BSAutoLockDefaultPolicy<BSSpinLock>::Unlock(BSSpinLock &);
template void BSAutoLockReadLockPolicy<BSReadWriteLock>::Unlock(BSReadWriteLock &);
template void BSTEventSource<MovementMessageUpdateRequestImmediate>::UnregisterSink(BSTEventSink<MovementMessageUpdateRequestImmediate> *);
template struct Emit<bool (*)(BSPathingStreamWrite &, float), &BSPathingStream::Trait<float>::Write>;
template struct Emit<bool (*)(BSPathingStreamWrite &, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &), &BSPathingStream::Trait<BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> >::Write>;
template bool BSPathingStream::Trait<BSPathingLocation>::Write(BSPathingStreamWrite &, BSPathingLocation const &);
template bool SettingCollection<Setting>::WriteSettings();
template bool SettingCollectionList<Setting>::WriteSettings();
template bool SettingCollectionMap<Setting>::WriteSettings();
template BSTArrayIterator<BSNavmeshWaypoint> BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSProcedureRangeExecState::WaypointRecord> BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BGSProcedureRangeExecState::WaypointRecord> BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::begin() const;
template BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTArrayIterator<BSNavmeshWaypoint> BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BGSProcedureRangeExecState::WaypointRecord> BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BGSProcedureRangeExecState::WaypointRecord> BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::end() const;
template BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::end() const;
template hkMemoryRouter * hkThreadLocalData<hkMemoryRouter *>::getData() const;
template hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant> hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>::invalid();
template hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>::invalid();
template unsigned short hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>::valueUnchecked() const;
template unsigned int hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>::valueUnchecked() const;

#ifdef BETAVERSION
template bool BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::CopyTo<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>(BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator> &) const;
template BSNavmeshRender & BSTSingletonSDM<BSNavmeshRender, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSNavmeshRender & BSTSingletonSDMBase<BSTSDMTraits<BSNavmeshRender, BSTSingletonSDMOpStaticBuffer<BSNavmeshRender>>>::QInstance();
template BSNavmeshRender *& BSTSingletonSDMBase<BSTSDMTraits<BSNavmeshRender, BSTSingletonSDMOpStaticBuffer<BSNavmeshRender>>>::QInstancePtr();
template struct Emit<const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & (MovementMessagePathEvent::*)() const, &MovementMessagePathEvent::QRequest>;
template void NiTFlags<unsigned __int64, NiAVObject>::SetBit(bool, unsigned __int64);
#endif
