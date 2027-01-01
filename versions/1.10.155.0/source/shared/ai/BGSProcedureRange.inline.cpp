// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureRange.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) AITimeStamp;
struct __declspec(dllexport) BSFastNavmeshEdgeHandle;
struct __declspec(dllexport) BSFastNavmeshEdgeLocation;
struct __declspec(dllexport) BSFastNavmeshTriHandle;
class __declspec(dllexport) BSNavmeshRaycast;
struct __declspec(dllexport) BSTObjectArenaHeapAlloc;
struct __declspec(dllexport) BSTObjectArenaScrapAlloc;
class __declspec(dllexport) CFilter;
class __declspec(dllexport) FindMatchingEdgeFunctorUseHandles;
class __declspec(dllexport) IMovementParameters;
class __declspec(dllexport) MovementParameters;
class __declspec(dllexport) NiBound;
class __declspec(dllexport) NiMatrix3;
class __declspec(dllexport) NiPoint2;
class __declspec(dllexport) NiTransform;
class __declspec(dllexport) NullEdgeTraversalFunctor;
class __declspec(dllexport) RangeFollowerInfo;
class __declspec(dllexport) Setting;
class __declspec(dllexport) hkBaseObject;
class __declspec(dllexport) hkBool;
class __declspec(dllexport) hkSimdFloat32;
class __declspec(dllexport) hkVector4f;
struct __declspec(dllexport) hknpBodyId;
struct __declspec(dllexport) hknpCollisionQuery;
class __declspec(dllexport) hknpCollisionQueryCollector;
struct __declspec(dllexport) hknpCollisionResult;
struct __declspec(dllexport) hknpMaterialId;
struct __declspec(dllexport) hknpQueryFilterData;
struct __declspec(dllexport) hknpRayCastQuery;
class __declspec(dllexport) hknpClosestHitCollector;
struct __declspec(dllexport) BSNavmeshWaypoint;
class __declspec(dllexport) NiPoint3;
class __declspec(dllexport) BGSProcedureRangeExecState;
class __declspec(dllexport) BSPathingSearchParameters;
class __declspec(dllexport) NiPoint3A;
class __declspec(dllexport) BGSProcedureRange;
class __declspec(dllexport) BSSceneGraph;
class __declspec(dllexport) BSNavmesh;
class __declspec(dllexport) TESForm;
class __declspec(dllexport) BSPathingRequest;
class __declspec(dllexport) BSPathingSolution;
class __declspec(dllexport) Actor;
class __declspec(dllexport) BSPathingNode;
struct __declspec(dllexport) IMovementState;
class __declspec(dllexport) ActorState;
class __declspec(dllexport) BSTimer;
class __declspec(dllexport) BSPathingLocation;
struct __declspec(dllexport) BSNavmeshTriangle;
class __declspec(dllexport) Main;
class __declspec(dllexport) ExtraDataList;
class __declspec(dllexport) BGSLoadGameBuffer;
class __declspec(dllexport) BSSpinLock;
class __declspec(dllexport) BSTArrayHeapAllocator;
class __declspec(dllexport) TESRace;
class __declspec(dllexport) MenuTopicManager;
class __declspec(dllexport) PlayerCamera;
class __declspec(dllexport) BSPathingGoal;
class __declspec(dllexport) BSPathingStart;
class __declspec(dllexport) BSNavmeshInfo;
class __declspec(dllexport) BGSProcessContext;
class __declspec(dllexport) BGSProcessParams;
class __declspec(dllexport) BSPathingActorAttributes;
class __declspec(dllexport) BGSSaveGameBuffer;
class __declspec(dllexport) bhkPickData;
class __declspec(dllexport) hkVector4fComparison;
class __declspec(dllexport) hkMemoryRouter;
class __declspec(dllexport) hkReferencedObject;
struct __declspec(dllexport) hkcdRay;
#ifdef BETAVERSION
class __declspec(dllexport) NiUpdateData;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) MemoryManager;
class __declspec(dllexport) BGSProcedureTreeDebugInfoContext;
class __declspec(dllexport) BSGeometryConstructor;
class __declspec(dllexport) NiColorA;
#endif

#include <xmmintrin.h>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bscrc32.h"
#include "bscore/bsrandom.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bssimplelist.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bstbtree.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bsthashmaputils.h"
#include "bscore/bstimer.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorymanager.h"
#include "bscore/newoverloads.h"
#include "bshavok/bhkcollisionfilter.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhkworld.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsscenegraph.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bsnavmeshraycast.h"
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
#include "bspathfinding/imovementstate.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementmessagenewpath.h"
#include "bspathfinding/movementparameters.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actorstate.h"
#include "game/ai/aiprocess.h"
#include "game/ai/aitimer.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/playercharacter.h"
#include "game/dialogue/menutopic.h"
#include "game/misc/main.h"
#include "game/misc/scenegraph.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkbaseobject.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/thread/atomic/hkatomicprimitives_win32.inl"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/thread/thread/hkthreadlocaldata.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/geometry/internal/types/hkcdray.h"
#include "havok/source/physics/physics/collide/filter/hknpcollisionfilter.h"
#include "havok/source/physics/physics/collide/query/collector/hknpclosesthitcollector.h"
#include "havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionresult.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterialid.h"
#include "havok/source/physics/physics/hknptypes.h"
#include "shared/ai/bgsnamedpackagedata.h"
#include "shared/ai/bgspackagedata.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsprocedurerange.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/handletypes.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/bsgeometryconstructor.h"
#include "bspathfinding/bsnavmeshrender.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#endif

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

