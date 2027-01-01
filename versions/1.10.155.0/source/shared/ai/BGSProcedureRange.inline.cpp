// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureRange.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) AITimeStamp;
struct __declspec(dllexport) BSFastNavmeshEdgeHandle;
struct __declspec(dllexport) BSFastNavmeshEdgeLocation;
struct __declspec(dllexport) BSFastNavmeshTriHandle;
struct __declspec(dllexport) BSTObjectArenaHeapAlloc;
struct __declspec(dllexport) BSTObjectArenaScrapAlloc;
class __declspec(dllexport) NiBound;
class __declspec(dllexport) NiMatrix3;
class __declspec(dllexport) NiPoint2;
class __declspec(dllexport) NiTransform;
class __declspec(dllexport) Setting;
class __declspec(dllexport) hkBaseObject;
class __declspec(dllexport) hkBool;
class __declspec(dllexport) hkSimdFloat32;
class __declspec(dllexport) hknpCollisionQueryCollector;
namespace DirectX { struct __declspec(dllexport) XMVECTORI32; }
class __declspec(dllexport) NiPoint3;
class __declspec(dllexport) NiPoint3A;
class __declspec(dllexport) MovementParameters;
class __declspec(dllexport) TESForm;
class __declspec(dllexport) ActorState;
class __declspec(dllexport) BSTimer;
class __declspec(dllexport) BSPathingLocation;
class __declspec(dllexport) Main;
class __declspec(dllexport) ExtraDataList;
class __declspec(dllexport) BGSLoadGameBuffer;
class __declspec(dllexport) BSSpinLock;
class __declspec(dllexport) BSTArrayHeapAllocator;
class __declspec(dllexport) TESRace;
class __declspec(dllexport) MenuTopicManager;
class __declspec(dllexport) BSPathingRequest;
class __declspec(dllexport) PlayerCamera;
class __declspec(dllexport) BSPathingGoal;
class __declspec(dllexport) BSPathingStart;
class __declspec(dllexport) BGSProcessContext;
class __declspec(dllexport) BGSProcessParams;
class __declspec(dllexport) BSPathingActorAttributes;
class __declspec(dllexport) BGSSaveGameBuffer;
class __declspec(dllexport) BSPathingSearchParameters;
class __declspec(dllexport) hkVector4fComparison;
class __declspec(dllexport) hkMemoryRouter;
class __declspec(dllexport) hkReferencedObject;
#ifdef BETAVERSION
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) MemoryManager;
class __declspec(dllexport) NiColorA;
#endif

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
#include "bscore/bstimer.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsingleton.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshtriangle.h"
#include "bspathfinding/bsnavmeshvertex.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathingactorattributes.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingnode.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsearchparameters.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathingstart.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bspathfinding/bspathmanager.h"
#include "bspathfinding/imovementparameters.h"
#include "bspathfinding/movementmessagenewpath.h"
#include "bspathfinding/movementparameters.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actorstate.h"
#include "game/ai/aitimer.h"
#include "game/ai/camera/playercamera.h"
#include "game/dialogue/menutopic.h"
#include "game/misc/main.h"
#include "game/misc/scenegraph.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkbaseobject.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/thread/thread/hkthreadlocaldata.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterialid.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/tesrace.h"
#ifdef BETAVERSION
#include "bscore/memorymanager.h"
#include "bspathfinding/bsnavmeshrender.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<MovementParameters, BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>::operator!=<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> const &) const;
template void BSClamp<float>(float &, float, float);
template float BSLimit<float>(float, float, float);
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ClearNode<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node **, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ConditionalRemoveAtImpl<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor>(BSFixedString const &, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor &);
template void BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<MovementMessageUpdateRequestImmediate> *const &>(unsigned int, unsigned int, BSTEventSink<MovementMessageUpdateRequestImmediate> *const &);
template void BSTArray<BSPathingNode, BSTArrayHeapAllocator>::ConstructItems<BSPathingNode const &>(unsigned int, unsigned int, BSPathingNode const &);
template unsigned int Find<BSTEventSink<MovementMessageUpdateRequestImmediate> *, ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTEventSink<MovementMessageUpdateRequestImmediate> *>, BSTArrayHeapAllocator, BSTEventSink<MovementMessageUpdateRequestImmediate> *>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator> const &, BSTEventSink<MovementMessageUpdateRequestImmediate> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTEventSink<MovementMessageUpdateRequestImmediate> *> const &);
template unsigned int Find<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator, BSTEventSink<MovementMessageUpdateRequestImmediate> *>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator> const &, BSTEventSink<MovementMessageUpdateRequestImmediate> *const &);
template bool BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::InsertEntry<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *&, BSFixedString const &, Setting *const &, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::InsertEntryAtRoot<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor>(BSFixedString const &, Setting *const &, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTEventSink<MovementMessageUpdateRequestImmediate> *>, BSTArrayHeapAllocator, BSTEventSink<MovementMessageUpdateRequestImmediate> *>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator> const &, BSTEventSink<MovementMessageUpdateRequestImmediate> *const &, ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTEventSink<MovementMessageUpdateRequestImmediate> *> const &);
template bool IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator, BSTEventSink<MovementMessageUpdateRequestImmediate> *>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator> const &, BSTEventSink<MovementMessageUpdateRequestImmediate> *const &);
template bool BSPathingStreamRead::Read<float>(float &);
template bool BSPathingStreamRead::Read<BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>>(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &);
template bool BSPathingStreamRead::Read<BSPathingLocation>(BSPathingLocation &);
template bool BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::RemoveEntry<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *&, BSFixedString const &, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor &);
template bool BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::RemoveEntry<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *, unsigned int &, BSFixedString const &, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor &);
template void BGSSaveGameBuffer::SaveSimpleData<int>(int);
template bool BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Search<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ExtractValueFunctor>(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node const *, BSFixedString const &, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ExtractValueFunctor &);
template bool BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::SearchAtRoot<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ExtractValueFunctor>(BSFixedString const &, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ExtractValueFunctor &) const;
template bool BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::SetAtImpl<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor>(BSFixedString const &, Setting *const &, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor &);
template bool BSPathingStreamWrite::Write<float>(float const &);
template bool BSPathingStreamWrite::Write<BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>>(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> const &);
template bool BSPathingStreamWrite::Write<BSPathingLocation>(BSPathingLocation const &);
template bool hkAtomic::compareAndSwap<unsigned int>(unsigned int volatile *, unsigned int const &, unsigned int const &);
template hkSimdFloat32 const hkSimdFloat32::getConstant<34>();
template hkVector4ComparisonMask::Mask hkVector4fComparison::getMask<7>() const;
template BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy>::BSAutoLock(BSReadWriteLock &);
template BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy>::BSAutoLock(BSSpinLock &);
template BSAutoLockDefaultPolicy<BSSpinLock>::BSAutoLockDefaultPolicy();
template BSAutoLockReadLockPolicy<BSReadWriteLock>::BSAutoLockReadLockPolicy();
template BSSimpleList<Setting *>::BSSimpleList(Setting *const &);
template BSSimpleList<Setting *>::BSSimpleList();
template BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::BSTArrayAllocatorFunctor(BSTArrayHeapAllocator *);
template BSTArrayConstIterator<BSNavmeshWaypoint>::BSTArrayConstIterator(BSNavmeshWaypoint const *);
template BSTArrayIterator<BSNavmeshWaypoint>::BSTArrayIterator(BSNavmeshWaypoint *);
template BSTBTree<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::BSTBTree<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>(unsigned int);
template BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, Setting *, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>>>::BSTHashMapBase<BSTHashMapTraits<BSFixedString, Setting *, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>>>(unsigned int);
template BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSActorPathingMessageQueue *);
template BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<MovementParameters, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MovementParameters *);
template NiPointer<NiNode>::NiPointer();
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
template BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> *, BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy>::~BSAutoLock();
template BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy>::~BSAutoLock();
template BSAutoLockDefaultPolicy<BSSpinLock>::~BSAutoLockDefaultPolicy();
template BSAutoLockReadLockPolicy<BSReadWriteLock>::~BSAutoLockReadLockPolicy();
template BSSimpleList<Setting *>::~BSSimpleList();
template BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::~BSTArrayAllocatorFunctor();
template BSTArrayConstIterator<BSNavmeshWaypoint>::~BSTArrayConstIterator();
template BSTArrayIterator<BSNavmeshWaypoint>::~BSTArrayIterator();
template BSTBTree<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::~BSTBTree<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>();
template BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::~BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>();
template BSTEventSink<MovementMessageUpdateRequestImmediate>::~BSTEventSink();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, Setting *, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>>>::~BSTHashMapBase<BSTHashMapTraits<BSFixedString, Setting *, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>>>();
template BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<MovementParameters, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template NiPointer<NiAVObject>::~NiPointer();
template NiPointer<NiNode>::~NiPointer();
template SettingCollection<Setting>::~SettingCollection();
template SettingCollectionList<Setting>::~SettingCollectionList();
template SettingCollectionMap<Setting>::~SettingCollectionMap();
template SettingT<GameSettingCollection>::~SettingT();
template SettingT<INISettingCollection>::~SettingT();
template SettingCollectionMap<Setting>::Entry::~Entry();
template BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::EntryAccum::~EntryAccum();
template BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>::operator=(BSPathingSolution *);
template BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<MovementParameters, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<MovementParameters, BSTSmartPointerIntrusiveRefCount>::operator=(MovementParameters *);
template BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor> const & BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor>::operator=(Setting *const &);
template hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant> & hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>::operator=(hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>);
template hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> & hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>::operator=(hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>);
template void hkPadSpu<unsigned int>::operator=(unsigned int);
template void hkPadSpu<float>::operator=(float);
template void hkPadSpu<unsigned __int64>::operator=(unsigned __int64);
template SettingCollectionMap<Setting>::Entry const & SettingCollectionMap<Setting>::Entry::operator=(SettingCollectionMap<Setting>::Entry const &);
template BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::EntryAccum const & BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::EntryAccum::operator=(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor::operator=(Setting *const &);
template bool BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<BSNavmeshWaypoint>::operator!=(BSTArrayConstIterator<BSNavmeshWaypoint> const &) const;
template bool BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BSTEventSink<MovementMessageUpdateRequestImmediate> *const & BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSNavmeshTriangle const & BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSNavmeshVertex const & BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSPathingNode & BSTArray<BSPathingNode, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiPointer<SceneGraph>::operator SceneGraph *() const;
template bool ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTEventSink<MovementMessageUpdateRequestImmediate> *>::operator()(BSTEventSink<MovementMessageUpdateRequestImmediate> *const &, BSTEventSink<MovementMessageUpdateRequestImmediate> *const &) const;
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ExtractValueFunctor::operator()(Setting *const &);
template BSContainer::ForEachResult BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor::operator()(BSFixedString const &, Setting *const &);
template IMovementParameters * BSTSmartPointerIntrusiveRefCount<IMovementParameters>::Acquire(IMovementParameters *);
template MovementParameters * BSTSmartPointerIntrusiveRefCount<MovementParameters>::Acquire(MovementParameters *);
template unsigned int BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator>::Add(BSTEventSink<MovementMessageUpdateRequestImmediate> *const &);
template void SettingCollectionList<Setting>::Add(Setting *);
template void BSSimpleList<Setting *>::AddHead(Setting *const &, BSSimpleList<Setting *> * (*)(Setting *, void *), void *);
template unsigned int BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::EntryAccum::AdoptNodeEntry(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *, unsigned int);
template bool BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::Allocate(unsigned int, unsigned int) const;
template BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ClearImpl(bool);
template bool SettingCollection<Setting>::Close();
template void BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::Deallocate() const;
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::DeleteNode(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *, bool);
template void BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::End() const;
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, Setting *, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>>>::GetAt(BSFixedString const &, Setting *&) const;
template bool BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::GetAtImpl(BSFixedString const &, Setting *&) const;
template Setting *const & BSSimpleList<Setting *>::GetItem() const;
template BSSimpleList<Setting *> * BSSimpleList<Setting *>::GetNext() const;
template BSPathingRequest * BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template BSPathingSolution * BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template BSSimpleList<Setting *> * SettingCollectionList<Setting>::Head();
template void SettingT<GameSettingCollection>::InitCollection();
template void SettingT<INISettingCollection>::InitCollection();
template bool BSTArray<BSPathingNode, BSTArrayHeapAllocator>::Insert(unsigned int, BSPathingNode const &);
template bool BSTArray<BSPathingNode, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template bool BSSimpleList<Setting *>::IsEmpty() const;
template void BSAutoLockDefaultPolicy<BSSpinLock>::Lock(BSSpinLock &);
template void BSAutoLockReadLockPolicy<BSReadWriteLock>::Lock(BSReadWriteLock &);
template void BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::MoveToNode(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *, unsigned int, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node * BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NewNode();
template BSSimpleList<Setting *> * SettingCollectionList<Setting>::Next(BSSimpleList<Setting *> *);
template bool SettingCollection<Setting>::Open(bool);
template char const * BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> const * BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template GameSettingCollection & SettingT<GameSettingCollection>::QCollection();
template INISettingCollection & SettingT<INISettingCollection>::QCollection();
template struct Emit<const BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> & (BSPathingRequest::*)() const, &BSPathingRequest::QDefaultParameters>;
template bool BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template BSPathing & BSTSingletonExplicit<BSPathing>::QInstance();
template MenuTopicManager & BSTSingletonSDM<MenuTopicManager, BSTSingletonSDMOpStaticBuffer>::QInstance();
template PlayerCamera & BSTSingletonSDM<PlayerCamera, BSTSingletonSDMOpStaticBuffer>::QInstance();
template MenuTopicManager & BSTSingletonSDMBase<BSTSDMTraits<MenuTopicManager, BSTSingletonSDMOpStaticBuffer<MenuTopicManager>>>::QInstance();
template PlayerCamera & BSTSingletonSDMBase<BSTSDMTraits<PlayerCamera, BSTSingletonSDMOpStaticBuffer<PlayerCamera>>>::QInstance();
template MenuTopicManager *& BSTSingletonSDMBase<BSTSDMTraits<MenuTopicManager, BSTSingletonSDMOpStaticBuffer<MenuTopicManager>>>::QInstancePtr();
template PlayerCamera *& BSTSingletonSDMBase<BSTSDMTraits<PlayerCamera, BSTSingletonSDMOpStaticBuffer<PlayerCamera>>>::QInstancePtr();
template BSFixedString const & SettingCollectionMap<Setting>::Entry::QKey() const;
template BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node * BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node::QLeftEntryNode(unsigned int) const;
template struct Emit<const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & (MovementMessageNewPath::*)() const, &MovementMessageNewPath::QPath>;
template BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node * BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node::QRightEntryNode(unsigned int) const;
template Setting * SettingCollectionMap<Setting>::Entry::QValue() const;
template BSPathing *& BSTSingletonExplicit<BSPathing>::QinstancePtr();
template struct Emit<bool (*)(BSPathingStreamRead &, float &), &BSPathingStream::Trait<float>::Read>;
template struct Emit<bool (*)(BSPathingStreamRead &, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &), &BSPathingStream::Trait<BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> >::Read>;
template bool BSPathingStream::Trait<BSPathingLocation>::Read(BSPathingStreamRead &, BSPathingLocation &);
template bool SettingCollection<Setting>::ReadSettings();
template bool SettingCollectionList<Setting>::ReadSettings();
template bool SettingCollectionMap<Setting>::ReadSettings();
template bool SettingCollection<Setting>::ReadSettingsFromProfile();
template bool BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template void BSTEventSource<MovementMessageUpdateRequestImmediate>::RegisterSink(BSTEventSink<MovementMessageUpdateRequestImmediate> *);
template void BSTSmartPointerIntrusiveRefCount<BSNavmesh>::Release(BSNavmesh *);
template void BSTSmartPointerIntrusiveRefCount<IMovementParameters>::Release(IMovementParameters *);
template void BSTSmartPointerIntrusiveRefCount<MovementParameters>::Release(MovementParameters *);
template void NiPointer<NiAVObject>::Release(NiAVObject *);
template void NiPointer<NiNode>::Release(NiNode *);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, Setting *, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>>>::Remove(BSFixedString const &);
template void BSSimpleList<Setting *>::RemoveAll(void (*)(BSSimpleList<Setting *> *, void *), void *);
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::RemoveEntryFromNonLeaf(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *, unsigned int &, unsigned int);
template void BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template bool BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::RemoveImpl(BSFixedString const &);
template void SettingCollectionMap<Setting>::Entry::Set(BSFixedString const &, Setting *);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, Setting *, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>>>::SetAt(BSFixedString const &, Setting *const &);
template bool BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::SetAtImpl(BSFixedString const &, Setting *const &);
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node::SetFromAccum(unsigned int, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node::SetLeftEntryNode(unsigned int, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *);
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node::SetRightEntryNode(unsigned int, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *);
template void SettingCollectionMap<Setting>::Entry::SetValue(Setting *);
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ShiftLeft(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ShiftRight(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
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
template BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTArrayIterator<BSNavmeshWaypoint> BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>::end();
template BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::end() const;
template hkMemoryRouter * hkThreadLocalData<hkMemoryRouter *>::getData() const;
template hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant> hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>::invalid();
template hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>::invalid();
template unsigned short hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>::valueUnchecked() const;
template unsigned int hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>::valueUnchecked() const;

#ifdef BETAVERSION
template NiPointer<NiNode> & NiPointer<NiNode>::operator=(NiNode *);
template NiPointer<NiNode>::operator NiNode *() const;
template NiNode * NiPointer<NiNode>::Acquire(NiNode *);
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::MoveLeft(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *, unsigned int, unsigned int, unsigned int);
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::MoveRight(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *, unsigned int, unsigned int, unsigned int);
template BSNavmeshRender & BSTSingletonSDM<BSNavmeshRender, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSNavmeshRender & BSTSingletonSDMBase<BSTSDMTraits<BSNavmeshRender, BSTSingletonSDMOpStaticBuffer<BSNavmeshRender>>>::QInstance();
template BSNavmeshRender *& BSTSingletonSDMBase<BSTSDMTraits<BSNavmeshRender, BSTSingletonSDMOpStaticBuffer<BSNavmeshRender>>>::QInstancePtr();
template struct Emit<const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & (MovementMessagePathEvent::*)() const, &MovementMessagePathEvent::QRequest>;
template struct Emit<NiPointer<NiNode> & (BSNavmeshRender::*)(), &BSNavmeshRender::QRootDrawNode>;
template void NiTFlags<unsigned __int64, NiAVObject>::SetBit(bool, unsigned __int64);
#endif