// A constructor that is a template, used for an object of the same type, cannot be named in an explicit instantiation.
template <class Object>
Object EmitCopy(const Object &aOther) {
    return aOther;
}

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> EmitCopy<BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>>(const BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> &);
template BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<MovementParameters, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const & BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>::operator=<Actor>(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template bool BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator!=<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template BGSPackageDataInt * BSBetaDyncast<BGSPackageDataInt *, IPackageData *>(IPackageData *);
template void BSClamp<float>(float &, float, float);
template float BSLimit<float>(float, float, float);
template unsigned int BSCRC32::CRC<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, unsigned int);
template unsigned int BSCRC32::CRC<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, unsigned int, BSIntToType<4>);
template void BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *>>>::ClearEach<BSContainer::HashMapDeleter<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *>>(BSContainer::HashMapDeleter<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *> &, bool);
template void BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *>>>::ClearEach<BSContainer::HashMapDeleter<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *>>(BSContainer::HashMapDeleter<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *> &, bool);
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearEachImpl<BSContainer::HashMapDeleter<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *>>(BSContainer::HashMapDeleter<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *> &, bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearEachImpl<BSContainer::HashMapDeleter<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *>>(BSContainer::HashMapDeleter<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *> &, bool);
template void BSContainer::ClearHashMap<BSTHashMapTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *>>>(BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *>>> &, bool);
template void BSContainer::ClearHashMap<BSTHashMapTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *>>>(BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *>>> &, bool);
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ClearNode<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node **, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template bool BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ConditionalRemoveAtImpl<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor>(BSFixedString const &, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor &);
template void BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<MovementMessageUpdateRequestImmediate> *const &>(unsigned int, unsigned int, BSTEventSink<MovementMessageUpdateRequestImmediate> *const &);
template void BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::ConstructItems<BGSProcedureRangeExecState::WaypointRecord const &>(unsigned int, unsigned int, BGSProcedureRangeExecState::WaypointRecord const &);
template void BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::ConstructItems<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &>(unsigned int, unsigned int, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template void BSTArray<BSPathingNode, BSTArrayHeapAllocator>::ConstructItems<BSPathingNode const &>(unsigned int, unsigned int, BSPathingNode const &);
template unsigned int Find<BSTEventSink<MovementMessageUpdateRequestImmediate> *, ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTEventSink<MovementMessageUpdateRequestImmediate> *>, BSTArrayHeapAllocator, BSTEventSink<MovementMessageUpdateRequestImmediate> *>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator> const &, BSTEventSink<MovementMessageUpdateRequestImmediate> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTEventSink<MovementMessageUpdateRequestImmediate> *> const &);
template unsigned int Find<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator, BSTEventSink<MovementMessageUpdateRequestImmediate> *>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator> const &, BSTEventSink<MovementMessageUpdateRequestImmediate> *const &);
template unsigned int Find<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ArrayEqualFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>(BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, unsigned int, ArrayEqualFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<RangeFollowerInfo *>(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, RangeFollowerInfo *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<RangeLeaderInfo *>(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, RangeLeaderInfo *&) const;
template int BGSProcedureBase::GetParam<BGSPackageDataInt, int>(BGSProcessContext &, unsigned int, int) const;
template bool BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::InsertEntry<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *&, BSFixedString const &, Setting *const &, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::InsertEntryAtRoot<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor>(BSFixedString const &, Setting *const &, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTEventSink<MovementMessageUpdateRequestImmediate> *>, BSTArrayHeapAllocator, BSTEventSink<MovementMessageUpdateRequestImmediate> *>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator> const &, BSTEventSink<MovementMessageUpdateRequestImmediate> *const &, ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTEventSink<MovementMessageUpdateRequestImmediate> *> const &);
template bool IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator, BSTEventSink<MovementMessageUpdateRequestImmediate> *>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator> const &, BSTEventSink<MovementMessageUpdateRequestImmediate> *const &);
template bool IsInArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ArrayEqualFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>(BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, ArrayEqualFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> const &);
template bool IsInArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>(BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template void BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<BSContainer::HashMapDeleter<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *>>(BSContainer::HashMapDeleter<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *> &, bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<BSContainer::HashMapDeleter<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *>>(BSContainer::HashMapDeleter<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *> &, bool);
template bool BGSLoadGameBuffer::LoadFormID<Actor>(Actor *&);
template bool BGSLoadGameBuffer::LoadFormID<Actor, BSUntypedPointerHandle<21, 5>>(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> &);
template bool BSPathingStreamRead::Read<float>(float &);
template bool BSPathingStreamRead::Read<BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>>(BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount> &);
template bool BSPathingStreamRead::Read<BSPathingLocation>(BSPathingLocation &);
template bool BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::RemoveEntry<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *&, BSFixedString const &, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor &);
template bool BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::RemoveEntry<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *, unsigned int &, BSFixedString const &, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor &);
template void BGSSaveGameBuffer::SaveFormID<Actor, BSUntypedPointerHandle<21, 5>>(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, unsigned int);
template void BGSSaveGameBuffer::SaveSimpleData<int>(int);
template bool BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Search<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ExtractValueFunctor>(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node const *, BSFixedString const &, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ExtractValueFunctor &);
template bool BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::SearchAtRoot<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ExtractValueFunctor>(BSFixedString const &, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ExtractValueFunctor &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, RangeFollowerInfo *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, RangeLeaderInfo *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::SetAtImpl<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor>(BSFixedString const &, Setting *const &, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, RangeFollowerInfo *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, RangeLeaderInfo *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSPathingStreamWrite::Write<float>(float const &);
template bool BSPathingStreamWrite::Write<BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>>(BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSPathingStreamWrite::Write<BSPathingLocation>(BSPathingLocation const &);
template bool hkAtomic::compareAndSwap<unsigned int>(unsigned int volatile *, unsigned int const &, unsigned int const &);
template hkSimdFloat32 const hkSimdFloat32::getConstant<34>();
template hkVector4ComparisonMask::Mask hkVector4fComparison::getMask<7>() const;
template void hkVector4f::setReciprocal<(hkMathAccuracyMode)1, (hkMathDivByZeroMode)3>(hkVector4f const &);
template HandleDetail::AsKeyStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *>::AsKeyStorage(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *const &);
template HandleDetail::AsKeyStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *>::AsKeyStorage(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *const &);
template AutoRegisterCreator<BGSProcedureRange, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRange, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BGSPackageDataTypeCheck<BGSPackageDataInt, BGSPackageDataInt>::BGSPackageDataTypeCheck();
template BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>::BGSProcedureTyped();
template BGSTypedItem<BGSProcedureRangeExecState, IProcedureTreeExecState>::BGSTypedItem();
template BSAutoLock<BSReadWriteLock, ::BSAutoLockReadLockPolicy>::BSAutoLock(BSReadWriteLock &);
template BSAutoLock<BSSpinLock, ::BSAutoLockDefaultPolicy>::BSAutoLock(BSSpinLock &);
template BSAutoLockDefaultPolicy<BSSpinLock>::BSAutoLockDefaultPolicy();
template BSAutoLockReadLockPolicy<BSReadWriteLock>::BSAutoLockReadLockPolicy();
template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>::BSPointerHandle(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>::BSPointerHandle(BSUntypedPointerHandle<21, 5> const &);
template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>::BSPointerHandle();
template BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager>>::BSPointerHandleSmartPointer(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> &);
template BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager>>::BSPointerHandleSmartPointer(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template BSSimpleList<Setting *>::BSSimpleList(Setting *const &);
template BSSimpleList<Setting *>::BSSimpleList();
template BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::BSTArrayAllocatorFunctor(BSTArrayHeapAllocator *);
template BSTArrayConstIterator<BSNavmeshWaypoint>::BSTArrayConstIterator(BSNavmeshWaypoint const *);
template BSTArrayConstIterator<BGSProcedureRangeExecState::WaypointRecord>::BSTArrayConstIterator(BGSProcedureRangeExecState::WaypointRecord const *);
template BSTArrayConstIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::BSTArrayConstIterator(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const *);
template BSTArrayConstIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::BSTArrayConstIterator(BSTArrayConstIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> const &);
template BSTArrayIterator<BSNavmeshWaypoint>::BSTArrayIterator(BSNavmeshWaypoint *);
template BSTArrayIterator<BGSProcedureRangeExecState::WaypointRecord>::BSTArrayIterator(BGSProcedureRangeExecState::WaypointRecord *);
template BSTArrayIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::BSTArrayIterator(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> *);
template BSTArrayIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::BSTArrayIterator(BSTArrayIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> const &);
template BSTBTree<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::BSTBTree(unsigned int);
template BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::BSTBTreePolicy(unsigned int);
template BSTDerivedCreator<BGSProcedureRange, IProcedure>::BSTDerivedCreator();
template BSTEventSink<MovementMessageUpdateRequestImmediate>::BSTEventSink();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, Setting *, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>>>::BSTHashMapBase(unsigned int);
template BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTScatterTableDefaultKVStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *>::BSTScatterTableDefaultKVStorage(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *const &);
template BSTScatterTableDefaultKVStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *>::BSTScatterTableDefaultKVStorage(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *const &);
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage> *, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *const &);
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage> *, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *const &);
template BSTSmartPointer<BSActorPathingMessageQueue, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSActorPathingMessageQueue *);
template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<MovementParameters, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MovementParameters *);
template NiPointer<Actor>::NiPointer(Actor *);
template NiPointer<Actor>::NiPointer();
template NiPointer<NiNode>::NiPointer();
template NiPointer<TESObjectREFR>::NiPointer(NiPointer<TESObjectREFR> const &);
template NiPointer<TESObjectREFR>::NiPointer(TESObjectREFR *);
template BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor>::PreviousValueInvokedDetect(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor &);
template SettingCollection<Setting>::SettingCollection();
template SettingCollectionList<Setting>::SettingCollectionList();
template SettingCollectionMap<Setting>::SettingCollectionMap(unsigned int);
template SettingT<GameSettingCollection>::SettingT(char const *, unsigned int);
template SettingT<GameSettingCollection>::SettingT(char const *, float);
template SettingT<INISettingCollection>::SettingT(char const *, float);
template SettingT<INISettingCollection>::SettingT(char const *, bool);
template hkFlags<hkcdRayQueryFlags::Enum, unsigned int>::hkFlags(unsigned int);
template hkFlags<hkcdRayQueryFlags::Enum, unsigned int>::hkFlags();
template hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>::hkHandle(int);
template hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>::hkHandle();
template hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>::hkHandle(int);
template hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>::hkHandle();
template hkPadSpu<unsigned int>::hkPadSpu();
template hkPadSpu<float>::hkPadSpu();
template hkPadSpu<hknpCollisionFilter *>::hkPadSpu();
template hkPadSpu<unsigned __int64>::hkPadSpu();
template hkRefPtr<hknpBSWorld const>::hkRefPtr();
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage> const *);
#endif
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage> const *);
#endif
template SettingCollectionMap<Setting>::Entry::Entry(SettingCollectionMap<Setting>::Entry const &);
template SettingCollectionMap<Setting>::Entry::Entry();
template BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::EntryAccum::EntryAccum();
template BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ExtractValueFunctor::ExtractValueFunctor(Setting *&);
template BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> *, BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::Iterator(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage> const *);
#endif
template HandleDetail::AsKeyStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *>::~AsKeyStorage();
template HandleDetail::AsKeyStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *>::~AsKeyStorage();
template AutoRegisterCreator<BGSProcedureRange, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRange, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BGSPackageDataTypeCheck<BGSPackageDataInt, BGSPackageDataInt>::~BGSPackageDataTypeCheck();
template BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>::~BGSProcedureTyped();
template BGSTypedItem<BGSProcedureRangeExecState, IProcedureTreeExecState>::~BGSTypedItem();
template BSAutoLock<BSReadWriteLock, ::BSAutoLockReadLockPolicy>::~BSAutoLock();
template BSAutoLock<BSSpinLock, ::BSAutoLockDefaultPolicy>::~BSAutoLock();
template BSAutoLockDefaultPolicy<BSSpinLock>::~BSAutoLockDefaultPolicy();
template BSAutoLockReadLockPolicy<BSReadWriteLock>::~BSAutoLockReadLockPolicy();
template BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager>>::~BSPointerHandleSmartPointer();
template BSSimpleList<Setting *>::~BSSimpleList();
template BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::~BSTArrayAllocatorFunctor();
template BSTArrayConstIterator<BSNavmeshWaypoint>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BGSProcedureRangeExecState::WaypointRecord>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSNavmeshWaypoint>::~BSTArrayIterator();
template BSTArrayIterator<BGSProcedureRangeExecState::WaypointRecord>::~BSTArrayIterator();
template BSTArrayIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::~BSTArrayIterator();
template BSTBTree<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::~BSTBTree();
template BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::~BSTBTreePolicy();
template BSTDerivedCreator<BGSProcedureRange, IProcedure>::~BSTDerivedCreator();
template BSTEventSink<MovementMessageUpdateRequestImmediate>::~BSTEventSink();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, Setting *, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>>>::~BSTHashMapBase();
template BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTScatterTableDefaultKVStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableDefaultKVStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTSmartPointer<BSActorPathingMessageQueue, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<MovementParameters, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template NiPointer<Actor>::~NiPointer();
template NiPointer<NiAVObject>::~NiPointer();
template NiPointer<NiNode>::~NiPointer();
template SettingCollection<Setting>::~SettingCollection();
template SettingCollectionList<Setting>::~SettingCollectionList();
template SettingCollectionMap<Setting>::~SettingCollectionMap();
template SettingT<GameSettingCollection>::~SettingT();
template SettingT<INISettingCollection>::~SettingT();
template hkRefPtr<hknpBSWorld const>::~hkRefPtr();
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template SettingCollectionMap<Setting>::Entry::~Entry();
template BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::EntryAccum::~EntryAccum();
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::~Iterator();
template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const & BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>::operator=(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template BSTArrayIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> const & BSTArrayIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::operator=(BSTArrayIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> const &);
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage> const & BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>::operator=(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage> const &);
template BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSPathingSolution *);
template BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<MovementParameters, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<MovementParameters, ::BSTSmartPointerIntrusiveRefCount>::operator=(MovementParameters *);
template NiPointer<Actor> & NiPointer<Actor>::operator=(Actor *);
template NiPointer<TESObjectREFR> & NiPointer<TESObjectREFR>::operator=(NiPointer<TESObjectREFR> const &);
template BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor> const & BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor>::operator=(Setting *const &);
template hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant> & hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>::operator=(hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>);
template hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> & hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>::operator=(hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>);
template void hkPadSpu<unsigned int>::operator=(unsigned int);
template void hkPadSpu<float>::operator=(float);
template void hkPadSpu<hknpCollisionFilter *>::operator=(hknpCollisionFilter *);
template void hkPadSpu<unsigned __int64>::operator=(unsigned __int64);
template SettingCollectionMap<Setting>::Entry const & SettingCollectionMap<Setting>::Entry::operator=(SettingCollectionMap<Setting>::Entry const &);
template BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::EntryAccum const & BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::EntryAccum::operator=(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::EntryAccum const &);
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const & BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::operator=(BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const &);
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor::operator=(Setting *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(RangeFollowerInfo *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(RangeLeaderInfo *const &);
template bool BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool NiPointer<Actor>::operator==(Actor *) const;
template bool BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<BSNavmeshWaypoint>::operator!=(BSTArrayConstIterator<BSNavmeshWaypoint> const &) const;
template bool BSTArrayConstIterator<BGSProcedureRangeExecState::WaypointRecord>::operator!=(BSTArrayConstIterator<BGSProcedureRangeExecState::WaypointRecord> const &) const;
template bool BSTArrayConstIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::operator!=(BSTArrayConstIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> const &) const;
template bool NiPointer<Actor>::operator!=(Actor *) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template bool BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BSTEventSink<MovementMessageUpdateRequestImmediate> *const & BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSNavmeshTriangle const & BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSNavmeshVertex const & BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSProcedureRangeExecState::WaypointRecord & BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSProcedureRangeExecState::WaypointRecord const & BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> & BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const & BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSPathingNode & BSTArray<BSPathingNode, BSTArrayHeapAllocator>::operator[](unsigned int);
template struct EmitConversion<NiPointer<Actor>, Actor *>;
template struct EmitConversion<NiPointer<NiCamera>, NiCamera *>;
template struct EmitConversion<NiPointer<PlayerCharacter>, PlayerCharacter *>;
template struct EmitConversion<NiPointer<SceneGraph>, SceneGraph *>;
template BSNavmesh * BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSPathingSolution * BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template MovementParameters * BSTSmartPointer<MovementParameters, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template Actor * NiPointer<Actor>::operator->() const;
template PlayerCharacter * NiPointer<PlayerCharacter>::operator->() const;
template BGSProcedureRangeExecState::WaypointRecord const & BSTArrayConstIterator<BGSProcedureRangeExecState::WaypointRecord>::operator*() const;
template BSNavmeshWaypoint & BSTArrayIterator<BSNavmeshWaypoint>::operator*() const;
template BGSProcedureRangeExecState::WaypointRecord & BSTArrayIterator<BGSProcedureRangeExecState::WaypointRecord>::operator*() const;
template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> & BSTArrayIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::operator*() const;
template BSPathingSolution & BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template Actor & NiPointer<Actor>::operator*() const;
template BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> & BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTArrayConstIterator<BGSProcedureRangeExecState::WaypointRecord> & BSTArrayConstIterator<BGSProcedureRangeExecState::WaypointRecord>::operator++();
template BSTArrayIterator<BSNavmeshWaypoint> & BSTArrayIterator<BSNavmeshWaypoint>::operator++();
template BSTArrayIterator<BGSProcedureRangeExecState::WaypointRecord> & BSTArrayIterator<BGSProcedureRangeExecState::WaypointRecord>::operator++();
template BSTArrayIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> & BSTArrayIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const & BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::operator++();
template bool ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTEventSink<MovementMessageUpdateRequestImmediate> *>::operator()(BSTEventSink<MovementMessageUpdateRequestImmediate> *const &, BSTEventSink<MovementMessageUpdateRequestImmediate> *const &) const;
template bool ArrayEqualFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &) const;
template BSContainer::ForEachResult BSContainer::HashMapDeleter<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *>::operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, RangeFollowerInfo *);
template BSContainer::ForEachResult BSContainer::HashMapDeleter<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *>::operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, RangeLeaderInfo *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, RangeFollowerInfo *const &) const;
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ExtractValueFunctor::operator()(Setting *const &);
template BSContainer::ForEachResult BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor::operator()(BSFixedString const &, Setting *const &);
template IMovementParameters * BSTSmartPointerIntrusiveRefCount<IMovementParameters>::Acquire(IMovementParameters *);
template MovementParameters * BSTSmartPointerIntrusiveRefCount<MovementParameters>::Acquire(MovementParameters *);
template Actor * NiPointer<Actor>::Acquire(Actor *);
template unsigned int BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator>::Add(BSTEventSink<MovementMessageUpdateRequestImmediate> *const &);
template unsigned int BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::Add(BGSProcedureRangeExecState::WaypointRecord const &);
template unsigned int BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::Add(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template void SettingCollectionList<Setting>::Add(Setting *);
template void BSSimpleList<Setting *>::AddHead(Setting *const &, BSSimpleList<Setting *> * (*)(Setting *, void *), void *);
template unsigned int BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::EntryAccum::AdoptNodeEntry(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *, unsigned int);
template bool BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::Allocate(unsigned int, unsigned int) const;
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template struct Emit<unsigned int (*)(volatile unsigned int &), &BSAtomicDecrement>;
template struct Emit<unsigned int (*)(volatile unsigned int &), &BSAtomicIncrement>;
template struct Emit<int (*)(int, int), &BSMIN>;
template struct Emit<unsigned int (*)(unsigned int, unsigned int), &BSMIN>;
template struct Emit<int (*)(void *, unsigned __int64, const void *, unsigned __int64), &BSmemmove>;
template struct Emit<int (*)(const char *, const char *), &BSstricmp>;
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *>>>::Begin() const;
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *>>>::Begin();
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *>>>::Begin() const;
template BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl();
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template void BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ClearImpl(bool);
template bool SettingCollection<Setting>::Close();
template void BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage> *, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, RangeFollowerInfo *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage> *, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, RangeLeaderInfo *const &);
template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(Actor *);
template void BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::Deallocate() const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::DeleteNode(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *, bool);
template void BSTDerivedCreator<BGSProcedureRange, IProcedure>::Destroy(IProcedure const *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *>>>::End() const;
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *>>>::End();
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *>>>::End() const;
template BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl();
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template void BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *>>>::GetAt(BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> &, RangeFollowerInfo *&) const;
template bool BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *>>>::GetAt(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, RangeFollowerInfo *&) const;
template void BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *>>>::GetAt(BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> &, RangeLeaderInfo *&) const;
template bool BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *>>>::GetAt(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, RangeLeaderInfo *&) const;
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, Setting *, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>>>::GetAt(BSFixedString const &, Setting *&) const;
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &) const;
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &) const;
template bool BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::GetAtImpl(BSFixedString const &, Setting *&) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> &, RangeFollowerInfo *&) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, RangeFollowerInfo *&) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> &, RangeLeaderInfo *&) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, RangeLeaderInfo *&) const;
template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> BSPointerHandleManagerInterface<Actor, HandleManager>::GetCurrentHandle(Actor const *);
template BSFixedString const & BGSPackageDataTypeCheck<BGSPackageDataInt, BGSPackageDataInt>::GetDefaultTypeName() const;
template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(Actor *);
template unsigned int BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>);
template Setting *const & BSSimpleList<Setting *>::GetItem() const;
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage> *);
template BSSimpleList<Setting *> * BSSimpleList<Setting *>::GetNext() const;
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage> const *);
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage> const *);
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>::GetParamRequired(unsigned int) const;
template BSPathingRequest * BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template BSPathingSolution * BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template struct Emit<IMovementParameters * (*)(const BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> &), &GetPtr>;
template bool BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> &, NiPointer<Actor> &);
template bool BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, NiPointer<Actor> &);
template BSFixedString const & BGSPackageDataTypeCheck<BGSPackageDataInt, BGSPackageDataInt>::GetTypeName() const;
template struct Emit<bool (TESObjectREFR::*)() const, &TESObjectREFR::HasInteraction>;
template unsigned int BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::Hash(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &) const;
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template BSSimpleList<Setting *> * SettingCollectionList<Setting>::Head();
template void SettingT<GameSettingCollection>::InitCollection();
template void SettingT<INISettingCollection>::InitCollection();
template bool BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTArray<BSPathingNode, BSTArrayHeapAllocator>::Insert(unsigned int, BSPathingNode const &);
template bool BSTArray<BSPathingNode, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template bool BSSimpleList<Setting *>::IsEmpty() const;
template void BSAutoLockDefaultPolicy<BSSpinLock>::Lock(BSSpinLock &);
template void BSAutoLockReadLockPolicy<BSReadWriteLock>::Lock(BSReadWriteLock &);
template void BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::MoveToNode(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *, unsigned int, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template struct Emit<hkVector4f & (*)(hkVector4f &, const NiPoint3 &), &NI2HK>;
template struct Emit<float (*)(float), &NI2HK>;
template BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node * BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NewNode();
template BSSimpleList<Setting *> * SettingCollectionList<Setting>::Next(BSSimpleList<Setting *> *);
template bool SettingCollection<Setting>::Open(bool);
template char const * BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const * BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template unsigned int BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::QAllocSize() const;
template GameSettingCollection & SettingT<GameSettingCollection>::QCollection();
template INISettingCollection & SettingT<INISettingCollection>::QCollection();
template int BGSPackageDataBasicTemplate<IPackageData, int, kPackageDataIntTypeName, &iPackageDataIntDefault>::QData() const;
template struct Emit<const BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> & (BSPathingRequest::*)() const, &BSPathingRequest::QDefaultParameters>;
template bool BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template char const * BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>::QExpectedParamName(unsigned int) const;
template IPackageDataTypeCheck const & BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>::QExpectedParamType(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>::QExpectedParamTypeName(unsigned int) const;
template struct Emit<const ExtraDataList & (TESObjectREFR::*)() const, &TESObjectREFR::QExtra>;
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
template struct Emit<bool (TESObjectREFR::*)() const, &TESObjectREFR::QIsPlayer>;
template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> HandleDetail::AsKeyStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *>::QKey() const;
template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> HandleDetail::AsKeyStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *>::QKey() const;
template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSFixedString const & SettingCollectionMap<Setting>::Entry::QKey() const;
template BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node * BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node::QLeftEntryNode(unsigned int) const;
template struct Emit<const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & (MovementMessageNewPath::*)() const, &MovementMessageNewPath::QPath>;
template BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node * BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node::QRightEntryNode(unsigned int) const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *>>>::QSize() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *>>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>::QType() const;
template BSFixedString const & BGSTypedItem<BGSProcedureRangeExecState, IProcedureTreeExecState>::QType() const;
template BSFixedString const & BGSPackageDataBasicTemplate<IPackageData, int, kPackageDataIntTypeName, &iPackageDataIntDefault>::QTypeS();
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>::QTypeS();
template RangeFollowerInfo *const & HandleDetail::AsKeyStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *>::QValue() const;
template RangeLeaderInfo *const & HandleDetail::AsKeyStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *>::QValue() const;
template RangeFollowerInfo *const & BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template RangeLeaderInfo *const & BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template Setting * SettingCollectionMap<Setting>::Entry::QValue() const;
template struct Emit<BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator> & (BSNavmesh::*)(), &BSNavmesh::QWaypoints>;
template BSPathing *& BSTSingletonExplicit<BSPathing>::QinstancePtr();
template struct Emit<float (*)(), &RandomFloatTwoPi>;
template struct Emit<bool (*)(BSPathingStreamRead &, float &), &BSPathingStream::Trait<float>::Read>;
template struct Emit<bool (*)(BSPathingStreamRead &, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &), &BSPathingStream::Trait<BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> >::Read>;
template bool BSPathingStream::Trait<BSPathingLocation>::Read(BSPathingStreamRead &, BSPathingLocation &);
template bool SettingCollection<Setting>::ReadSettings();
template bool SettingCollectionList<Setting>::ReadSettings();
template bool SettingCollectionMap<Setting>::ReadSettings();
template bool SettingCollection<Setting>::ReadSettingsFromProfile();
template bool BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template void BSTEventSource<MovementMessageUpdateRequestImmediate>::RegisterSink(BSTEventSink<MovementMessageUpdateRequestImmediate> *);
template void BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTSmartPointerIntrusiveRefCount<BSNavmesh>::Release(BSNavmesh *);
template void BSTSmartPointerIntrusiveRefCount<IMovementParameters>::Release(IMovementParameters *);
template void BSTSmartPointerIntrusiveRefCount<MovementParameters>::Release(MovementParameters *);
template void NiPointer<Actor>::Release(Actor *);
template void NiPointer<NiAVObject>::Release(NiAVObject *);
template void NiPointer<NiNode>::Release(NiNode *);
template void BSSimpleList<Setting *>::Remove(Setting *const &, void (*)(BSSimpleList<Setting *> *, void *), void *);
template void BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *>>>::Remove(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, Setting *, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>>>::Remove(BSFixedString const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template void SettingCollectionList<Setting>::Remove(Setting *);
template void BSSimpleList<Setting *>::RemoveAll(void (*)(BSSimpleList<Setting *> *, void *), void *);
template BSTArrayIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>);
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *>>>::RemoveAt(BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const &);
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAtImpl(BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const &);
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::RemoveEntryFromNonLeaf(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *, unsigned int &, unsigned int);
template void BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>);
template void BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template bool BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::RemoveImpl(BSFixedString const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template void HandleDetail::AsKeyStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *>::Set(HandleDetail::AsKeyStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *> const &);
template void SettingCollectionMap<Setting>::Entry::Set(BSFixedString const &, Setting *);
template bool BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *>>>::SetAt(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, RangeFollowerInfo *const &);
template bool BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *>>>::SetAt(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, RangeLeaderInfo *const &);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, Setting *, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>>>::SetAt(BSFixedString const &, Setting *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::SetAtImpl(BSFixedString const &, Setting *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, RangeFollowerInfo *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, RangeLeaderInfo *const &);
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node::SetFromAccum(unsigned int, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node::SetLeftEntryNode(unsigned int, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *);
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node::SetRightEntryNode(unsigned int, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *);
template bool BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void HandleDetail::AsKeyStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *>::SetValue(RangeFollowerInfo *const &);
template void HandleDetail::AsKeyStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *>::SetValue(RangeLeaderInfo *const &);
template void BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>::SetValue(RangeFollowerInfo *const &);
template void BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>::SetValue(RangeLeaderInfo *const &);
template void SettingCollectionMap<Setting>::Entry::SetValue(Setting *);
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ShiftLeft(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ShiftRight(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template void BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, 4>::Swap(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> *, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> *);
template void BSAutoLockDefaultPolicy<BSSpinLock>::Unlock(BSSpinLock &);
template void BSAutoLockReadLockPolicy<BSReadWriteLock>::Unlock(BSReadWriteLock &);
template void BSTEventSource<MovementMessageUpdateRequestImmediate>::UnregisterSink(BSTEventSink<MovementMessageUpdateRequestImmediate> *);
template struct Emit<bool (*)(BSPathingStreamWrite &, float), &BSPathingStream::Trait<float>::Write>;
template struct Emit<bool (*)(BSPathingStreamWrite &, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &), &BSPathingStream::Trait<BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> >::Write>;
template bool BSPathingStream::Trait<BSPathingLocation>::Write(BSPathingStreamWrite &, BSPathingLocation const &);
template bool SettingCollection<Setting>::WriteSettings();
template bool SettingCollectionList<Setting>::WriteSettings();
template bool SettingCollectionMap<Setting>::WriteSettings();
template struct Emit<bool (*)(volatile long *, const long &, const long &), &hkAtomic::CasImpl<32>::apply>;
template BSTArrayIterator<BSNavmeshWaypoint> BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSProcedureRangeExecState::WaypointRecord> BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BGSProcedureRangeExecState::WaypointRecord> BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::begin();
template BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::begin() const;
template struct Emit<float (*)(float), &cos>;
template BSTArrayIterator<BSNavmeshWaypoint> BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BGSProcedureRangeExecState::WaypointRecord> BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BGSProcedureRangeExecState::WaypointRecord> BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::end();
template BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::end() const;
template hkMemoryRouter * hkThreadLocalData<hkMemoryRouter *>::getData() const;
template hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant> hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>::invalid();
template hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>::invalid();
template struct Emit<void (*)(void *), &ourFree>;
template struct Emit<void * (*)(unsigned __int64), &ourMalloc>;
template struct Emit<float (*)(float), &sin>;
template unsigned short hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>::valueUnchecked() const;
template unsigned int hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>::valueUnchecked() const;

#ifdef BETAVERSION
template bool BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::CopyTo<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>(BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator> &) const;
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::Iterator(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template NiPointer<NiNode> & NiPointer<NiNode>::operator=(NiNode *);
template bool BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<MovementParameters, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool SettingT<INISettingCollection>::operator!() const;
template struct EmitConversion<NiPointer<NiNode>, NiNode *>;
template IMovementParameters * BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template NiNode * NiPointer<NiNode>::operator->() const;
template NiNode * NiPointer<NiNode>::Acquire(NiNode *);
template struct Emit<int (*)(char *, unsigned __int64, const char *, ...), &BSsprintf>;
template unsigned int SettingCollectionList<Setting>::GetViewerStrings(BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSTArrayHeapAllocator> &);
template unsigned int SettingCollectionMap<Setting>::GetViewerStrings(BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSTArrayHeapAllocator> &);
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::MoveLeft(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *, unsigned int, unsigned int, unsigned int);
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::MoveRight(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node *, unsigned int, unsigned int, unsigned int);
template BSNavmeshRender & BSTSingletonSDM<BSNavmeshRender, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSNavmeshRender & BSTSingletonSDMBase<BSTSDMTraits<BSNavmeshRender, BSTSingletonSDMOpStaticBuffer<BSNavmeshRender>>>::QInstance();
template BSNavmeshRender *& BSTSingletonSDMBase<BSTSDMTraits<BSNavmeshRender, BSTSingletonSDMOpStaticBuffer<BSNavmeshRender>>>::QInstancePtr();
template void NiTFlags<unsigned __int64, NiAVObject>::SetBit(bool, unsigned __int64);
#endif
