// The inline functions and templates of headers that the original's compiler wrote out for Workshop.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Workshop { struct __declspec(dllexport) BuildableAreaEvent; }
namespace Workshop { struct __declspec(dllexport) DeletedItemInfo; }
class __declspec(dllexport) IMessageBoxCallback;
namespace Workshop { struct __declspec(dllexport) ItemScrappedEvent; }
class __declspec(dllexport) NiTransform;
struct __declspec(dllexport) PickRefUpdateEvent;
namespace Workshop { struct __declspec(dllexport) PlacementStatusEvent; }
struct __declspec(dllexport) SpecialRefData;
struct __declspec(dllexport) UnloadedRefData;
namespace Workshop { class __declspec(dllexport) WorkshopMenuNode; }
namespace Workshop { struct __declspec(dllexport) WorkshopModeEvent; }
class __declspec(dllexport) hkAabb;
class __declspec(dllexport) hkVector4f;
struct __declspec(dllexport) hknpAabbQuery;
struct __declspec(dllexport) hknpClosestPointsQuery;
class __declspec(dllexport) hknpCollisionQueryDispatcherBase;
struct __declspec(dllexport) hknpMaterialId;
struct __declspec(dllexport) hknpRayCastQuery;
class __declspec(dllexport) hknpCapsuleShape;
class __declspec(dllexport) hknpConvexShape;
class __declspec(dllexport) hknpDynamicCompoundShape;
class __declspec(dllexport) hknpAnyHitCollector;
class __declspec(dllexport) hknpConvexPolytopeShape;
class __declspec(dllexport) hknpFlippedShapeCastQueryCollector;
struct __declspec(dllexport) hknpShapeInstance;
class __declspec(dllexport) hknpUniqueBodyIdHitCollector;
class __declspec(dllexport) BSFile;
class __declspec(dllexport) NiPoint4;
class __declspec(dllexport) bhkWorld;
class __declspec(dllexport) BGSListForm;
class __declspec(dllexport) BSInputEnableLayer;
class __declspec(dllexport) NiBound;
class __declspec(dllexport) BGSProjectile;
class __declspec(dllexport) Projectile;
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) TESWaterForm;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) BGSConstructibleObject;
class __declspec(dllexport) NiMatrix3;
class __declspec(dllexport) Main;
class __declspec(dllexport) CFilter;
class __declspec(dllexport) VatsEffectControl;
class __declspec(dllexport) PlayerCamera;
class __declspec(dllexport) ActorValue;
class __declspec(dllexport) BSShaderProperty;
class __declspec(dllexport) BGSMaterialType;
namespace BSConnectPoint { class __declspec(dllexport) Parent; }
namespace Workshop { class __declspec(dllexport) ExtraData; }
class __declspec(dllexport) BGSComponent;
class __declspec(dllexport) BGSNativeTerminalForm;
class __declspec(dllexport) BGSLocation;
class __declspec(dllexport) Actor;
class __declspec(dllexport) ActorState;
class __declspec(dllexport) TESObjectCELL;
class __declspec(dllexport) NiPoint3;
class __declspec(dllexport) hkTransformf;
struct __declspec(dllexport) hknpCollisionResult;
struct __declspec(dllexport) hknpAabbQueryResult;
class __declspec(dllexport) hkMonitorStream;
class __declspec(dllexport) hknpModifierManager;
class __declspec(dllexport) hkMatrix3f;
struct __declspec(dllexport) hknpShapeCastQueryResult;
struct __declspec(dllexport) hknpRayCastQueryResult;
struct __declspec(dllexport) hkcdRay;
struct __declspec(dllexport) hknpClosestPointsQueryResult;
class __declspec(dllexport) hknpLodShape;
class __declspec(dllexport) hkVector4fComparison;
class __declspec(dllexport) hkSimdFloat32;
#ifdef BETAVERSION
class __declspec(dllexport) IDebugTextPage;
class __declspec(dllexport) DebugTextManager;
class __declspec(dllexport) hkDebugDisplayProcess;
#endif

#include <functional>
#include <new>
#include <xmemory0>
#include <xmmintrin.h>
#include <xtr1common>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bstbtree.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bsthashmaputils.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscrapset.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bshavok/bhkcollisionfilter.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkworld.h"
#include "bshavok/bsconnectpoint.h"
#include "bshavok/hknpuniquebodyidhitcollector.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bsmain/setting.h"
#include "bspathfinding/bsdynamicnavmesh.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfile.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actorstate.h"
#include "game/ai/aiprocess.h"
#include "game/ai/bgsplayerevents.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/combat/projectile.h"
#include "game/ai/playercharacter.h"
#include "game/interface/menus/consolelog.h"
#include "game/interface/menus/examineconfirmmenu.h"
#include "game/interface/uimessagedata.h"
#include "game/misc/main.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nipoint4.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/dynamics/body/hknpbodyqualitylibrary.h"
#include "havok/physics/physics/dynamics/world/commands/hknpinternalcommands.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/container/relarray/hkrelarray.h"
#include "havok/source/common/base/monitor/hkmonitorstream.h"
#include "havok/source/common/base/thread/thread/hkthreadlocaldata.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabbutil.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/geometry/internal/types/hkcdray.h"
#include "havok/source/geometry/internal/types/hkcdvertex.h"
#include "havok/source/physics/physics/collide/filter/hknpcollisionfilter.h"
#include "havok/source/physics/physics/collide/query/collector/hknpanyhitcollector.h"
#include "havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"
#include "havok/source/physics/physics/collide/query/collector/hknpflippedshapecastquerycollector.h"
#include "havok/source/physics/physics/collide/query/dispatcher/hknpcollisionquerydispatcher.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionresult.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/dynamic/hknpdynamiccompoundshape.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/hknpshapeinstance.h"
#include "havok/source/physics/physics/collide/shape/composite/lod/hknplodshape.h"
#include "havok/source/physics/physics/collide/shape/convex/capsule/hknpcapsuleshape.h"
#include "havok/source/physics/physics/collide/shape/convex/hknpconvexshape.h"
#include "havok/source/physics/physics/collide/shape/convex/polytope/hknpconvexpolytopeshape.h"
#include "havok/source/physics/physics/collide/shape/convex/triangle/hknptriangleshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapequeryinterface.h"
#include "havok/source/physics/physics/collide/shape/hknpshapetype.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterialid.h"
#include "havok/source/physics/physics/dynamics/material/hknpmateriallibrary.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertieslibrary.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/dynamics/world/modifiermanager/hknpmodifiermanager.h"
#include "havok/source/physics/physics/extensions/physicssystem/hknpphysicssystem.h"
#include "havok/source/physics/physics/hknptypes.h"
#include "shared/ai/actorvalue.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/extradata/bgsobjectinstanceextra.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/fileio/tes.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/bgsnativeterminalform.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesproduceform.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/enums.h"
#include "shared/misc/gridcell.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/misc/vatseffectcontrol.h"
#include "shared/misc/workshop.h"
#include "shared/misc/workshop.local.h"
#include "shared/pathfinding/navmesh/navmesh.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgsacousticspace.h"
#include "shared/tesforms/gameplay/bgscomponent.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"
#include "shared/tesforms/objects/bgsconstructibleobject.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectmisc.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/bgslocationreftype.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"
#include "shared/tesforms/world/teswaterform.h"
#ifdef BETAVERSION
#include "bscore/bstarray.inl"
#include "game/debug/debugtextmanager.h"
#include "havok/common/visualize/hkdebugdisplay.h"
#include "havok/common/visualize/process/hkdebugdisplayprocess.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/visualize/process/hkdebugdisplayprocess.h"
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

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
__m128 (*phkMath_quadAsin)(const __m128 &) = &hkMath::quadAsin;
__m128 (*phkMath_quadAcos)(const __m128 &) = &hkMath::quadAcos;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
#ifdef BETAVERSION
// template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *), &notImplementedClosestPoints>;
#endif
#ifdef BETAVERSION
// template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *), &nopClosestPoints>;
#endif
#ifdef BETAVERSION
// template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *), &notImplementedShapeCast>;
#endif
#ifdef BETAVERSION
// template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *), &nopShapeCast>;
#endif
template bool BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>::operator==<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template unsigned int BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::Add<TESBoundObject *, unsigned int>(TESBoundObject *, unsigned int);
template unsigned int BSTArray<BSTTuple<TESForm *, unsigned int>, BSScrapArrayAllocator>::Add<TESForm *, unsigned int>(TESForm *, unsigned int);
template unsigned int BSTArray<TESObjectREFR *, BSScrapArrayAllocator>::Add<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>>(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>);
template unsigned int BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::Add<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>>(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>);
template unsigned int BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator>::Add<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>, float, int>(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>, float, int);
template unsigned int BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>::Add<NiPointer<PlayerCharacter>>(NiPointer<PlayerCharacter>);
template unsigned int AddUnique<unsigned int, BSTArrayHeapAllocator>(BSTArray<unsigned int, BSTArrayHeapAllocator> &, unsigned int const &);
template unsigned int AddUnique<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>(BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32> &, TESObjectREFR *const &);
template unsigned int AddUnique<TESObjectREFR *, BSScrapArrayAllocator>(BSTArray<TESObjectREFR *, BSScrapArrayAllocator> &, TESObjectREFR *const &);
template unsigned int AddUnique<TESObjectREFR *, BSTArrayHeapAllocator>(BSTArray<TESObjectREFR *, BSTArrayHeapAllocator> &, TESObjectREFR *const &);
template unsigned int AddUnique<hknpBodyId, BSTObjectArenaScrapAlloc, 32>(BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32> &, hknpBodyId const &);
template unsigned int AddUnique<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template hkPadSpu<float> BSAbs<hkPadSpu<float>>(hkPadSpu<float>);
template int BSCompare<unsigned short>(unsigned short, unsigned short);
template int BSCompare<int>(int, int);
template unsigned int BSCRC32::CRC<PowerUtils::GridConnection>(PowerUtils::GridConnection const &, unsigned int);
template unsigned int BSCRC32::CRC<PowerUtils::GridConnection>(PowerUtils::GridConnection const &, unsigned int, BSIntToType<8>);
template void ClearArray<Workshop::DeletedItemInfo, BSTArrayHeapAllocator>(BSTArray<Workshop::DeletedItemInfo *, BSTArrayHeapAllocator> &, bool);
template void ClearArray<PowerUtils::PowerGrid, BSTArrayHeapAllocator>(BSTArray<PowerUtils::PowerGrid *, BSTArrayHeapAllocator> &, bool);
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, BSTDefaultScatterTable<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *>>>::ClearEach<BSContainer::HashMapDeleter<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *>>(BSContainer::HashMapDeleter<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *> &, bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearEachImpl<BSContainer::HashMapDeleter<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *>>(BSContainer::HashMapDeleter<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *> &, bool);
template void BSContainer::ClearHashMap<BSTHashMapTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, BSTDefaultScatterTable<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *>>>(BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, BSTDefaultScatterTable<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *>>> &, bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template bool BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ConditionalRemoveAtImpl<BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(TESObjectREFR *const &, BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template void BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::ConstructItems<unsigned int const &>(unsigned int, unsigned int, unsigned int const &);
template void BSTArray<Workshop::MatchingConnectPoint *, BSTArrayHeapAllocator>::ConstructItems<Workshop::MatchingConnectPoint *const &>(unsigned int, unsigned int, Workshop::MatchingConnectPoint *const &);
template void BSTArray<BSTEventSink<Workshop::BuildableAreaEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<Workshop::BuildableAreaEvent> *const &>(unsigned int, unsigned int, BSTEventSink<Workshop::BuildableAreaEvent> *const &);
template void BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<Workshop::ItemDestroyedEvent> *const &>(unsigned int, unsigned int, BSTEventSink<Workshop::ItemDestroyedEvent> *const &);
template void BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<Workshop::ItemGrabbedEvent> *const &>(unsigned int, unsigned int, BSTEventSink<Workshop::ItemGrabbedEvent> *const &);
template void BSTArray<BSTEventSink<Workshop::ItemMovedEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<Workshop::ItemMovedEvent> *const &>(unsigned int, unsigned int, BSTEventSink<Workshop::ItemMovedEvent> *const &);
template void BSTArray<BSTEventSink<Workshop::ItemPlacedEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<Workshop::ItemPlacedEvent> *const &>(unsigned int, unsigned int, BSTEventSink<Workshop::ItemPlacedEvent> *const &);
template void BSTArray<BSTEventSink<Workshop::ItemRepairedEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<Workshop::ItemRepairedEvent> *const &>(unsigned int, unsigned int, BSTEventSink<Workshop::ItemRepairedEvent> *const &);
template void BSTArray<BSTEventSink<Workshop::ItemScrappedEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<Workshop::ItemScrappedEvent> *const &>(unsigned int, unsigned int, BSTEventSink<Workshop::ItemScrappedEvent> *const &);
template void BSTArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<PickRefUpdateEvent> *const &>(unsigned int, unsigned int, BSTEventSink<PickRefUpdateEvent> *const &);
template void BSTArray<BSTEventSink<Workshop::PlacementStatusEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<Workshop::PlacementStatusEvent> *const &>(unsigned int, unsigned int, BSTEventSink<Workshop::PlacementStatusEvent> *const &);
template void BSTArray<BSTEventSink<Workshop::PowerOffEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<Workshop::PowerOffEvent> *const &>(unsigned int, unsigned int, BSTEventSink<Workshop::PowerOffEvent> *const &);
template void BSTArray<BSTEventSink<Workshop::PowerOnEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<Workshop::PowerOnEvent> *const &>(unsigned int, unsigned int, BSTEventSink<Workshop::PowerOnEvent> *const &);
template void BSTArray<BSTEventSink<Workshop::WorkshopModeEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<Workshop::WorkshopModeEvent> *const &>(unsigned int, unsigned int, BSTEventSink<Workshop::WorkshopModeEvent> *const &);
template void BSTArray<PowerUtils::PowerGrid *, BSTArrayHeapAllocator>::ConstructItems<PowerUtils::PowerGrid *const &>(unsigned int, unsigned int, PowerUtils::PowerGrid *const &);
template void BSTArray<TESObjectREFR *, BSScrapArrayAllocator>::ConstructItems<TESObjectREFR *const &>(unsigned int, unsigned int, TESObjectREFR *const &);
template void BSTArray<Workshop::WorkshopMenuNode *, BSTArrayHeapAllocator>::ConstructItems<Workshop::WorkshopMenuNode *const &>(unsigned int, unsigned int, Workshop::WorkshopMenuNode *const &);
template void BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>::ConstructItems<bhkNPCollisionObject *const &>(unsigned int, unsigned int, bhkNPCollisionObject *const &);
template void BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::ConstructItems<BSTTuple<TESBoundObject *, unsigned int> const &>(unsigned int, unsigned int, BSTTuple<TESBoundObject *, unsigned int> const &);
template void BSTArray<PowerUtils::GridConnection, BSScrapArrayAllocator>::ConstructItems<PowerUtils::GridConnection const &>(unsigned int, unsigned int, PowerUtils::GridConnection const &);
template void BSTArray<Workshop::MovingStackedItem, BSTArrayHeapAllocator>::ConstructItems<Workshop::MovingStackedItem const &>(unsigned int, unsigned int, Workshop::MovingStackedItem const &);
template void BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSScrapArrayAllocator>::ConstructItems<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &>(unsigned int, unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template void BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>, BSScrapArrayAllocator>::ConstructItems<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>> const &>(unsigned int, unsigned int, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>> const &);
template void BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::ConstructItems<TESBoundObject *, unsigned int>(unsigned int, unsigned int, TESBoundObject *, unsigned int);
template void BSTArray<BSTTuple<TESForm *, unsigned int>, BSScrapArrayAllocator>::ConstructItems<TESForm *, unsigned int>(unsigned int, unsigned int, TESForm *, unsigned int);
template void BSTArray<TESObjectREFR *, BSScrapArrayAllocator>::ConstructItems<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>>(unsigned int, unsigned int, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>);
template void BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator>::ConstructItems<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>, float, int>(unsigned int, unsigned int, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>, float, int);
template void BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>::ConstructItems<NiPointer<PlayerCharacter>>(unsigned int, unsigned int, NiPointer<PlayerCharacter>);
template bool BSTArray<TESObjectREFR *, BSTArrayHeapAllocator>::CopyTo<TESObjectREFR *, BSTArrayHeapAllocator>(BSTArray<TESObjectREFR *, BSTArrayHeapAllocator> &) const;
template bool BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::CopyTo<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>(BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator> &) const;
template unsigned int Find<BSTEventSink<Workshop::BuildableAreaEvent> *, ArrayEqualFunctor<BSTEventSink<Workshop::BuildableAreaEvent> *, BSTEventSink<Workshop::BuildableAreaEvent> *>, BSTArrayHeapAllocator, BSTEventSink<Workshop::BuildableAreaEvent> *>(BSTArray<BSTEventSink<Workshop::BuildableAreaEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::BuildableAreaEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<Workshop::BuildableAreaEvent> *, BSTEventSink<Workshop::BuildableAreaEvent> *> const &);
template unsigned int Find<BSTEventSink<Workshop::BuildableAreaEvent> *, BSTArrayHeapAllocator, BSTEventSink<Workshop::BuildableAreaEvent> *>(BSTArray<BSTEventSink<Workshop::BuildableAreaEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::BuildableAreaEvent> *const &);
template unsigned int Find<BSTEventSink<Workshop::ItemDestroyedEvent> *, ArrayEqualFunctor<BSTEventSink<Workshop::ItemDestroyedEvent> *, BSTEventSink<Workshop::ItemDestroyedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<Workshop::ItemDestroyedEvent> *>(BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::ItemDestroyedEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<Workshop::ItemDestroyedEvent> *, BSTEventSink<Workshop::ItemDestroyedEvent> *> const &);
template unsigned int Find<BSTEventSink<Workshop::ItemDestroyedEvent> *, BSTArrayHeapAllocator, BSTEventSink<Workshop::ItemDestroyedEvent> *>(BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::ItemDestroyedEvent> *const &);
template unsigned int Find<BSTEventSink<Workshop::ItemGrabbedEvent> *, ArrayEqualFunctor<BSTEventSink<Workshop::ItemGrabbedEvent> *, BSTEventSink<Workshop::ItemGrabbedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<Workshop::ItemGrabbedEvent> *>(BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::ItemGrabbedEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<Workshop::ItemGrabbedEvent> *, BSTEventSink<Workshop::ItemGrabbedEvent> *> const &);
template unsigned int Find<BSTEventSink<Workshop::ItemGrabbedEvent> *, BSTArrayHeapAllocator, BSTEventSink<Workshop::ItemGrabbedEvent> *>(BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::ItemGrabbedEvent> *const &);
template unsigned int Find<BSTEventSink<Workshop::ItemMovedEvent> *, ArrayEqualFunctor<BSTEventSink<Workshop::ItemMovedEvent> *, BSTEventSink<Workshop::ItemMovedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<Workshop::ItemMovedEvent> *>(BSTArray<BSTEventSink<Workshop::ItemMovedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::ItemMovedEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<Workshop::ItemMovedEvent> *, BSTEventSink<Workshop::ItemMovedEvent> *> const &);
template unsigned int Find<BSTEventSink<Workshop::ItemMovedEvent> *, BSTArrayHeapAllocator, BSTEventSink<Workshop::ItemMovedEvent> *>(BSTArray<BSTEventSink<Workshop::ItemMovedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::ItemMovedEvent> *const &);
template unsigned int Find<BSTEventSink<Workshop::ItemPlacedEvent> *, ArrayEqualFunctor<BSTEventSink<Workshop::ItemPlacedEvent> *, BSTEventSink<Workshop::ItemPlacedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<Workshop::ItemPlacedEvent> *>(BSTArray<BSTEventSink<Workshop::ItemPlacedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::ItemPlacedEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<Workshop::ItemPlacedEvent> *, BSTEventSink<Workshop::ItemPlacedEvent> *> const &);
template unsigned int Find<BSTEventSink<Workshop::ItemPlacedEvent> *, BSTArrayHeapAllocator, BSTEventSink<Workshop::ItemPlacedEvent> *>(BSTArray<BSTEventSink<Workshop::ItemPlacedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::ItemPlacedEvent> *const &);
template unsigned int Find<BSTEventSink<Workshop::ItemRepairedEvent> *, ArrayEqualFunctor<BSTEventSink<Workshop::ItemRepairedEvent> *, BSTEventSink<Workshop::ItemRepairedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<Workshop::ItemRepairedEvent> *>(BSTArray<BSTEventSink<Workshop::ItemRepairedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::ItemRepairedEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<Workshop::ItemRepairedEvent> *, BSTEventSink<Workshop::ItemRepairedEvent> *> const &);
template unsigned int Find<BSTEventSink<Workshop::ItemRepairedEvent> *, BSTArrayHeapAllocator, BSTEventSink<Workshop::ItemRepairedEvent> *>(BSTArray<BSTEventSink<Workshop::ItemRepairedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::ItemRepairedEvent> *const &);
template unsigned int Find<BSTEventSink<Workshop::ItemScrappedEvent> *, ArrayEqualFunctor<BSTEventSink<Workshop::ItemScrappedEvent> *, BSTEventSink<Workshop::ItemScrappedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<Workshop::ItemScrappedEvent> *>(BSTArray<BSTEventSink<Workshop::ItemScrappedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::ItemScrappedEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<Workshop::ItemScrappedEvent> *, BSTEventSink<Workshop::ItemScrappedEvent> *> const &);
template unsigned int Find<BSTEventSink<Workshop::ItemScrappedEvent> *, BSTArrayHeapAllocator, BSTEventSink<Workshop::ItemScrappedEvent> *>(BSTArray<BSTEventSink<Workshop::ItemScrappedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::ItemScrappedEvent> *const &);
template unsigned int Find<BSTEventSink<PickRefUpdateEvent> *, ArrayEqualFunctor<BSTEventSink<PickRefUpdateEvent> *, BSTEventSink<PickRefUpdateEvent> *>, BSTArrayHeapAllocator, BSTEventSink<PickRefUpdateEvent> *>(BSTArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PickRefUpdateEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<PickRefUpdateEvent> *, BSTEventSink<PickRefUpdateEvent> *> const &);
template unsigned int Find<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator, BSTEventSink<PickRefUpdateEvent> *>(BSTArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PickRefUpdateEvent> *const &);
template unsigned int Find<BSTEventSink<Workshop::PlacementStatusEvent> *, ArrayEqualFunctor<BSTEventSink<Workshop::PlacementStatusEvent> *, BSTEventSink<Workshop::PlacementStatusEvent> *>, BSTArrayHeapAllocator, BSTEventSink<Workshop::PlacementStatusEvent> *>(BSTArray<BSTEventSink<Workshop::PlacementStatusEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::PlacementStatusEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<Workshop::PlacementStatusEvent> *, BSTEventSink<Workshop::PlacementStatusEvent> *> const &);
template unsigned int Find<BSTEventSink<Workshop::PlacementStatusEvent> *, BSTArrayHeapAllocator, BSTEventSink<Workshop::PlacementStatusEvent> *>(BSTArray<BSTEventSink<Workshop::PlacementStatusEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::PlacementStatusEvent> *const &);
template unsigned int Find<BSTEventSink<Workshop::PowerOffEvent> *, ArrayEqualFunctor<BSTEventSink<Workshop::PowerOffEvent> *, BSTEventSink<Workshop::PowerOffEvent> *>, BSTArrayHeapAllocator, BSTEventSink<Workshop::PowerOffEvent> *>(BSTArray<BSTEventSink<Workshop::PowerOffEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::PowerOffEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<Workshop::PowerOffEvent> *, BSTEventSink<Workshop::PowerOffEvent> *> const &);
template unsigned int Find<BSTEventSink<Workshop::PowerOffEvent> *, BSTArrayHeapAllocator, BSTEventSink<Workshop::PowerOffEvent> *>(BSTArray<BSTEventSink<Workshop::PowerOffEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::PowerOffEvent> *const &);
template unsigned int Find<BSTEventSink<Workshop::PowerOnEvent> *, ArrayEqualFunctor<BSTEventSink<Workshop::PowerOnEvent> *, BSTEventSink<Workshop::PowerOnEvent> *>, BSTArrayHeapAllocator, BSTEventSink<Workshop::PowerOnEvent> *>(BSTArray<BSTEventSink<Workshop::PowerOnEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::PowerOnEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<Workshop::PowerOnEvent> *, BSTEventSink<Workshop::PowerOnEvent> *> const &);
template unsigned int Find<BSTEventSink<Workshop::PowerOnEvent> *, BSTArrayHeapAllocator, BSTEventSink<Workshop::PowerOnEvent> *>(BSTArray<BSTEventSink<Workshop::PowerOnEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::PowerOnEvent> *const &);
template unsigned int Find<BSTEventSink<Workshop::WorkshopModeEvent> *, ArrayEqualFunctor<BSTEventSink<Workshop::WorkshopModeEvent> *, BSTEventSink<Workshop::WorkshopModeEvent> *>, BSTArrayHeapAllocator, BSTEventSink<Workshop::WorkshopModeEvent> *>(BSTArray<BSTEventSink<Workshop::WorkshopModeEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::WorkshopModeEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<Workshop::WorkshopModeEvent> *, BSTEventSink<Workshop::WorkshopModeEvent> *> const &);
template unsigned int Find<BSTEventSink<Workshop::WorkshopModeEvent> *, BSTArrayHeapAllocator, BSTEventSink<Workshop::WorkshopModeEvent> *>(BSTArray<BSTEventSink<Workshop::WorkshopModeEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::WorkshopModeEvent> *const &);
template unsigned int Find<BGSLocation *, ArrayEqualFunctor<BGSLocation *, BGSLocation *>, BSScrapArrayAllocator, BGSLocation *>(BSTArray<BGSLocation *, BSScrapArrayAllocator> const &, BGSLocation *const &, unsigned int, ArrayEqualFunctor<BGSLocation *, BGSLocation *> const &);
template unsigned int Find<BGSLocation *, BSScrapArrayAllocator, BGSLocation *>(BSTArray<BGSLocation *, BSScrapArrayAllocator> const &, BGSLocation *const &);
template unsigned int Find<PowerUtils::PowerGrid *, ArrayEqualFunctor<PowerUtils::PowerGrid *, PowerUtils::PowerGrid *>, BSTArrayHeapAllocator, PowerUtils::PowerGrid *>(BSTArray<PowerUtils::PowerGrid *, BSTArrayHeapAllocator> const &, PowerUtils::PowerGrid *const &, unsigned int, ArrayEqualFunctor<PowerUtils::PowerGrid *, PowerUtils::PowerGrid *> const &);
template unsigned int Find<PowerUtils::PowerGrid *, BSTArrayHeapAllocator, PowerUtils::PowerGrid *>(BSTArray<PowerUtils::PowerGrid *, BSTArrayHeapAllocator> const &, PowerUtils::PowerGrid *const &);
template unsigned int Find<TESObjectREFR *, ArrayEqualFunctor<TESObjectREFR *, TESObjectREFR *>, BSTObjectArenaScrapAlloc, TESObjectREFR *, 32>(BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32> const &, TESObjectREFR *const &, ArrayEqualFunctor<TESObjectREFR *, TESObjectREFR *> const &);
template unsigned int Find<TESObjectREFR *, ArrayEqualFunctor<TESObjectREFR *, TESObjectREFR *>, BSScrapArrayAllocator, TESObjectREFR *>(BSTArray<TESObjectREFR *, BSScrapArrayAllocator> const &, TESObjectREFR *const &, unsigned int, ArrayEqualFunctor<TESObjectREFR *, TESObjectREFR *> const &);
template unsigned int Find<TESObjectREFR *, ArrayEqualFunctor<TESObjectREFR *, TESObjectREFR *>, BSTArrayHeapAllocator, TESObjectREFR *>(BSTArray<TESObjectREFR *, BSTArrayHeapAllocator> const &, TESObjectREFR *const &, unsigned int, ArrayEqualFunctor<TESObjectREFR *, TESObjectREFR *> const &);
template unsigned int Find<TESObjectREFR *, ArrayEqualFunctor<TESObjectREFR *, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>>, BSTObjectArenaScrapAlloc, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>, 32>(BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32> const &, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>> const &, ArrayEqualFunctor<TESObjectREFR *, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>> const &);
template unsigned int Find<TESObjectREFR *, ArrayEqualFunctor<TESObjectREFR *, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>>, BSScrapArrayAllocator, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>>(BSTArray<TESObjectREFR *, BSScrapArrayAllocator> const &, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>> const &, unsigned int, ArrayEqualFunctor<TESObjectREFR *, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>> const &);
template unsigned int Find<TESObjectREFR *, BSTObjectArenaScrapAlloc, TESObjectREFR *, 32>(BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32> const &, TESObjectREFR *const &);
template unsigned int Find<TESObjectREFR *, BSTObjectArenaScrapAlloc, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>, 32>(BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32> const &, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>> const &);
template unsigned int Find<TESObjectREFR *, BSScrapArrayAllocator, TESObjectREFR *>(BSTArray<TESObjectREFR *, BSScrapArrayAllocator> const &, TESObjectREFR *const &);
template unsigned int Find<TESObjectREFR *, BSScrapArrayAllocator, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>>(BSTArray<TESObjectREFR *, BSScrapArrayAllocator> const &, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>> const &);
template unsigned int Find<TESObjectREFR *, BSTArrayHeapAllocator, TESObjectREFR *>(BSTArray<TESObjectREFR *, BSTArrayHeapAllocator> const &, TESObjectREFR *const &);
template unsigned int Find<hknpBodyId, ArrayEqualFunctor<hknpBodyId, hknpBodyId>, BSTObjectArenaScrapAlloc, hknpBodyId, 32>(BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32> const &, hknpBodyId const &, ArrayEqualFunctor<hknpBodyId, hknpBodyId> const &);
template unsigned int Find<hknpBodyId, BSTObjectArenaScrapAlloc, hknpBodyId, 32>(BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32> const &, hknpBodyId const &);
template BSContainer::ForEachResult BSTArray<Workshop::DeletedItemInfo *, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<Workshop::DeletedItemInfo>>(BSContainer::ArrayElementDeleter<Workshop::DeletedItemInfo> &);
template BSContainer::ForEachResult BSTArray<PowerUtils::PowerGrid *, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<PowerUtils::PowerGrid>>(BSContainer::ArrayElementDeleter<PowerUtils::PowerGrid> &);
template void ExtraDataList::ForEachLinkedRefChild<Workshop::IsLocationValidPrimitiveVisitor>(Workshop::IsLocationValidPrimitiveVisitor &, BGSKeyword *);
template void ExtraDataList::ForEachLinkedRefChild<Workshop::RecalculateResourcesLinkedRefChildVisitor>(Workshop::RecalculateResourcesLinkedRefChildVisitor &, BGSKeyword *);
template void ExtraDataList::ForEachPowerLink<SplineUtils::GatherDirectlyConnectedSplines>(SplineUtils::GatherDirectlyConnectedSplines &);
template void ExtraDataList::ForEachPowerLink<Workshop::UpdateAllSplinesFunc>(Workshop::UpdateAllSplinesFunc &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *>(BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESObjectREFR *const &, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *>(BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &) const;
template bool TESFile::GetChunkDataStruct<PowerUtils::GridSaveLoadData>(PowerUtils::GridSaveLoadData &);
template BGSAcousticSpace * GetFormAsTypeChecked<BGSAcousticSpace>(TESForm *);
template BGSConstructibleObject * GetFormAsTypeChecked<BGSConstructibleObject>(TESForm *);
template BGSListForm * GetFormAsTypeChecked<BGSListForm>(TESForm *);
template BGSMaterialType * GetFormAsTypeChecked<BGSMaterialType>(TESForm *);
template TESObjectMISC * GetFormAsTypeChecked<TESObjectMISC>(TESForm *);
template bool IsInArray<BSTEventSink<Workshop::BuildableAreaEvent> *, ArrayEqualFunctor<BSTEventSink<Workshop::BuildableAreaEvent> *, BSTEventSink<Workshop::BuildableAreaEvent> *>, BSTArrayHeapAllocator, BSTEventSink<Workshop::BuildableAreaEvent> *>(BSTArray<BSTEventSink<Workshop::BuildableAreaEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::BuildableAreaEvent> *const &, ArrayEqualFunctor<BSTEventSink<Workshop::BuildableAreaEvent> *, BSTEventSink<Workshop::BuildableAreaEvent> *> const &);
template bool IsInArray<BSTEventSink<Workshop::BuildableAreaEvent> *, BSTArrayHeapAllocator, BSTEventSink<Workshop::BuildableAreaEvent> *>(BSTArray<BSTEventSink<Workshop::BuildableAreaEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::BuildableAreaEvent> *const &);
template bool IsInArray<BSTEventSink<Workshop::ItemDestroyedEvent> *, ArrayEqualFunctor<BSTEventSink<Workshop::ItemDestroyedEvent> *, BSTEventSink<Workshop::ItemDestroyedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<Workshop::ItemDestroyedEvent> *>(BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::ItemDestroyedEvent> *const &, ArrayEqualFunctor<BSTEventSink<Workshop::ItemDestroyedEvent> *, BSTEventSink<Workshop::ItemDestroyedEvent> *> const &);
template bool IsInArray<BSTEventSink<Workshop::ItemDestroyedEvent> *, BSTArrayHeapAllocator, BSTEventSink<Workshop::ItemDestroyedEvent> *>(BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::ItemDestroyedEvent> *const &);
template bool IsInArray<BSTEventSink<Workshop::ItemGrabbedEvent> *, ArrayEqualFunctor<BSTEventSink<Workshop::ItemGrabbedEvent> *, BSTEventSink<Workshop::ItemGrabbedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<Workshop::ItemGrabbedEvent> *>(BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::ItemGrabbedEvent> *const &, ArrayEqualFunctor<BSTEventSink<Workshop::ItemGrabbedEvent> *, BSTEventSink<Workshop::ItemGrabbedEvent> *> const &);
template bool IsInArray<BSTEventSink<Workshop::ItemGrabbedEvent> *, BSTArrayHeapAllocator, BSTEventSink<Workshop::ItemGrabbedEvent> *>(BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::ItemGrabbedEvent> *const &);
template bool IsInArray<BSTEventSink<Workshop::ItemMovedEvent> *, ArrayEqualFunctor<BSTEventSink<Workshop::ItemMovedEvent> *, BSTEventSink<Workshop::ItemMovedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<Workshop::ItemMovedEvent> *>(BSTArray<BSTEventSink<Workshop::ItemMovedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::ItemMovedEvent> *const &, ArrayEqualFunctor<BSTEventSink<Workshop::ItemMovedEvent> *, BSTEventSink<Workshop::ItemMovedEvent> *> const &);
template bool IsInArray<BSTEventSink<Workshop::ItemMovedEvent> *, BSTArrayHeapAllocator, BSTEventSink<Workshop::ItemMovedEvent> *>(BSTArray<BSTEventSink<Workshop::ItemMovedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::ItemMovedEvent> *const &);
template bool IsInArray<BSTEventSink<Workshop::ItemPlacedEvent> *, ArrayEqualFunctor<BSTEventSink<Workshop::ItemPlacedEvent> *, BSTEventSink<Workshop::ItemPlacedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<Workshop::ItemPlacedEvent> *>(BSTArray<BSTEventSink<Workshop::ItemPlacedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::ItemPlacedEvent> *const &, ArrayEqualFunctor<BSTEventSink<Workshop::ItemPlacedEvent> *, BSTEventSink<Workshop::ItemPlacedEvent> *> const &);
template bool IsInArray<BSTEventSink<Workshop::ItemPlacedEvent> *, BSTArrayHeapAllocator, BSTEventSink<Workshop::ItemPlacedEvent> *>(BSTArray<BSTEventSink<Workshop::ItemPlacedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::ItemPlacedEvent> *const &);
template bool IsInArray<BSTEventSink<Workshop::ItemRepairedEvent> *, ArrayEqualFunctor<BSTEventSink<Workshop::ItemRepairedEvent> *, BSTEventSink<Workshop::ItemRepairedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<Workshop::ItemRepairedEvent> *>(BSTArray<BSTEventSink<Workshop::ItemRepairedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::ItemRepairedEvent> *const &, ArrayEqualFunctor<BSTEventSink<Workshop::ItemRepairedEvent> *, BSTEventSink<Workshop::ItemRepairedEvent> *> const &);
template bool IsInArray<BSTEventSink<Workshop::ItemRepairedEvent> *, BSTArrayHeapAllocator, BSTEventSink<Workshop::ItemRepairedEvent> *>(BSTArray<BSTEventSink<Workshop::ItemRepairedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::ItemRepairedEvent> *const &);
template bool IsInArray<BSTEventSink<Workshop::ItemScrappedEvent> *, ArrayEqualFunctor<BSTEventSink<Workshop::ItemScrappedEvent> *, BSTEventSink<Workshop::ItemScrappedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<Workshop::ItemScrappedEvent> *>(BSTArray<BSTEventSink<Workshop::ItemScrappedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::ItemScrappedEvent> *const &, ArrayEqualFunctor<BSTEventSink<Workshop::ItemScrappedEvent> *, BSTEventSink<Workshop::ItemScrappedEvent> *> const &);
template bool IsInArray<BSTEventSink<Workshop::ItemScrappedEvent> *, BSTArrayHeapAllocator, BSTEventSink<Workshop::ItemScrappedEvent> *>(BSTArray<BSTEventSink<Workshop::ItemScrappedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::ItemScrappedEvent> *const &);
template bool IsInArray<BSTEventSink<PickRefUpdateEvent> *, ArrayEqualFunctor<BSTEventSink<PickRefUpdateEvent> *, BSTEventSink<PickRefUpdateEvent> *>, BSTArrayHeapAllocator, BSTEventSink<PickRefUpdateEvent> *>(BSTArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PickRefUpdateEvent> *const &, ArrayEqualFunctor<BSTEventSink<PickRefUpdateEvent> *, BSTEventSink<PickRefUpdateEvent> *> const &);
template bool IsInArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator, BSTEventSink<PickRefUpdateEvent> *>(BSTArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PickRefUpdateEvent> *const &);
template bool IsInArray<BSTEventSink<Workshop::PlacementStatusEvent> *, ArrayEqualFunctor<BSTEventSink<Workshop::PlacementStatusEvent> *, BSTEventSink<Workshop::PlacementStatusEvent> *>, BSTArrayHeapAllocator, BSTEventSink<Workshop::PlacementStatusEvent> *>(BSTArray<BSTEventSink<Workshop::PlacementStatusEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::PlacementStatusEvent> *const &, ArrayEqualFunctor<BSTEventSink<Workshop::PlacementStatusEvent> *, BSTEventSink<Workshop::PlacementStatusEvent> *> const &);
template bool IsInArray<BSTEventSink<Workshop::PlacementStatusEvent> *, BSTArrayHeapAllocator, BSTEventSink<Workshop::PlacementStatusEvent> *>(BSTArray<BSTEventSink<Workshop::PlacementStatusEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::PlacementStatusEvent> *const &);
template bool IsInArray<BSTEventSink<Workshop::PowerOffEvent> *, ArrayEqualFunctor<BSTEventSink<Workshop::PowerOffEvent> *, BSTEventSink<Workshop::PowerOffEvent> *>, BSTArrayHeapAllocator, BSTEventSink<Workshop::PowerOffEvent> *>(BSTArray<BSTEventSink<Workshop::PowerOffEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::PowerOffEvent> *const &, ArrayEqualFunctor<BSTEventSink<Workshop::PowerOffEvent> *, BSTEventSink<Workshop::PowerOffEvent> *> const &);
template bool IsInArray<BSTEventSink<Workshop::PowerOffEvent> *, BSTArrayHeapAllocator, BSTEventSink<Workshop::PowerOffEvent> *>(BSTArray<BSTEventSink<Workshop::PowerOffEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::PowerOffEvent> *const &);
template bool IsInArray<BSTEventSink<Workshop::PowerOnEvent> *, ArrayEqualFunctor<BSTEventSink<Workshop::PowerOnEvent> *, BSTEventSink<Workshop::PowerOnEvent> *>, BSTArrayHeapAllocator, BSTEventSink<Workshop::PowerOnEvent> *>(BSTArray<BSTEventSink<Workshop::PowerOnEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::PowerOnEvent> *const &, ArrayEqualFunctor<BSTEventSink<Workshop::PowerOnEvent> *, BSTEventSink<Workshop::PowerOnEvent> *> const &);
template bool IsInArray<BSTEventSink<Workshop::PowerOnEvent> *, BSTArrayHeapAllocator, BSTEventSink<Workshop::PowerOnEvent> *>(BSTArray<BSTEventSink<Workshop::PowerOnEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::PowerOnEvent> *const &);
template bool IsInArray<BSTEventSink<Workshop::WorkshopModeEvent> *, ArrayEqualFunctor<BSTEventSink<Workshop::WorkshopModeEvent> *, BSTEventSink<Workshop::WorkshopModeEvent> *>, BSTArrayHeapAllocator, BSTEventSink<Workshop::WorkshopModeEvent> *>(BSTArray<BSTEventSink<Workshop::WorkshopModeEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::WorkshopModeEvent> *const &, ArrayEqualFunctor<BSTEventSink<Workshop::WorkshopModeEvent> *, BSTEventSink<Workshop::WorkshopModeEvent> *> const &);
template bool IsInArray<BSTEventSink<Workshop::WorkshopModeEvent> *, BSTArrayHeapAllocator, BSTEventSink<Workshop::WorkshopModeEvent> *>(BSTArray<BSTEventSink<Workshop::WorkshopModeEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<Workshop::WorkshopModeEvent> *const &);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *const &)>(void (&)(unsigned int const &, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (TESObjectREFR *const &, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *const &)>(void (&)(TESObjectREFR *const &, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::KillTable<void (PowerUtils::GridConnection const &, PowerUtils::GridConnection const &)>(void (&)(PowerUtils::GridConnection const &, PowerUtils::GridConnection const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<BSContainer::HashMapDeleter<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *>>(BSContainer::HashMapDeleter<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *> &, bool);
template ActorValueInfo * BGSDefaultObject::QFormT<ActorValueInfo>() const;
template bool BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::RemoveEntry<BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *&, TESObjectREFR *const &, BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template bool BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::RemoveEntry<BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int &, TESObjectREFR *const &, BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template bool BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Search<BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node const *, unsigned int const &, BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template bool BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SearchAtRoot<BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(unsigned int const &, BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESObjectREFR *const &, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *const &, BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl<BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(unsigned int const &, unsigned int const &, BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned int const &, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(TESObjectREFR *const &, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *const &, BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(PowerUtils::GridConnection const &, PowerUtils::GridConnection const &, BSTScatterTableKernel<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template unsigned int hkVector4fComparison::anyIsSet<7>() const;
template void hkArrayUtil::construct<hknpBodyCinfo>(hknpBodyCinfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkAabb>(hkAabb *, int, hkAabb const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpShapeInstance>(hknpShapeInstance *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkAabb>(hkAabb *, int, hkTrait::TraitBool<0>);
template PowerUtils::GridAdjacencyMapNode & std::forward<PowerUtils::GridAdjacencyMapNode &>(PowerUtils::GridAdjacencyMapNode &);
template PowerUtils::GridConnection const & std::forward<PowerUtils::GridConnection const &>(PowerUtils::GridConnection const &);
template hkVector4f & hkMatrix3f::getColumn<1>();
template hkVector4f & hkMatrix3f::getColumn<2>();
template hkSimdFloat32 const hkSimdFloat32::getConstant<18>();
template void hkAabbUtil::getVertex<1>(hkAabb const &, hkVector4f &);
template void hkAabbUtil::getVertex<2>(hkAabb const &, hkVector4f &);
template void hkAabbUtil::getVertex<3>(hkAabb const &, hkVector4f &);
template void hkAabbUtil::getVertex<4>(hkAabb const &, hkVector4f &);
template void hkAabbUtil::getVertex<5>(hkAabb const &, hkVector4f &);
template void hkAabbUtil::getVertex<6>(hkAabb const &, hkVector4f &);
template void hkAabbUtil::getVertex<7>(hkAabb const &, hkVector4f &);
template void hkAabbUtil::getVertex<0>(hkAabb const &, hkVector4f &);
template hkAabb const * hkAddByteOffsetConst<hkAabb>(hkAabb const *, __int64);
template hknpShapeInstance * hkAllocateStack<hknpShapeInstance>(int, char const *);
template hkAabb * hkAllocateStack<hkAabb>(int, char const *);
template void hkDeallocateStack<hknpShapeInstance>(hknpShapeInstance *, int);
template void hkDeallocateStack<hkAabb>(hkAabb *, int);
template hkSimdFloat32 const hkVector4f::horizontalMin<3>() const;
template unsigned int hkVector4f::isOk<3>() const;
template hkSimdFloat32 const hkVector4f::length<3, (hkMathAccuracyMode)1, (hkMathNegSqrtMode)1>() const;
template hkSimdFloat32 const hkVector4f::length<3>() const;
template hkSimdFloat32 const hkVector4f::lengthInverse<3, (hkMathAccuracyMode)1, (hkMathNegSqrtMode)1>() const;
template void hkMemUtil::memCpyOneAligned<128, 16>(void *, void const *);
template Workshop::DeletedItemInfo *&& std::move<Workshop::DeletedItemInfo *&>(Workshop::DeletedItemInfo *&);
template TESObjectREFR *&& std::move<TESObjectREFR *&>(TESObjectREFR *&);
template hknpBodyId && std::move<hknpBodyId &>(hknpBodyId &);
template void hkVector4f::normalize<3, (hkMathAccuracyMode)1, (hkMathNegSqrtMode)1>();
template void hkVector4f::normalize<3>();
template void hkVector4fComparison::set<2>();
template void hkVector4fComparison::set<4>();
template void hkVector4fComparison::set<5>();
template void hkVector4fComparison::set<6>();
template struct Emit<void (hkVector4f::*)(const hkSimdFloat32 &), &hkVector4f::setComponent<2>>;
template void hkVector4f::setConstant<33>();
template struct Emit<void (hkVector4f::*)(const hkVector4f &, const hkVector4f &), &hkVector4f::setSelect<1>>;
template void hkVector4f::setSelect<2>(hkVector4f const &, hkVector4f const &);
template struct Emit<void (hkVector4f::*)(const hkVector4f &, const hkVector4f &), &hkVector4f::setSelect<3>>;
template void hkVector4f::setSelect<4>(hkVector4f const &, hkVector4f const &);
template void hkVector4f::setSelect<5>(hkVector4f const &, hkVector4f const &);
template void hkVector4f::setSelect<6>(hkVector4f const &, hkVector4f const &);
template struct Emit<void (hkVector4f::*)(const hkVector4f &, const hkVector4f &), &hkVector4f::setSelect<7>>;
template struct Emit<void (hkVector4f::*)(const hkVector4f &, const hkVector4f &), &hkVector4f::setSelect<0>>;
template hkSimdFloat32 const hkSimdFloat32::sqrt<(hkMathAccuracyMode)1, (hkMathNegSqrtMode)1>() const;
template struct Emit<void (hkVector4f::*)(), &hkVector4f::zeroComponent<3>>;
template BSContainer::ArrayElementDeleter<Workshop::DeletedItemInfo>::ArrayElementDeleter();
template BSContainer::ArrayElementDeleter<PowerUtils::PowerGrid>::ArrayElementDeleter();
template BSContainer::ArrayElementDeleter<Workshop::WorkshopMenuNode>::ArrayElementDeleter();
template BSScrapArray<BGSLocation *>::BSScrapArray();
template BSScrapArray<TESObjectREFR *>::BSScrapArray(unsigned int);
template BSScrapArray<TESObjectREFR *>::BSScrapArray();
template BSScrapArray<BSTTuple<TESBoundObject *, unsigned int>>::BSScrapArray();
template BSScrapArray<BSTTuple<TESForm *, unsigned int>>::BSScrapArray(unsigned int);
template BSScrapArray<PowerUtils::GridConnection>::BSScrapArray();
template BSScrapArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::BSScrapArray();
template BSScrapArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>>::BSScrapArray();
template BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::BSTArray();
template BSTArray<Workshop::MatchingConnectPoint *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<Workshop::BuildableAreaEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<Workshop::ItemMovedEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<Workshop::ItemPlacedEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<Workshop::ItemRepairedEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<Workshop::ItemScrappedEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<Workshop::PlacementStatusEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<Workshop::PowerOffEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<Workshop::PowerOnEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<Workshop::WorkshopModeEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSLocation *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<TESObjectREFR *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<TESObjectREFR *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<Workshop::WorkshopMenuNode *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<hknpShape *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<BSTTuple<TESForm *, unsigned int>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<PowerUtils::GridConnection, BSScrapArrayAllocator>::BSTArray();
template BSTArray<PowerUtils::GridSaveLoadData, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<Workshop::MovingStackedItem, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<Workshop::DeletedItemInfo *>::BSTArrayConstIterator(Workshop::DeletedItemInfo *const *);
template BSTArrayConstIterator<Workshop::MatchingConnectPoint *>::BSTArrayConstIterator(Workshop::MatchingConnectPoint *const *);
template BSTArrayConstIterator<BSTEventSink<Workshop::BuildableAreaEvent> *>::BSTArrayConstIterator(BSTEventSink<Workshop::BuildableAreaEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<Workshop::ItemDestroyedEvent> *>::BSTArrayConstIterator(BSTEventSink<Workshop::ItemDestroyedEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<Workshop::ItemGrabbedEvent> *>::BSTArrayConstIterator(BSTEventSink<Workshop::ItemGrabbedEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<Workshop::ItemMovedEvent> *>::BSTArrayConstIterator(BSTEventSink<Workshop::ItemMovedEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<Workshop::ItemPlacedEvent> *>::BSTArrayConstIterator(BSTEventSink<Workshop::ItemPlacedEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<Workshop::ItemRepairedEvent> *>::BSTArrayConstIterator(BSTEventSink<Workshop::ItemRepairedEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<Workshop::ItemScrappedEvent> *>::BSTArrayConstIterator(BSTEventSink<Workshop::ItemScrappedEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<PickRefUpdateEvent> *>::BSTArrayConstIterator(BSTEventSink<PickRefUpdateEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<Workshop::PlacementStatusEvent> *>::BSTArrayConstIterator(BSTEventSink<Workshop::PlacementStatusEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<Workshop::PowerOffEvent> *>::BSTArrayConstIterator(BSTEventSink<Workshop::PowerOffEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<Workshop::PowerOnEvent> *>::BSTArrayConstIterator(BSTEventSink<Workshop::PowerOnEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<Workshop::WorkshopModeEvent> *>::BSTArrayConstIterator(BSTEventSink<Workshop::WorkshopModeEvent> *const *);
template BSTArrayConstIterator<ActorValueInfo *>::BSTArrayConstIterator(ActorValueInfo *const *);
template BSTArrayConstIterator<PowerUtils::PowerGrid *>::BSTArrayConstIterator(PowerUtils::PowerGrid *const *);
template BSTArrayConstIterator<PowerUtils::PowerGrid *>::BSTArrayConstIterator(BSTArrayConstIterator<PowerUtils::PowerGrid *> const &);
template BSTArrayConstIterator<TESObjectREFR *>::BSTArrayConstIterator(TESObjectREFR *const *);
template BSTArrayConstIterator<Workshop::WorkshopMenuNode *>::BSTArrayConstIterator(Workshop::WorkshopMenuNode *const *);
template BSTArrayConstIterator<hknpShape *>::BSTArrayConstIterator(hknpShape *const *);
template BSTArrayConstIterator<BSTTuple3<TESObjectREFR *, float, unsigned int>>::BSTArrayConstIterator(BSTTuple3<TESObjectREFR *, float, unsigned int> const *);
template BSTArrayConstIterator<BSTTuple<BGSLocationRefType *, unsigned int>>::BSTArrayConstIterator(BSTTuple<BGSLocationRefType *, unsigned int> const *);
template BSTArrayConstIterator<BSTTuple<TESBoundObject *, unsigned int>>::BSTArrayConstIterator(BSTTuple<TESBoundObject *, unsigned int> const *);
template BSTArrayConstIterator<BSTTuple<TESForm *, unsigned int>>::BSTArrayConstIterator(BSTTuple<TESForm *, unsigned int> const *);
template BSTArrayConstIterator<PowerUtils::GridConnection>::BSTArrayConstIterator(PowerUtils::GridConnection const *);
template BSTArrayConstIterator<PowerUtils::GridSaveLoadData>::BSTArrayConstIterator(PowerUtils::GridSaveLoadData const *);
template BSTArrayConstIterator<Workshop::MovingStackedItem>::BSTArrayConstIterator(Workshop::MovingStackedItem const *);
template BSTArrayConstIterator<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>>::BSTArrayConstIterator(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>> const *);
template BSTArrayConstIterator<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount> const *);
template BSTArrayConstIterator<NiPointer<TESObjectREFR>>::BSTArrayConstIterator(NiPointer<TESObjectREFR> const *);
template BSTArrayIterator<Workshop::DeletedItemInfo *>::BSTArrayIterator(Workshop::DeletedItemInfo **);
template BSTArrayIterator<Workshop::MatchingConnectPoint *>::BSTArrayIterator(Workshop::MatchingConnectPoint **);
template BSTArrayIterator<BSTEventSink<Workshop::BuildableAreaEvent> *>::BSTArrayIterator(BSTEventSink<Workshop::BuildableAreaEvent> **);
template BSTArrayIterator<BSTEventSink<Workshop::ItemDestroyedEvent> *>::BSTArrayIterator(BSTEventSink<Workshop::ItemDestroyedEvent> **);
template BSTArrayIterator<BSTEventSink<Workshop::ItemGrabbedEvent> *>::BSTArrayIterator(BSTEventSink<Workshop::ItemGrabbedEvent> **);
template BSTArrayIterator<BSTEventSink<Workshop::ItemMovedEvent> *>::BSTArrayIterator(BSTEventSink<Workshop::ItemMovedEvent> **);
template BSTArrayIterator<BSTEventSink<Workshop::ItemPlacedEvent> *>::BSTArrayIterator(BSTEventSink<Workshop::ItemPlacedEvent> **);
template BSTArrayIterator<BSTEventSink<Workshop::ItemRepairedEvent> *>::BSTArrayIterator(BSTEventSink<Workshop::ItemRepairedEvent> **);
template BSTArrayIterator<BSTEventSink<Workshop::ItemScrappedEvent> *>::BSTArrayIterator(BSTEventSink<Workshop::ItemScrappedEvent> **);
template BSTArrayIterator<BSTEventSink<PickRefUpdateEvent> *>::BSTArrayIterator(BSTEventSink<PickRefUpdateEvent> **);
template BSTArrayIterator<BSTEventSink<Workshop::PlacementStatusEvent> *>::BSTArrayIterator(BSTEventSink<Workshop::PlacementStatusEvent> **);
template BSTArrayIterator<BSTEventSink<Workshop::PowerOffEvent> *>::BSTArrayIterator(BSTEventSink<Workshop::PowerOffEvent> **);
template BSTArrayIterator<BSTEventSink<Workshop::PowerOnEvent> *>::BSTArrayIterator(BSTEventSink<Workshop::PowerOnEvent> **);
template BSTArrayIterator<BSTEventSink<Workshop::WorkshopModeEvent> *>::BSTArrayIterator(BSTEventSink<Workshop::WorkshopModeEvent> **);
template BSTArrayIterator<ActorValueInfo *>::BSTArrayIterator(ActorValueInfo **);
template BSTArrayIterator<PowerUtils::PowerGrid *>::BSTArrayIterator(PowerUtils::PowerGrid **);
template BSTArrayIterator<PowerUtils::PowerGrid *>::BSTArrayIterator(BSTArrayIterator<PowerUtils::PowerGrid *> const &);
template BSTArrayIterator<TESObjectREFR *>::BSTArrayIterator(TESObjectREFR **);
template BSTArrayIterator<Workshop::WorkshopMenuNode *>::BSTArrayIterator(Workshop::WorkshopMenuNode **);
template BSTArrayIterator<hknpShape *>::BSTArrayIterator(hknpShape **);
template BSTArrayIterator<BSTTuple3<TESObjectREFR *, float, unsigned int>>::BSTArrayIterator(BSTTuple3<TESObjectREFR *, float, unsigned int> *);
template BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>>::BSTArrayIterator(BSTTuple<TESBoundObject *, unsigned int> *);
template BSTArrayIterator<BSTTuple<TESForm *, unsigned int>>::BSTArrayIterator(BSTTuple<TESForm *, unsigned int> *);
template BSTArrayIterator<PowerUtils::GridConnection>::BSTArrayIterator(PowerUtils::GridConnection *);
template BSTArrayIterator<PowerUtils::GridSaveLoadData>::BSTArrayIterator(PowerUtils::GridSaveLoadData *);
template BSTArrayIterator<Workshop::MovingStackedItem>::BSTArrayIterator(Workshop::MovingStackedItem *);
template BSTArrayIterator<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>>::BSTArrayIterator(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>> *);
template BSTArrayIterator<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount> *);
template BSTArrayIterator<NiPointer<TESObjectREFR>>::BSTArrayIterator(NiPointer<TESObjectREFR> *);
template BSTBTree<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree(unsigned int);
template BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTreePolicy(unsigned int);
template BSTDefaultScatterTable<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *>::BSTDefaultScatterTable();
template BSTEventSource<Workshop::BuildableAreaEvent>::BSTEventSource();
template BSTEventSource<Workshop::ItemDestroyedEvent>::BSTEventSource();
template BSTEventSource<Workshop::ItemGrabbedEvent>::BSTEventSource();
template BSTEventSource<Workshop::ItemMovedEvent>::BSTEventSource();
template BSTEventSource<Workshop::ItemPlacedEvent>::BSTEventSource();
template BSTEventSource<Workshop::ItemRepairedEvent>::BSTEventSource();
template BSTEventSource<Workshop::ItemScrappedEvent>::BSTEventSource();
template BSTEventSource<PickRefUpdateEvent>::BSTEventSource();
template BSTEventSource<Workshop::PlacementStatusEvent>::BSTEventSource();
template BSTEventSource<Workshop::PowerOffEvent>::BSTEventSource();
template BSTEventSource<Workshop::PowerOnEvent>::BSTEventSource();
template BSTEventSource<Workshop::WorkshopModeEvent>::BSTEventSource();
template BSTHashMap<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, BSTDefaultScatterTable<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<TESObjectREFR *, TESObjectREFR *, BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *>>>::BSTHashMapBase();
template BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTScatterTable<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *>::BSTScatterTableDefaultKVStorage(unsigned int const &, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *const &);
template BSTScatterTableDefaultKVStorage<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *>::BSTScatterTableDefaultKVStorage(TESObjectREFR *const &, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *const &);
template BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *const &);
template BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, TESObjectREFR *const &, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *const &);
template BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>::BSTScatterTableEntry(BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy> *, PowerUtils::GridConnection const &, PowerUtils::GridConnection const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableKernel();
template BSTScrapSet<TESObjectREFR *>::BSTScrapSet(unsigned int);
template BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy>::BSTSet();
template BSTSetBase<BSTSetTraits<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::BSTSetBase();
template BSTSetKeyValuePolicy<PowerUtils::GridConnection, PowerUtils::GridConnection>::BSTSetKeyValuePolicy(PowerUtils::GridConnection const &, PowerUtils::GridConnection const &);
template BSTSmallArray<unsigned int, 4>::BSTSmallArray();
template BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSConnectPoint::Parent *);
template BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<VatsEffectTarget, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(VatsEffectTarget *);
template BSTTuple3<TESObjectREFR *, float, unsigned int>::BSTTuple3(TESObjectREFR *const &, float const &, unsigned int const &);
template BSTTuple<TESBoundObject *, unsigned int>::BSTTuple(TESBoundObject *const &, unsigned int const &);
template BSTTuple<TESBoundObject *, unsigned int>::BSTTuple(BSTTuple<TESBoundObject *, unsigned int> const &);
template BSTTuple<TESBoundObject *, unsigned int>::BSTTuple();
template BSTTuple<TESForm *, unsigned int>::BSTTuple(TESForm *const &, unsigned int const &);
template BSTTuple<TESObjectREFR *, float>::BSTTuple(TESObjectREFR *const &, float const &);
template NiPointer<PlayerCharacter>::NiPointer(NiPointer<PlayerCharacter> const &);
template std::allocator<std::_Func_class<BSContainer::ForEachResult, PowerUtils::GridAdjacencyMapNode &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator(std::allocator<std::_Func_class<BSContainer::ForEachResult, PowerUtils::GridAdjacencyMapNode &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>> const &);
template std::allocator<std::_Func_class<BSContainer::ForEachResult, PowerUtils::GridAdjacencyMapNode &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator();
template std::allocator<std::_Func_class<BSContainer::ForEachResult, PowerUtils::GridConnection const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator(std::allocator<std::_Func_class<BSContainer::ForEachResult, PowerUtils::GridConnection const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>> const &);
template std::allocator<std::_Func_class<BSContainer::ForEachResult, PowerUtils::GridConnection const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator();
template hkArray<hknpShapeInstance, hkContainerHeapAllocator>::hkArray();
template hkArray<hkAabb, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpShapeInstance>::hkArrayBase();
template hkArrayBase<hkAabb>::hkArrayBase();
template hkLocalArray<hknpShapeInstance>::hkLocalArray(int);
template hkLocalArray<hkAabb>::hkLocalArray(int);
template hkRefPtr<hknpBSWorld>::hkRefPtr();
template hkRefPtr<hknpPhysicsSystemData>::hkRefPtr(hknpPhysicsSystemData *);
template hkRefPtr<hknpTriangleShape>::hkRefPtr();
template hkRelArray<unsigned char>::hkRelArray();
template hkRelArray<hknpConvexPolytopeShape::Face>::hkRelArray();
template hkRelArray<hkVector4f>::hkRelArray();
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> const *);
#endif
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const *);
#endif
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy> const *);
#endif
template BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(TESObjectREFR **, BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(bhkNPCollisionObject **, BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(PowerUtils::GridSaveLoadData *, BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(hknpBodyId *, BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::Iterator(BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> const *);
#endif
template BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::~BSTArray();
template BSTArray<Workshop::MatchingConnectPoint *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<Workshop::BuildableAreaEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<Workshop::ItemMovedEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<Workshop::ItemPlacedEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<Workshop::ItemRepairedEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<Workshop::ItemScrappedEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<Workshop::PlacementStatusEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<Workshop::PowerOffEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<Workshop::PowerOnEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<Workshop::WorkshopModeEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BGSLocation *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<TESObjectREFR *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<Workshop::WorkshopMenuNode *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<hknpShape *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTTuple<TESForm *, unsigned int>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<PowerUtils::GridConnection, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<PowerUtils::GridSaveLoadData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<Workshop::MovingStackedItem, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<Workshop::DeletedItemInfo *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<Workshop::MatchingConnectPoint *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<Workshop::BuildableAreaEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<Workshop::ItemDestroyedEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<Workshop::ItemGrabbedEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<Workshop::ItemMovedEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<Workshop::ItemPlacedEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<Workshop::ItemRepairedEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<Workshop::ItemScrappedEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<PickRefUpdateEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<Workshop::PlacementStatusEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<Workshop::PowerOffEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<Workshop::PowerOnEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<Workshop::WorkshopModeEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<ActorValueInfo *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<PowerUtils::PowerGrid *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<TESObjectREFR *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<Workshop::WorkshopMenuNode *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<hknpShape *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple3<TESObjectREFR *, float, unsigned int>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<BGSLocationRefType *, unsigned int>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<TESBoundObject *, unsigned int>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<TESForm *, unsigned int>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<PowerUtils::GridConnection>::~BSTArrayConstIterator();
template BSTArrayConstIterator<PowerUtils::GridSaveLoadData>::~BSTArrayConstIterator();
template BSTArrayConstIterator<Workshop::MovingStackedItem>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<NiPointer<TESObjectREFR>>::~BSTArrayConstIterator();
template BSTArrayIterator<Workshop::DeletedItemInfo *>::~BSTArrayIterator();
template BSTArrayIterator<Workshop::MatchingConnectPoint *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<Workshop::BuildableAreaEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<Workshop::ItemDestroyedEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<Workshop::ItemGrabbedEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<Workshop::ItemMovedEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<Workshop::ItemPlacedEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<Workshop::ItemRepairedEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<Workshop::ItemScrappedEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<PickRefUpdateEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<Workshop::PlacementStatusEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<Workshop::PowerOffEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<Workshop::PowerOnEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<Workshop::WorkshopModeEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<ActorValueInfo *>::~BSTArrayIterator();
template BSTArrayIterator<PowerUtils::PowerGrid *>::~BSTArrayIterator();
template BSTArrayIterator<TESObjectREFR *>::~BSTArrayIterator();
template BSTArrayIterator<Workshop::WorkshopMenuNode *>::~BSTArrayIterator();
template BSTArrayIterator<hknpShape *>::~BSTArrayIterator();
template BSTArrayIterator<BSTTuple3<TESObjectREFR *, float, unsigned int>>::~BSTArrayIterator();
template BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>>::~BSTArrayIterator();
template BSTArrayIterator<BSTTuple<TESForm *, unsigned int>>::~BSTArrayIterator();
template BSTArrayIterator<PowerUtils::GridConnection>::~BSTArrayIterator();
template BSTArrayIterator<PowerUtils::GridSaveLoadData>::~BSTArrayIterator();
template BSTArrayIterator<Workshop::MovingStackedItem>::~BSTArrayIterator();
template BSTArrayIterator<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>>::~BSTArrayIterator();
template BSTArrayIterator<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayIterator();
template BSTArrayIterator<NiPointer<TESObjectREFR>>::~BSTArrayIterator();
template BSTDefaultScatterTable<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *>::~BSTDefaultScatterTable();
template BSTEventSink<Bleedout::Event>::~BSTEventSink();
template BSTEventSink<LocationLinked::Event>::~BSTEventSink();
template BSTEventSink<TESHarvestEvent::ItemHarvested>::~BSTEventSink();
template BSTEventSink<TESDestructionStageChangedEvent>::~BSTEventSink();
template BSTEventSink<TESOpenCloseEvent>::~BSTEventSink();
template BSTEventSource<PickRefUpdateEvent>::~BSTEventSource();
template BSTHashMap<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, BSTDefaultScatterTable<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *>>>::~BSTHashMapBase();
template BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTScatterTable<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableKernel();
template BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy>::~BSTSet();
template BSTSetBase<BSTSetTraits<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::~BSTSetBase();
template BSTSetKeyValuePolicy<PowerUtils::GridConnection, PowerUtils::GridConnection>::~BSTSetKeyValuePolicy();
template BSTSmallArray<unsigned int, 4>::~BSTSmallArray();
template NiPointer<PlayerCharacter>::~NiPointer();
template std::_Func_base<BSContainer::ForEachResult, PowerUtils::GridAdjacencyMapNode &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base();
template std::_Func_base<BSContainer::ForEachResult, PowerUtils::GridConnection const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base();
template std::_Func_class<BSContainer::ForEachResult, PowerUtils::GridAdjacencyMapNode &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class();
template std::_Func_class<BSContainer::ForEachResult, PowerUtils::GridConnection const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class();
template std::function<BSContainer::ForEachResult (PowerUtils::GridAdjacencyMapNode &)>::~function();
template std::function<BSContainer::ForEachResult (PowerUtils::GridConnection const &)>::~function();
template hkArray<hknpShapeInstance, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkAabb, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpShapeInstance>::~hkArrayBase();
template hkArrayBase<hkAabb>::~hkArrayBase();
template hkLocalArray<hknpShapeInstance>::~hkLocalArray();
template hkLocalArray<hkAabb>::~hkLocalArray();
template hkRefPtr<hknpShape const>::~hkRefPtr();
template hkRefPtr<hknpBSWorld>::~hkRefPtr();
template hkRefPtr<hknpPhysicsSystemData>::~hkRefPtr();
template hkRefPtr<hknpTriangleShape>::~hkRefPtr();
template hkRelArray<unsigned char>::~hkRelArray();
template hkRelArray<hknpConvexPolytopeShape::Face>::~hkRelArray();
template hkRelArray<hkVector4f>::~hkRelArray();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTScatterTableBase<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::~ConstIterator();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::~Iterator();
template BSTArrayIterator<PowerUtils::PowerGrid *> const & BSTArrayIterator<PowerUtils::PowerGrid *>::operator=(BSTArrayIterator<PowerUtils::PowerGrid *> const &);
template BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> const & BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>::operator=(BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> const &);
template BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSConnectPoint::Parent *);
template BSTTuple<TESBoundObject *, unsigned int> & BSTTuple<TESBoundObject *, unsigned int>::operator=(BSTTuple<TESBoundObject *, unsigned int> const &);
template void hkPadSpu<char *>::operator=(char *);
template void hkRefPtr<hknpPhysicsSystemData>::operator=(hknpPhysicsSystemData *);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const & BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::operator=(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor::operator=(PowerUtils::GridConnection const &);
template bool BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<Workshop::DeletedItemInfo *>::operator!=(BSTArrayConstIterator<Workshop::DeletedItemInfo *> const &) const;
template bool BSTArrayConstIterator<Workshop::MatchingConnectPoint *>::operator!=(BSTArrayConstIterator<Workshop::MatchingConnectPoint *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<Workshop::BuildableAreaEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<Workshop::BuildableAreaEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<Workshop::ItemDestroyedEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<Workshop::ItemDestroyedEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<Workshop::ItemGrabbedEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<Workshop::ItemGrabbedEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<Workshop::ItemMovedEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<Workshop::ItemMovedEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<Workshop::ItemPlacedEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<Workshop::ItemPlacedEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<Workshop::ItemRepairedEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<Workshop::ItemRepairedEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<Workshop::ItemScrappedEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<Workshop::ItemScrappedEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<PickRefUpdateEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<PickRefUpdateEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<Workshop::PlacementStatusEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<Workshop::PlacementStatusEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<Workshop::PowerOffEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<Workshop::PowerOffEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<Workshop::PowerOnEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<Workshop::PowerOnEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<Workshop::WorkshopModeEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<Workshop::WorkshopModeEvent> *> const &) const;
template bool BSTArrayConstIterator<ActorValueInfo *>::operator!=(BSTArrayConstIterator<ActorValueInfo *> const &) const;
template bool BSTArrayConstIterator<PowerUtils::PowerGrid *>::operator!=(BSTArrayConstIterator<PowerUtils::PowerGrid *> const &) const;
template bool BSTArrayConstIterator<TESObjectREFR *>::operator!=(BSTArrayConstIterator<TESObjectREFR *> const &) const;
template bool BSTArrayConstIterator<Workshop::WorkshopMenuNode *>::operator!=(BSTArrayConstIterator<Workshop::WorkshopMenuNode *> const &) const;
template bool BSTArrayConstIterator<hknpShape *>::operator!=(BSTArrayConstIterator<hknpShape *> const &) const;
template bool BSTArrayConstIterator<BSTTuple3<TESObjectREFR *, float, unsigned int>>::operator!=(BSTArrayConstIterator<BSTTuple3<TESObjectREFR *, float, unsigned int>> const &) const;
template bool BSTArrayConstIterator<BSTTuple<BGSLocationRefType *, unsigned int>>::operator!=(BSTArrayConstIterator<BSTTuple<BGSLocationRefType *, unsigned int>> const &) const;
template bool BSTArrayConstIterator<BSTTuple<TESBoundObject *, unsigned int>>::operator!=(BSTArrayConstIterator<BSTTuple<TESBoundObject *, unsigned int>> const &) const;
template bool BSTArrayConstIterator<BSTTuple<TESForm *, unsigned int>>::operator!=(BSTArrayConstIterator<BSTTuple<TESForm *, unsigned int>> const &) const;
template bool BSTArrayConstIterator<PowerUtils::GridConnection>::operator!=(BSTArrayConstIterator<PowerUtils::GridConnection> const &) const;
template bool BSTArrayConstIterator<PowerUtils::GridSaveLoadData>::operator!=(BSTArrayConstIterator<PowerUtils::GridSaveLoadData> const &) const;
template bool BSTArrayConstIterator<Workshop::MovingStackedItem>::operator!=(BSTArrayConstIterator<Workshop::MovingStackedItem> const &) const;
template bool BSTArrayConstIterator<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>>::operator!=(BSTArrayConstIterator<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>> const &) const;
template bool BSTArrayConstIterator<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>>::operator!=(BSTArrayConstIterator<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>> const &) const;
template bool BSTArrayConstIterator<NiPointer<TESObjectREFR>>::operator!=(BSTArrayConstIterator<NiPointer<TESObjectREFR>> const &) const;
template bool NiPointer<TESObjectREFR>::operator!=(NiPointer<TESObjectREFR> const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator const &) const;
template bool BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BSTEventSink<Workshop::BuildableAreaEvent> *const & BSTArray<BSTEventSink<Workshop::BuildableAreaEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<Workshop::ItemDestroyedEvent> *const & BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<Workshop::ItemGrabbedEvent> *const & BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<Workshop::ItemMovedEvent> *const & BSTArray<BSTEventSink<Workshop::ItemMovedEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<Workshop::ItemPlacedEvent> *const & BSTArray<BSTEventSink<Workshop::ItemPlacedEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<Workshop::ItemRepairedEvent> *const & BSTArray<BSTEventSink<Workshop::ItemRepairedEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<Workshop::ItemScrappedEvent> *const & BSTArray<BSTEventSink<Workshop::ItemScrappedEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<PickRefUpdateEvent> *const & BSTArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<Workshop::PlacementStatusEvent> *const & BSTArray<BSTEventSink<Workshop::PlacementStatusEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<Workshop::PowerOffEvent> *const & BSTArray<BSTEventSink<Workshop::PowerOffEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<Workshop::PowerOnEvent> *const & BSTArray<BSTEventSink<Workshop::PowerOnEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<Workshop::WorkshopModeEvent> *const & BSTArray<BSTEventSink<Workshop::WorkshopModeEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSLocation *const & BSTArray<BGSLocation *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template PowerUtils::PowerGrid *const & BSTArray<PowerUtils::PowerGrid *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template TESObjectREFR *& BSTArray<TESObjectREFR *, BSScrapArrayAllocator>::operator[](unsigned int);
template TESObjectREFR *const & BSTArray<TESObjectREFR *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template TESObjectREFR *const & BSTArray<TESObjectREFR *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template Workshop::WorkshopMenuNode *& BSTArray<Workshop::WorkshopMenuNode *, BSTArrayHeapAllocator>::operator[](unsigned int);
template Workshop::WorkshopMenuNode *const & BSTArray<Workshop::WorkshopMenuNode *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bhkNPCollisionObject *& BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>::operator[](unsigned int);
template bhkNPCollisionObject *const & BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template hknpShape *& BSTArray<hknpShape *, BSTArrayHeapAllocator>::operator[](unsigned int);
template hknpShape *const & BSTArray<hknpShape *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTTuple<TESBoundObject *, unsigned int> & BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::operator[](unsigned int);
template PowerUtils::GridConnection const & BSTArray<PowerUtils::GridConnection, BSScrapArrayAllocator>::operator[](unsigned int) const;
template PowerUtils::GridSaveLoadData & BSTArray<PowerUtils::GridSaveLoadData, BSTArrayHeapAllocator>::operator[](unsigned int);
template Workshop::MovingStackedItem const & BSTArray<Workshop::MovingStackedItem, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template SpecialRefData const & BSTArray<SpecialRefData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template hkAabb & hkArrayBase<hkAabb>::operator[](int);
template hknpConvexPolytopeShape::Face const & hkRelArray<hknpConvexPolytopeShape::Face>::operator[](int) const;
template hkVector4f const & hkRelArray<hkVector4f>::operator[](int) const;
template hkcdVertex & hkRelArray<hkcdVertex>::operator[](int);
template struct EmitConversion<hkPadSpu<hknpCollisionFilter *>, hknpCollisionFilter *>;
template struct EmitConversion<hkRefPtr<hknpCollisionFilter>, hknpCollisionFilter *>;
template struct EmitConversion<hkRefPtr<hknpPhysicsSystemData>, hknpPhysicsSystemData *>;
template struct EmitConversion<hkRefPtr<hknpTriangleShape>, hknpTriangleShape *>;
template bhkNPCollisionObject * NiPointer<bhkNPCollisionObject>::operator->() const;
template hknpCollisionFilter * hkPadSpu<hknpCollisionFilter *>::operator->() const;
template Workshop::DeletedItemInfo *const & BSTArrayConstIterator<Workshop::DeletedItemInfo *>::operator*() const;
template PowerUtils::PowerGrid *const & BSTArrayConstIterator<PowerUtils::PowerGrid *>::operator*() const;
template TESObjectREFR *const & BSTArrayConstIterator<TESObjectREFR *>::operator*() const;
template bhkNPCollisionObject *const & BSTArrayConstIterator<bhkNPCollisionObject *>::operator*() const;
template BSTTuple<BGSLocationRefType *, unsigned int> const & BSTArrayConstIterator<BSTTuple<BGSLocationRefType *, unsigned int>>::operator*() const;
template BSTTuple<TESBoundObject *, unsigned int> const & BSTArrayConstIterator<BSTTuple<TESBoundObject *, unsigned int>>::operator*() const;
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const & BSTArrayConstIterator<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::operator*() const;
template BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount> const & BSTArrayConstIterator<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template Workshop::DeletedItemInfo *& BSTArrayIterator<Workshop::DeletedItemInfo *>::operator*() const;
template Workshop::MatchingConnectPoint *& BSTArrayIterator<Workshop::MatchingConnectPoint *>::operator*() const;
template BSTEventSink<Workshop::BuildableAreaEvent> *& BSTArrayIterator<BSTEventSink<Workshop::BuildableAreaEvent> *>::operator*() const;
template BSTEventSink<Workshop::ItemDestroyedEvent> *& BSTArrayIterator<BSTEventSink<Workshop::ItemDestroyedEvent> *>::operator*() const;
template BSTEventSink<Workshop::ItemGrabbedEvent> *& BSTArrayIterator<BSTEventSink<Workshop::ItemGrabbedEvent> *>::operator*() const;
template BSTEventSink<Workshop::ItemMovedEvent> *& BSTArrayIterator<BSTEventSink<Workshop::ItemMovedEvent> *>::operator*() const;
template BSTEventSink<Workshop::ItemPlacedEvent> *& BSTArrayIterator<BSTEventSink<Workshop::ItemPlacedEvent> *>::operator*() const;
template BSTEventSink<Workshop::ItemRepairedEvent> *& BSTArrayIterator<BSTEventSink<Workshop::ItemRepairedEvent> *>::operator*() const;
template BSTEventSink<Workshop::ItemScrappedEvent> *& BSTArrayIterator<BSTEventSink<Workshop::ItemScrappedEvent> *>::operator*() const;
template BSTEventSink<PickRefUpdateEvent> *& BSTArrayIterator<BSTEventSink<PickRefUpdateEvent> *>::operator*() const;
template BSTEventSink<Workshop::PlacementStatusEvent> *& BSTArrayIterator<BSTEventSink<Workshop::PlacementStatusEvent> *>::operator*() const;
template BSTEventSink<Workshop::PowerOffEvent> *& BSTArrayIterator<BSTEventSink<Workshop::PowerOffEvent> *>::operator*() const;
template BSTEventSink<Workshop::PowerOnEvent> *& BSTArrayIterator<BSTEventSink<Workshop::PowerOnEvent> *>::operator*() const;
template BSTEventSink<Workshop::WorkshopModeEvent> *& BSTArrayIterator<BSTEventSink<Workshop::WorkshopModeEvent> *>::operator*() const;
template ActorValueInfo *& BSTArrayIterator<ActorValueInfo *>::operator*() const;
template PowerUtils::PowerGrid *& BSTArrayIterator<PowerUtils::PowerGrid *>::operator*() const;
template TESObjectREFR *& BSTArrayIterator<TESObjectREFR *>::operator*() const;
template Workshop::WorkshopMenuNode *& BSTArrayIterator<Workshop::WorkshopMenuNode *>::operator*() const;
template hknpShape *& BSTArrayIterator<hknpShape *>::operator*() const;
template BSTTuple3<TESObjectREFR *, float, unsigned int> & BSTArrayIterator<BSTTuple3<TESObjectREFR *, float, unsigned int>>::operator*() const;
template BSTTuple<TESBoundObject *, unsigned int> & BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>>::operator*() const;
template BSTTuple<TESForm *, unsigned int> & BSTArrayIterator<BSTTuple<TESForm *, unsigned int>>::operator*() const;
template PowerUtils::GridConnection & BSTArrayIterator<PowerUtils::GridConnection>::operator*() const;
template PowerUtils::GridSaveLoadData & BSTArrayIterator<PowerUtils::GridSaveLoadData>::operator*() const;
template Workshop::MovingStackedItem & BSTArrayIterator<Workshop::MovingStackedItem>::operator*() const;
template BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>> & BSTArrayIterator<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>>::operator*() const;
template BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount> & BSTArrayIterator<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template NiPointer<TESObjectREFR> & BSTArrayIterator<NiPointer<TESObjectREFR>>::operator*() const;
template PlayerCharacter & NiPointer<PlayerCharacter>::operator*() const;
template TESObjectREFR *& BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template bhkNPCollisionObject *& BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template PowerUtils::GridSaveLoadData & BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template hknpBodyId & BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTArrayConstIterator<Workshop::DeletedItemInfo *> & BSTArrayConstIterator<Workshop::DeletedItemInfo *>::operator++();
template BSTArrayConstIterator<PowerUtils::PowerGrid *> & BSTArrayConstIterator<PowerUtils::PowerGrid *>::operator++();
template BSTArrayConstIterator<TESObjectREFR *> & BSTArrayConstIterator<TESObjectREFR *>::operator++();
template BSTArrayConstIterator<bhkNPCollisionObject *> & BSTArrayConstIterator<bhkNPCollisionObject *>::operator++();
template BSTArrayConstIterator<BSTTuple<BGSLocationRefType *, unsigned int>> & BSTArrayConstIterator<BSTTuple<BGSLocationRefType *, unsigned int>>::operator++();
template BSTArrayConstIterator<BSTTuple<TESBoundObject *, unsigned int>> & BSTArrayConstIterator<BSTTuple<TESBoundObject *, unsigned int>>::operator++();
template BSTArrayConstIterator<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> & BSTArrayConstIterator<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::operator++();
template BSTArrayConstIterator<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>> & BSTArrayConstIterator<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>>::operator++();
template BSTArrayIterator<Workshop::DeletedItemInfo *> & BSTArrayIterator<Workshop::DeletedItemInfo *>::operator++();
template BSTArrayIterator<Workshop::MatchingConnectPoint *> & BSTArrayIterator<Workshop::MatchingConnectPoint *>::operator++();
template BSTArrayIterator<BSTEventSink<Workshop::BuildableAreaEvent> *> & BSTArrayIterator<BSTEventSink<Workshop::BuildableAreaEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<Workshop::ItemDestroyedEvent> *> & BSTArrayIterator<BSTEventSink<Workshop::ItemDestroyedEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<Workshop::ItemGrabbedEvent> *> & BSTArrayIterator<BSTEventSink<Workshop::ItemGrabbedEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<Workshop::ItemMovedEvent> *> & BSTArrayIterator<BSTEventSink<Workshop::ItemMovedEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<Workshop::ItemPlacedEvent> *> & BSTArrayIterator<BSTEventSink<Workshop::ItemPlacedEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<Workshop::ItemRepairedEvent> *> & BSTArrayIterator<BSTEventSink<Workshop::ItemRepairedEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<Workshop::ItemScrappedEvent> *> & BSTArrayIterator<BSTEventSink<Workshop::ItemScrappedEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<PickRefUpdateEvent> *> & BSTArrayIterator<BSTEventSink<PickRefUpdateEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<Workshop::PlacementStatusEvent> *> & BSTArrayIterator<BSTEventSink<Workshop::PlacementStatusEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<Workshop::PowerOffEvent> *> & BSTArrayIterator<BSTEventSink<Workshop::PowerOffEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<Workshop::PowerOnEvent> *> & BSTArrayIterator<BSTEventSink<Workshop::PowerOnEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<Workshop::WorkshopModeEvent> *> & BSTArrayIterator<BSTEventSink<Workshop::WorkshopModeEvent> *>::operator++();
template BSTArrayIterator<ActorValueInfo *> & BSTArrayIterator<ActorValueInfo *>::operator++();
template BSTArrayIterator<PowerUtils::PowerGrid *> & BSTArrayIterator<PowerUtils::PowerGrid *>::operator++();
template BSTArrayIterator<TESObjectREFR *> & BSTArrayIterator<TESObjectREFR *>::operator++();
template BSTArrayIterator<Workshop::WorkshopMenuNode *> & BSTArrayIterator<Workshop::WorkshopMenuNode *>::operator++();
template BSTArrayIterator<hknpShape *> & BSTArrayIterator<hknpShape *>::operator++();
template BSTArrayIterator<BSTTuple3<TESObjectREFR *, float, unsigned int>> & BSTArrayIterator<BSTTuple3<TESObjectREFR *, float, unsigned int>>::operator++();
template BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>> & BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>>::operator++();
template BSTArrayIterator<BSTTuple<TESForm *, unsigned int>> & BSTArrayIterator<BSTTuple<TESForm *, unsigned int>>::operator++();
template BSTArrayIterator<PowerUtils::GridConnection> & BSTArrayIterator<PowerUtils::GridConnection>::operator++();
template BSTArrayIterator<PowerUtils::GridSaveLoadData> & BSTArrayIterator<PowerUtils::GridSaveLoadData>::operator++();
template BSTArrayIterator<Workshop::MovingStackedItem> & BSTArrayIterator<Workshop::MovingStackedItem>::operator++();
template BSTArrayIterator<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>> & BSTArrayIterator<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>>::operator++();
template BSTArrayIterator<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>> & BSTArrayIterator<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>>::operator++();
template BSTArrayIterator<NiPointer<TESObjectREFR>> & BSTArrayIterator<NiPointer<TESObjectREFR>>::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator++();
template BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const & BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::operator++();
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<Workshop::DeletedItemInfo>::operator()(Workshop::DeletedItemInfo *);
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<PowerUtils::PowerGrid>::operator()(PowerUtils::PowerGrid *);
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<Workshop::WorkshopMenuNode>::operator()(Workshop::WorkshopMenuNode *);
template bool ArrayEqualFunctor<BSTEventSink<Workshop::BuildableAreaEvent> *, BSTEventSink<Workshop::BuildableAreaEvent> *>::operator()(BSTEventSink<Workshop::BuildableAreaEvent> *const &, BSTEventSink<Workshop::BuildableAreaEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<Workshop::ItemDestroyedEvent> *, BSTEventSink<Workshop::ItemDestroyedEvent> *>::operator()(BSTEventSink<Workshop::ItemDestroyedEvent> *const &, BSTEventSink<Workshop::ItemDestroyedEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<Workshop::ItemGrabbedEvent> *, BSTEventSink<Workshop::ItemGrabbedEvent> *>::operator()(BSTEventSink<Workshop::ItemGrabbedEvent> *const &, BSTEventSink<Workshop::ItemGrabbedEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<Workshop::ItemMovedEvent> *, BSTEventSink<Workshop::ItemMovedEvent> *>::operator()(BSTEventSink<Workshop::ItemMovedEvent> *const &, BSTEventSink<Workshop::ItemMovedEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<Workshop::ItemPlacedEvent> *, BSTEventSink<Workshop::ItemPlacedEvent> *>::operator()(BSTEventSink<Workshop::ItemPlacedEvent> *const &, BSTEventSink<Workshop::ItemPlacedEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<Workshop::ItemRepairedEvent> *, BSTEventSink<Workshop::ItemRepairedEvent> *>::operator()(BSTEventSink<Workshop::ItemRepairedEvent> *const &, BSTEventSink<Workshop::ItemRepairedEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<Workshop::ItemScrappedEvent> *, BSTEventSink<Workshop::ItemScrappedEvent> *>::operator()(BSTEventSink<Workshop::ItemScrappedEvent> *const &, BSTEventSink<Workshop::ItemScrappedEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<PickRefUpdateEvent> *, BSTEventSink<PickRefUpdateEvent> *>::operator()(BSTEventSink<PickRefUpdateEvent> *const &, BSTEventSink<PickRefUpdateEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<Workshop::PlacementStatusEvent> *, BSTEventSink<Workshop::PlacementStatusEvent> *>::operator()(BSTEventSink<Workshop::PlacementStatusEvent> *const &, BSTEventSink<Workshop::PlacementStatusEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<Workshop::PowerOffEvent> *, BSTEventSink<Workshop::PowerOffEvent> *>::operator()(BSTEventSink<Workshop::PowerOffEvent> *const &, BSTEventSink<Workshop::PowerOffEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<Workshop::PowerOnEvent> *, BSTEventSink<Workshop::PowerOnEvent> *>::operator()(BSTEventSink<Workshop::PowerOnEvent> *const &, BSTEventSink<Workshop::PowerOnEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<Workshop::WorkshopModeEvent> *, BSTEventSink<Workshop::WorkshopModeEvent> *>::operator()(BSTEventSink<Workshop::WorkshopModeEvent> *const &, BSTEventSink<Workshop::WorkshopModeEvent> *const &) const;
template bool ArrayEqualFunctor<BGSLocation *, BGSLocation *>::operator()(BGSLocation *const &, BGSLocation *const &) const;
template bool ArrayEqualFunctor<PowerUtils::PowerGrid *, PowerUtils::PowerGrid *>::operator()(PowerUtils::PowerGrid *const &, PowerUtils::PowerGrid *const &) const;
template bool ArrayEqualFunctor<TESObjectREFR *, TESObjectREFR *>::operator()(TESObjectREFR *const &, TESObjectREFR *const &) const;
template bool ArrayEqualFunctor<TESObjectREFR *, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>>::operator()(TESObjectREFR *const &, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>> const &) const;
template bool ArrayEqualFunctor<hknpBodyId, hknpBodyId>::operator()(hknpBodyId const &, hknpBodyId const &) const;
template BSContainer::ForEachResult BSContainer::HashMapDeleter<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *>::operator()(unsigned int const &, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *);
template BSContainer::ForEachResult std::_Func_class<BSContainer::ForEachResult, PowerUtils::GridAdjacencyMapNode &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(PowerUtils::GridAdjacencyMapNode &) const;
template BSContainer::ForEachResult std::_Func_class<BSContainer::ForEachResult, PowerUtils::GridConnection const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(PowerUtils::GridConnection const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(unsigned int const &, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::AlwaysMatchFunctor::operator()(PowerUtils::GridConnection const &, PowerUtils::GridConnection const &) const;
template void BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(unsigned int const &);
template unsigned int BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::Add(unsigned int const &);
template unsigned int BSTArray<Workshop::DeletedItemInfo *, BSTArrayHeapAllocator>::Add(Workshop::DeletedItemInfo *&&);
template unsigned int BSTArray<Workshop::MatchingConnectPoint *, BSTArrayHeapAllocator>::Add(Workshop::MatchingConnectPoint *const &);
template unsigned int BSTArray<BSTEventSink<Workshop::BuildableAreaEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<Workshop::BuildableAreaEvent> *const &);
template unsigned int BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<Workshop::ItemDestroyedEvent> *const &);
template unsigned int BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<Workshop::ItemGrabbedEvent> *const &);
template unsigned int BSTArray<BSTEventSink<Workshop::ItemMovedEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<Workshop::ItemMovedEvent> *const &);
template unsigned int BSTArray<BSTEventSink<Workshop::ItemPlacedEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<Workshop::ItemPlacedEvent> *const &);
template unsigned int BSTArray<BSTEventSink<Workshop::ItemRepairedEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<Workshop::ItemRepairedEvent> *const &);
template unsigned int BSTArray<BSTEventSink<Workshop::ItemScrappedEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<Workshop::ItemScrappedEvent> *const &);
template unsigned int BSTArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<PickRefUpdateEvent> *const &);
template unsigned int BSTArray<BSTEventSink<Workshop::PlacementStatusEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<Workshop::PlacementStatusEvent> *const &);
template unsigned int BSTArray<BSTEventSink<Workshop::PowerOffEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<Workshop::PowerOffEvent> *const &);
template unsigned int BSTArray<BSTEventSink<Workshop::PowerOnEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<Workshop::PowerOnEvent> *const &);
template unsigned int BSTArray<BSTEventSink<Workshop::WorkshopModeEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<Workshop::WorkshopModeEvent> *const &);
template unsigned int BSTArray<PowerUtils::PowerGrid *, BSTArrayHeapAllocator>::Add(PowerUtils::PowerGrid *const &);
template unsigned int BSTArray<TESObjectREFR *, BSScrapArrayAllocator>::Add(TESObjectREFR *const &);
template unsigned int BSTArray<Workshop::WorkshopMenuNode *, BSTArrayHeapAllocator>::Add(Workshop::WorkshopMenuNode *const &);
template unsigned int BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>::Add(bhkNPCollisionObject *const &);
template unsigned int BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::Add(BSTTuple<TESBoundObject *, unsigned int> const &);
template unsigned int BSTArray<PowerUtils::GridConnection, BSScrapArrayAllocator>::Add(PowerUtils::GridConnection const &);
template unsigned int BSTArray<Workshop::MovingStackedItem, BSTArrayHeapAllocator>::Add(Workshop::MovingStackedItem const &);
template unsigned int BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSScrapArrayAllocator>::Add(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template unsigned int BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>, BSScrapArrayAllocator>::Add(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>> const &);
template unsigned int BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::Add(TESObjectREFR *&&);
template unsigned int BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::Add(TESObjectREFR *const &);
template unsigned int BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32>::Add(PowerUtils::GridSaveLoadData const &);
template unsigned int BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Add(hknpBodyId &&);
template unsigned int BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Add(hknpBodyId const &);
template bool BSTScrapSet<unsigned int>::AddElement(unsigned int const &);
template bool BSTSetBase<BSTSetTraits<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::AddElement(PowerUtils::GridConnection const &);
template unsigned int BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::AddUninitialized();
template unsigned int BSTArray<Workshop::DeletedItemInfo *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<Workshop::MatchingConnectPoint *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<Workshop::BuildableAreaEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<Workshop::ItemMovedEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<Workshop::ItemPlacedEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<Workshop::ItemRepairedEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<Workshop::ItemScrappedEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<Workshop::PlacementStatusEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<Workshop::PowerOffEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<Workshop::PowerOnEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<Workshop::WorkshopModeEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<PowerUtils::PowerGrid *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<TESObjectREFR *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<Workshop::WorkshopMenuNode *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<TESForm *, unsigned int>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<PowerUtils::GridConnection, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<Workshop::MovingStackedItem, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>, BSScrapArrayAllocator>::AddUninitialized();
template BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>::Allocate(unsigned int) const;
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, BSTDefaultScatterTable<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *>>>::Begin();
template BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template BSTScatterTableBase<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::BeginImpl() const;
template struct Emit<float (*)(float), &ClampAngle>;
template void BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::Clear(bool);
template void BSTArray<Workshop::MatchingConnectPoint *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<Workshop::BuildableAreaEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<Workshop::ItemMovedEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<Workshop::ItemPlacedEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<Workshop::ItemRepairedEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<Workshop::ItemScrappedEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<Workshop::PlacementStatusEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<Workshop::PowerOffEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<Workshop::PowerOnEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<Workshop::WorkshopModeEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSLocation *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<TESObjectREFR *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<Workshop::WorkshopMenuNode *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<hknpShape *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<TESForm *, unsigned int>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<PowerUtils::GridConnection, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<PowerUtils::GridSaveLoadData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<Workshop::MovingStackedItem, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, BSTDefaultScatterTable<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *>>>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *>>>::Clear(bool);
template void BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTScrapSet<unsigned int>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTArray<TESObjectREFR *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<hknpShape *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, TESObjectREFR *const &, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::ConstructEntry(BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy> *, PowerUtils::GridConnection const &, PowerUtils::GridConnection const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>::Deallocate(BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::DestructEntry(BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy> *);
template void BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<Workshop::MatchingConnectPoint *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Workshop::BuildableAreaEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Workshop::ItemMovedEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Workshop::ItemPlacedEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Workshop::ItemRepairedEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Workshop::ItemScrappedEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Workshop::PlacementStatusEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Workshop::PowerOffEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Workshop::PowerOnEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Workshop::WorkshopModeEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSLocation *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESObjectREFR *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<Workshop::WorkshopMenuNode *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<hknpShape *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<TESForm *, unsigned int>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<PowerUtils::GridConnection, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<PowerUtils::GridSaveLoadData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<Workshop::MovingStackedItem, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, BSTDefaultScatterTable<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *>>>::End();
template BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template BSTScatterTableBase<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::EndImpl() const;
template unsigned int BGSTypedKeywordValueArray<9>::FindKeyword(BGSKeyword *) const;
template Workshop::DeletedItemInfo *const & BSTArray<Workshop::DeletedItemInfo *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template Workshop::MatchingConnectPoint *const & BSTArray<Workshop::MatchingConnectPoint *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template TESObjectREFR *const & BSTArray<TESObjectREFR *, BSScrapArrayAllocator>::GetAt(unsigned int) const;
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, BSTDefaultScatterTable<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *>>>::GetAt(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, unsigned int &, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *&) const;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, BSTDefaultScatterTable<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *>>>::GetAt(unsigned int const &, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *&) const;
template bool BSTHashMapBase<BSTHashMapTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *>>>::GetAt(TESObjectREFR *const &, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *&) const;
template BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESObjectREFR *const &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, unsigned int &, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *&) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned int const &, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *&) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(TESObjectREFR *const &, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *&) const;
template struct Emit<int (TESObjectREFR::*)() const, &TESObjectREFR::GetCount>;
template TESObjectREFR *& BSTArray<TESObjectREFR *, BSScrapArrayAllocator>::GetFirst();
template unsigned int BSTArray<PowerUtils::PowerGrid *, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<PowerUtils::PowerGrid *>);
template bool BSTScrapSet<unsigned int>::GetIsElement(unsigned int const &) const;
template BGSKeyword * BGSTypedKeywordValue<9>::GetKeyword() const;
template BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::GetNewEntry(BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy> *);
template BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> const *);
template BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const *);
template BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::GetOccupied(BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy> const *);
template struct Emit<TESWaterForm * (TESObjectREFR::*)() const, &TESObjectREFR::GetRelevantWaterType>;
template struct Emit<NiMatrix3 & (*)(NiMatrix3 &, const hkRotationf &), &HK2NI>;
template struct Emit<NiPoint3 & (*)(NiPoint3 &, const hkVector4f &), &HK2NI>;
template struct Emit<NiTransform & (*)(NiTransform &, const hkTransformf &), &HK2NI>;
template struct Emit<float (*)(float), &HK2NI>;
template bool BGSTypedKeywordValueArray<9>::HasKeyword(BGSKeyword *) const;
template unsigned int BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>::Hash(PowerUtils::GridConnection const &) const;
template BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy> *, unsigned int);
template BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy> const * BSTScatterTableKernel<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<TESObjectREFR *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTTuple<TESForm *, unsigned int>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::InitializeTable(BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy> *);
template bool BSTArray<Workshop::WorkshopMenuNode *, BSTArrayHeapAllocator>::Insert(unsigned int, Workshop::WorkshopMenuNode *const &);
template bool BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::Insert(unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> &&);
template bool BSTArray<Workshop::WorkshopMenuNode *, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template bool BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<Workshop::DeletedItemInfo *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Workshop::BuildableAreaEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Workshop::ItemMovedEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Workshop::ItemPlacedEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Workshop::ItemRepairedEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Workshop::ItemScrappedEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Workshop::PlacementStatusEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Workshop::PowerOffEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Workshop::PowerOnEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Workshop::WorkshopModeEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<PowerUtils::PowerGrid *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::MoveLeft(BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int, unsigned int);
template void BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::MoveRight(BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int, unsigned int);
template struct Emit<hkRotationf & (*)(hkRotationf &, const NiMatrix3 &), &NI2HK>;
template struct Emit<hkTransformf & (*)(hkTransformf &, const NiTransform &), &NI2HK>;
template struct Emit<hkVector4f & (*)(hkVector4f &, const NiPoint3 &), &NI2HKNS>;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(TESObjectREFR *const &, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::NoOpFunctor(PowerUtils::GridConnection const &, PowerUtils::GridConnection const &);
template void BSTEventSource<Workshop::BuildableAreaEvent>::Notify(Workshop::BuildableAreaEvent const &);
template void BSTEventSource<Workshop::ItemDestroyedEvent>::Notify(Workshop::ItemDestroyedEvent const &);
template void BSTEventSource<Workshop::ItemGrabbedEvent>::Notify(Workshop::ItemGrabbedEvent const &);
template void BSTEventSource<Workshop::ItemMovedEvent>::Notify(Workshop::ItemMovedEvent const &);
template void BSTEventSource<Workshop::ItemPlacedEvent>::Notify(Workshop::ItemPlacedEvent const &);
template void BSTEventSource<Workshop::ItemRepairedEvent>::Notify(Workshop::ItemRepairedEvent const &);
template void BSTEventSource<Workshop::ItemScrappedEvent>::Notify(Workshop::ItemScrappedEvent const &);
template void BSTEventSource<PickRefUpdateEvent>::Notify(PickRefUpdateEvent const &);
template void BSTEventSource<Workshop::PlacementStatusEvent>::Notify(Workshop::PlacementStatusEvent const &);
template void BSTEventSource<Workshop::PowerOffEvent>::Notify(Workshop::PowerOffEvent const &);
template void BSTEventSource<Workshop::PowerOnEvent>::Notify(Workshop::PowerOnEvent const &);
template void BSTEventSource<Workshop::WorkshopModeEvent>::Notify(Workshop::WorkshopModeEvent const &);
template char const * BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Page const *);
template TESObjectREFR *const * BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bhkNPCollisionObject *const * BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template PowerUtils::GridSaveLoadData const * BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32>::Page const *);
template hknpBodyId const * BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Page const *);
template unsigned int BSTArray<TESObjectREFR *, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::QAllocSize() const;
template struct Emit<BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> * (TESObjectMISC::*)() const, &TESObjectMISC::QComponentData>;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScatterTable<unsigned int, unsigned int>>>::QContainsKey(unsigned int const &) const;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::QContainsKey(unsigned int const &) const;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, BSTDefaultScatterTable<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *>>>::QContainsKey(unsigned int const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKey(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKey(BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template bool BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::QContainsKeyImpl(unsigned int const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKeyImpl(unsigned int const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKeyImpl(unsigned int const &) const;
template bool BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template ConsoleLog & BSTSingletonSDM<ConsoleLog, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template DynamicNavmesh & BSTSingletonSDM<DynamicNavmesh, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template bhkCollisionFilter & BSTSingletonSDM<bhkCollisionFilter, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template ConsoleLog & BSTSingletonSDMBase<BSTSDMTraits<ConsoleLog, BSTSingletonSDMOpStaticBuffer<ConsoleLog>>>::QInstance();
template DynamicNavmesh & BSTSingletonSDMBase<BSTSDMTraits<DynamicNavmesh, BSTSingletonSDMOpStaticBuffer<DynamicNavmesh>>>::QInstance();
template bhkCollisionFilter & BSTSingletonSDMBase<BSTSDMTraits<bhkCollisionFilter, BSTSingletonSDMOpStaticBuffer<bhkCollisionFilter>>>::QInstance();
template ConsoleLog *& BSTSingletonSDMBase<BSTSDMTraits<ConsoleLog, BSTSingletonSDMOpStaticBuffer<ConsoleLog>>>::QInstancePtr();
template DynamicNavmesh *& BSTSingletonSDMBase<BSTSDMTraits<DynamicNavmesh, BSTSingletonSDMOpStaticBuffer<DynamicNavmesh>>>::QInstancePtr();
template bhkCollisionFilter *& BSTSingletonSDMBase<BSTSDMTraits<bhkCollisionFilter, BSTSingletonSDMOpStaticBuffer<bhkCollisionFilter>>>::QInstancePtr();
template unsigned int const & BSTScatterTableDefaultKVStorage<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *>::QKey() const;
template TESObjectREFR *const & BSTScatterTableDefaultKVStorage<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *>::QKey() const;
template unsigned int const & BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template TESObjectREFR *const & BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template PowerUtils::GridConnection const & BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>::QKey() const;
template PowerUtils::GridConnection const & BSTSetKeyValuePolicy<PowerUtils::GridConnection, PowerUtils::GridConnection>::QKey() const;
template struct Emit<BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> * (BGSConstructibleObject::*)() const, &BGSConstructibleObject::QRequiredItems>;
template unsigned int BGSTypedKeywordValueArray<9>::QSize() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, BSTDefaultScatterTable<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *>>>::QSize() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<TESObjectREFR *, TESObjectREFR *, BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::QSize() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *>>>::QSize() const;
template unsigned int BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTScrapSet<TESObjectREFR *>::QSize() const;
template unsigned int BSTSetBase<BSTSetTraits<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::QSize() const;
template unsigned int BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::QSizeImpl() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::QTerminatorAddr();
template BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *const & BSTScatterTableDefaultKVStorage<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *>::QValue() const;
template BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *const & BSTScatterTableDefaultKVStorage<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *>::QValue() const;
template BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *const & BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *const & BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template PowerUtils::GridConnection const & BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>::QValue() const;
template PowerUtils::GridConnection const & BSTSetKeyValuePolicy<PowerUtils::GridConnection, PowerUtils::GridConnection>::QValue() const;
template struct Emit<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > (BGSLocation::*)() const, &BGSLocation::QWorldLocaMarkerRef>;
template void BSTEventSource<Workshop::BuildableAreaEvent>::RegisterSink(BSTEventSink<Workshop::BuildableAreaEvent> *);
template void BSTEventSource<Workshop::ItemDestroyedEvent>::RegisterSink(BSTEventSink<Workshop::ItemDestroyedEvent> *);
template void BSTEventSource<Workshop::ItemGrabbedEvent>::RegisterSink(BSTEventSink<Workshop::ItemGrabbedEvent> *);
template void BSTEventSource<Workshop::ItemMovedEvent>::RegisterSink(BSTEventSink<Workshop::ItemMovedEvent> *);
template void BSTEventSource<Workshop::ItemPlacedEvent>::RegisterSink(BSTEventSink<Workshop::ItemPlacedEvent> *);
template void BSTEventSource<Workshop::ItemRepairedEvent>::RegisterSink(BSTEventSink<Workshop::ItemRepairedEvent> *);
template void BSTEventSource<Workshop::ItemScrappedEvent>::RegisterSink(BSTEventSink<Workshop::ItemScrappedEvent> *);
template void BSTEventSource<PickRefUpdateEvent>::RegisterSink(BSTEventSink<PickRefUpdateEvent> *);
template void BSTEventSource<Workshop::PlacementStatusEvent>::RegisterSink(BSTEventSink<Workshop::PlacementStatusEvent> *);
template void BSTEventSource<Workshop::PowerOffEvent>::RegisterSink(BSTEventSink<Workshop::PowerOffEvent> *);
template void BSTEventSource<Workshop::PowerOnEvent>::RegisterSink(BSTEventSink<Workshop::PowerOnEvent> *);
template void BSTEventSource<Workshop::WorkshopModeEvent>::RegisterSink(BSTEventSink<Workshop::WorkshopModeEvent> *);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::Rehash();
template void BSTArray<unsigned int, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<PowerUtils::PowerGrid *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, BSTDefaultScatterTable<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *>>>::Remove(unsigned int const &);
template bool BSTHashMapBase<BSTHashMapTraits<TESObjectREFR *, TESObjectREFR *, BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::Remove(TESObjectREFR *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::Remove(BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy> *, unsigned int, PowerUtils::GridConnection const &);
template BSTArrayIterator<PowerUtils::PowerGrid *> BSTArray<PowerUtils::PowerGrid *, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<PowerUtils::PowerGrid *>);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, BSTDefaultScatterTable<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *>>>::RemoveAt(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const &);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAtImpl(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const &);
template bool BSTScrapSet<TESObjectREFR *>::RemoveElement(TESObjectREFR *const &);
template bool BSTSetBase<BSTSetTraits<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::RemoveElement(PowerUtils::GridConnection const &);
template void BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::RemoveEntryFromNonLeaf(BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int &, unsigned int);
template void BSTArray<Workshop::DeletedItemInfo *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Workshop::BuildableAreaEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Workshop::ItemMovedEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Workshop::ItemPlacedEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Workshop::ItemRepairedEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Workshop::ItemScrappedEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Workshop::PlacementStatusEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Workshop::PowerOffEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Workshop::PowerOnEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Workshop::WorkshopModeEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<PowerUtils::PowerGrid *> BSTArray<PowerUtils::PowerGrid *, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<PowerUtils::PowerGrid *>);
template void BSTArray<PowerUtils::PowerGrid *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template bool BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::RemoveImpl(TESObjectREFR *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(unsigned int const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::RemoveImpl(PowerUtils::GridConnection const &);
template void * BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void BSTScatterTableDefaultKVStorage<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *>::Set(unsigned int const &, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *const &);
template void BSTScatterTableDefaultKVStorage<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *>::Set(BSTScatterTableDefaultKVStorage<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *> const &);
template void BSTTuple<TESBoundObject *, unsigned int>::Set(BSTTuple<TESBoundObject *, unsigned int> const &);
template bool BSTArray<Workshop::DeletedItemInfo *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<PowerUtils::PowerGrid *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<TESObjectREFR *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::SetAt(unsigned int const &, unsigned int const &);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, BSTDefaultScatterTable<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *>>>::SetAt(unsigned int const &, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *const &);
template bool BSTHashMapBase<BSTHashMapTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *>>>::SetAt(TESObjectREFR *const &, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::SetAt(BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy> *, unsigned int, BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy> *);
template bool BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl(unsigned int const &, unsigned int const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned int const &, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(TESObjectREFR *const &, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::SetAtImpl(PowerUtils::GridConnection const &, PowerUtils::GridConnection const &);
template bool BSTArray<TESObjectREFR *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<hknpShape *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *>::SetValue(BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *const &);
template void BSTScatterTableDefaultKVStorage<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *>::SetValue(BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *const &);
template void BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>::SetValue(BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *const &);
template void BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::SetValue(BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *const &);
template void BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>::SetValue(PowerUtils::GridConnection const &);
template void BSTSetKeyValuePolicy<PowerUtils::GridConnection, PowerUtils::GridConnection>::SetValue(PowerUtils::GridConnection const &);
template void BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ShiftLeft(BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template void BSTEventSource<Workshop::BuildableAreaEvent>::UnregisterSink(BSTEventSink<Workshop::BuildableAreaEvent> *);
template void BSTEventSource<Workshop::ItemDestroyedEvent>::UnregisterSink(BSTEventSink<Workshop::ItemDestroyedEvent> *);
template void BSTEventSource<Workshop::ItemGrabbedEvent>::UnregisterSink(BSTEventSink<Workshop::ItemGrabbedEvent> *);
template void BSTEventSource<Workshop::ItemMovedEvent>::UnregisterSink(BSTEventSink<Workshop::ItemMovedEvent> *);
template void BSTEventSource<Workshop::ItemPlacedEvent>::UnregisterSink(BSTEventSink<Workshop::ItemPlacedEvent> *);
template void BSTEventSource<Workshop::ItemRepairedEvent>::UnregisterSink(BSTEventSink<Workshop::ItemRepairedEvent> *);
template void BSTEventSource<Workshop::ItemScrappedEvent>::UnregisterSink(BSTEventSink<Workshop::ItemScrappedEvent> *);
template void BSTEventSource<PickRefUpdateEvent>::UnregisterSink(BSTEventSink<PickRefUpdateEvent> *);
template void BSTEventSource<Workshop::PlacementStatusEvent>::UnregisterSink(BSTEventSink<Workshop::PlacementStatusEvent> *);
template void BSTEventSource<Workshop::PowerOffEvent>::UnregisterSink(BSTEventSink<Workshop::PowerOffEvent> *);
template void BSTEventSource<Workshop::PowerOnEvent>::UnregisterSink(BSTEventSink<Workshop::PowerOnEvent> *);
template void BSTEventSource<Workshop::WorkshopModeEvent>::UnregisterSink(BSTEventSink<Workshop::WorkshopModeEvent> *);
template bool std::_Func_class<BSContainer::ForEachResult, PowerUtils::GridAdjacencyMapNode &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
template bool std::_Func_class<BSContainer::ForEachResult, PowerUtils::GridConnection const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
template void std::_Func_class<BSContainer::ForEachResult, PowerUtils::GridAdjacencyMapNode &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<BSContainer::ForEachResult, PowerUtils::GridAdjacencyMapNode &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
template void std::_Func_class<BSContainer::ForEachResult, PowerUtils::GridConnection const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<BSContainer::ForEachResult, PowerUtils::GridConnection const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
template void std::_Func_class<BSContainer::ForEachResult, PowerUtils::GridAdjacencyMapNode &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Tidy();
template void std::_Func_class<BSContainer::ForEachResult, PowerUtils::GridConnection const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Tidy();
template void hkArrayBase<hknpShapeInstance>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkAabb>::_clearAndDeallocate(hkMemoryAllocator &);
template hknpBodyCinfo & hkArrayBase<hknpBodyCinfo>::_expandOne(hkMemoryAllocator &);
#ifdef BETAVERSION
// template struct Emit<hknpCollisionQueryDispatcherBase::BaseType (*)(hknpShapeType::Enum), &_getDefaultBaseType>;
#endif
#ifdef BETAVERSION
// template struct Emit<void (*)(unsigned int, hknpCollisionQueryDispatcherBase::DispatchTable<void (*)(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *)> &), &_initializeGetClosestPoints>;
#endif
#ifdef BETAVERSION
// template struct Emit<void (*)(unsigned int, hknpCollisionQueryDispatcherBase::DispatchTable<void (*)(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *)> &), &_initializeShapeCast>;
#endif
#ifdef BETAVERSION
// template struct Emit<void (*)(unsigned int, hknpCollisionQueryDispatcherBase::DispatchTable<void (*)(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *)> &), &_initializeUnwrapClosestPointsFunctions>;
#endif
#ifdef BETAVERSION
// template struct Emit<void (*)(unsigned int, hknpCollisionQueryDispatcherBase::DispatchTable<void (*)(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *)> &), &_initializeUnwrapShapeCastFunctions>;
#endif
template void hkArrayBase<hkAabb>::_pushBack(hkMemoryAllocator &, hkAabb const &);
template void hkRelArray<unsigned char>::_setOffset(int);
template void hkRelArray<hknpConvexPolytopeShape::Face>::_setOffset(int);
template void hkRelArray<hkVector4f>::_setOffset(int);
template void hkRelArray<unsigned char>::_setSize(int);
template void hkRelArray<hknpConvexPolytopeShape::Face>::_setSize(int);
template void hkRelArray<hkVector4f>::_setSize(int);
template struct Emit<hkRelArray<hkcdVertex> & (hknpConvexShape::*)(), &hknpConvexShape::accessVertices>;
template BSTArrayIterator<Workshop::DeletedItemInfo *> BSTArray<Workshop::DeletedItemInfo *, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<Workshop::DeletedItemInfo *> BSTArray<Workshop::DeletedItemInfo *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<Workshop::MatchingConnectPoint *> BSTArray<Workshop::MatchingConnectPoint *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<Workshop::BuildableAreaEvent> *> BSTArray<BSTEventSink<Workshop::BuildableAreaEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<Workshop::ItemDestroyedEvent> *> BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<Workshop::ItemGrabbedEvent> *> BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<Workshop::ItemMovedEvent> *> BSTArray<BSTEventSink<Workshop::ItemMovedEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<Workshop::ItemPlacedEvent> *> BSTArray<BSTEventSink<Workshop::ItemPlacedEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<Workshop::ItemRepairedEvent> *> BSTArray<BSTEventSink<Workshop::ItemRepairedEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<Workshop::ItemScrappedEvent> *> BSTArray<BSTEventSink<Workshop::ItemScrappedEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<PickRefUpdateEvent> *> BSTArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<Workshop::PlacementStatusEvent> *> BSTArray<BSTEventSink<Workshop::PlacementStatusEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<Workshop::PowerOffEvent> *> BSTArray<BSTEventSink<Workshop::PowerOffEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<Workshop::PowerOnEvent> *> BSTArray<BSTEventSink<Workshop::PowerOnEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<Workshop::WorkshopModeEvent> *> BSTArray<BSTEventSink<Workshop::WorkshopModeEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<ActorValueInfo *> BSTArray<ActorValueInfo *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<PowerUtils::PowerGrid *> BSTArray<PowerUtils::PowerGrid *, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<PowerUtils::PowerGrid *> BSTArray<PowerUtils::PowerGrid *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<TESObjectREFR *> BSTArray<TESObjectREFR *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<TESObjectREFR *> BSTArray<TESObjectREFR *, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<TESObjectREFR *> BSTArray<TESObjectREFR *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<Workshop::WorkshopMenuNode *> BSTArray<Workshop::WorkshopMenuNode *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<bhkNPCollisionObject *> BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<bhkNPCollisionObject *> BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<hknpShape *> BSTArray<hknpShape *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTTuple3<TESObjectREFR *, float, unsigned int>> BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BSTTuple<BGSLocationRefType *, unsigned int>> BSTArray<BSTTuple<BGSLocationRefType *, unsigned int>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>> BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::begin();
template BSTArrayConstIterator<BSTTuple<TESBoundObject *, unsigned int>> BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::begin() const;
template BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>> BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTTuple<TESForm *, unsigned int>> BSTArray<BSTTuple<TESForm *, unsigned int>, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<PowerUtils::GridConnection> BSTArray<PowerUtils::GridConnection, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<PowerUtils::GridSaveLoadData> BSTArray<PowerUtils::GridSaveLoadData, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<Workshop::MovingStackedItem> BSTArray<Workshop::MovingStackedItem, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSScrapArrayAllocator>::begin();
template BSTArrayConstIterator<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>> BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<NiPointer<TESObjectREFR>> BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>::begin();
template BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::begin() const;
template hknpShapeInstance * hkArrayBase<hknpShapeInstance>::begin();
template void hkArrayBase<hknpShapeInstance>::clear();
template void hkArrayBase<hkAabb>::clear();
template void hkArray<hknpShapeInstance, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkAabb, hkContainerHeapAllocator>::clearAndDeallocate();
template BSTArrayIterator<Workshop::DeletedItemInfo *> BSTArray<Workshop::DeletedItemInfo *, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<Workshop::DeletedItemInfo *> BSTArray<Workshop::DeletedItemInfo *, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<Workshop::MatchingConnectPoint *> BSTArray<Workshop::MatchingConnectPoint *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<Workshop::BuildableAreaEvent> *> BSTArray<BSTEventSink<Workshop::BuildableAreaEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<Workshop::ItemDestroyedEvent> *> BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<Workshop::ItemGrabbedEvent> *> BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<Workshop::ItemMovedEvent> *> BSTArray<BSTEventSink<Workshop::ItemMovedEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<Workshop::ItemPlacedEvent> *> BSTArray<BSTEventSink<Workshop::ItemPlacedEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<Workshop::ItemRepairedEvent> *> BSTArray<BSTEventSink<Workshop::ItemRepairedEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<Workshop::ItemScrappedEvent> *> BSTArray<BSTEventSink<Workshop::ItemScrappedEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<PickRefUpdateEvent> *> BSTArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<Workshop::PlacementStatusEvent> *> BSTArray<BSTEventSink<Workshop::PlacementStatusEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<Workshop::PowerOffEvent> *> BSTArray<BSTEventSink<Workshop::PowerOffEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<Workshop::PowerOnEvent> *> BSTArray<BSTEventSink<Workshop::PowerOnEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<Workshop::WorkshopModeEvent> *> BSTArray<BSTEventSink<Workshop::WorkshopModeEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<ActorValueInfo *> BSTArray<ActorValueInfo *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<PowerUtils::PowerGrid *> BSTArray<PowerUtils::PowerGrid *, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<PowerUtils::PowerGrid *> BSTArray<PowerUtils::PowerGrid *, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<TESObjectREFR *> BSTArray<TESObjectREFR *, BSScrapArrayAllocator>::end();
template BSTArrayIterator<TESObjectREFR *> BSTArray<TESObjectREFR *, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<TESObjectREFR *> BSTArray<TESObjectREFR *, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<Workshop::WorkshopMenuNode *> BSTArray<Workshop::WorkshopMenuNode *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<bhkNPCollisionObject *> BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<bhkNPCollisionObject *> BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<hknpShape *> BSTArray<hknpShape *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTTuple3<TESObjectREFR *, float, unsigned int>> BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BSTTuple<BGSLocationRefType *, unsigned int>> BSTArray<BSTTuple<BGSLocationRefType *, unsigned int>, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>> BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::end();
template BSTArrayConstIterator<BSTTuple<TESBoundObject *, unsigned int>> BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::end() const;
template BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>> BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTTuple<TESForm *, unsigned int>> BSTArray<BSTTuple<TESForm *, unsigned int>, BSScrapArrayAllocator>::end();
template BSTArrayIterator<PowerUtils::GridConnection> BSTArray<PowerUtils::GridConnection, BSScrapArrayAllocator>::end();
template BSTArrayIterator<PowerUtils::GridSaveLoadData> BSTArray<PowerUtils::GridSaveLoadData, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<Workshop::MovingStackedItem> BSTArray<Workshop::MovingStackedItem, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSScrapArrayAllocator>::end();
template BSTArrayConstIterator<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>> BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>, BSScrapArrayAllocator>::end();
template BSTArrayIterator<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<NiPointer<TESObjectREFR>> BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>::end();
template BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::end() const;
template BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::end() const;
template BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32>::end() const;
template BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::end() const;
template hknpShapeInstance * hkArrayBase<hknpShapeInstance>::end();
template hknpBodyCinfo & hkArray<hknpBodyCinfo, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hknpShapeInstance>::getCapacity() const;
template int hkArrayBase<hkAabb>::getCapacity() const;
template hkMonitorStream * hkThreadLocalData<hkMonitorStream *>::getData() const;
template int hkArrayBase<hknpShapeInstance>::getSize() const;
template int hkArrayBase<hkAabb>::getSize() const;
template int hkArrayBase<hknpMaterial>::getSize() const;
template unsigned short hkRelArray<hknpConvexPolytopeShape::Face>::getSize() const;
template hkBool hkArrayBase<hknpShapeInstance>::isEmpty() const;
template void hkArray<hkAabb, hkContainerHeapAllocator>::pushBack(hkAabb const &);
template hknpShape const *& hkPadSpu<hknpShape const *>::ref() const;
template void hkArrayBase<hknpShapeInstance>::removeAt(int);
template void hkRefPtr<hknpPhysicsSystemData>::setAndDontIncrementRefCount(hknpPhysicsSystemData *);
template void hkRefPtr<hknpTriangleShape>::setAndDontIncrementRefCount(hknpTriangleShape *);
template void hknpCollisionQueryDispatcherBase::DispatchTable<void (*)(hknpCollisionQueryContext *, hknpClosestPointsQuery const &, hknpShapeQueryInfo const &, hknpShape const *, hknpQueryFilterData const &, hknpShapeQueryInfo const &, hkTransformf const &, bool, hknpCollisionQueryCollector *)>::setFunction(hknpCollisionQueryDispatcherBase::BaseType, hknpCollisionQueryDispatcherBase::BaseType, void (*)(hknpCollisionQueryContext *, hknpClosestPointsQuery const &, hknpShapeQueryInfo const &, hknpShape const *, hknpQueryFilterData const &, hknpShapeQueryInfo const &, hkTransformf const &, bool, hknpCollisionQueryCollector *), unsigned int);
template void hknpCollisionQueryDispatcherBase::DispatchTable<void (*)(hknpCollisionQueryContext *, hknpShapeCastQuery const &, hknpShapeQueryInfo const &, hknpShape const *, hknpQueryFilterData const &, hknpShapeQueryInfo const &, hkTransformf const &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *)>::setFunction(hknpCollisionQueryDispatcherBase::BaseType, hknpCollisionQueryDispatcherBase::BaseType, void (*)(hknpCollisionQueryContext *, hknpShapeCastQuery const &, hknpShapeQueryInfo const &, hknpShape const *, hknpQueryFilterData const &, hknpShapeQueryInfo const &, hkTransformf const &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *), unsigned int);
template char * hkPadSpu<char *>::val() const;
template hknpCollisionFilter * hkRefPtr<hknpCollisionFilter>::val() const;
template hknpPhysicsSystemData * hkRefPtr<hknpPhysicsSystemData>::val() const;
template hknpTriangleShape * hkRefPtr<hknpTriangleShape>::val() const;
template hkBool hkLocalArray<hknpShapeInstance>::wasReallocated() const;
template hkBool hkLocalArray<hkAabb>::wasReallocated() const;
template struct Emit<hknpCollisionFilter * (hknpWorld::*)() const, &hknpWorld::getCollisionFilter>;

#ifdef BETAVERSION
template void ClearArray<Workshop::WorkshopMenuNode, BSTArrayHeapAllocator>(BSTArray<Workshop::WorkshopMenuNode *, BSTArrayHeapAllocator> &, bool);
template bool BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::CopyTo<BSTArrayHeapAllocator>(BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator> &) const;
template void ExtraDataList::ForEachLinkedRefChild<Workshop::RunBedChecksLinkedRefChildVisitor>(Workshop::RunBedChecksLinkedRefChildVisitor &, BGSKeyword *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::GetAt<PowerUtils::GridConnection>(BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy> const *, unsigned int, PowerUtils::GridConnection const &, PowerUtils::GridConnection &) const;
template BGSComponent * GetFormAsTypeChecked<BGSComponent>(TESForm *);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<TESObjectREFR *, BSTArray<BSTTuple3<TESObjectREFR *, float, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy> const *, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::Iterator(BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, BSTSet<PowerUtils::GridConnection, ::BSTScatterTableDefaultHashPolicy> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template void BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template bool BSTScatterTableBase<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, ::BSTSetKeyValuePolicy>>, 8>>::GetAtImpl(PowerUtils::GridConnection const &, PowerUtils::GridConnection &) const;
template void BSTArray<TESObjectREFR *, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<TESObjectREFR *, 8>::Swap(TESObjectREFR **, TESObjectREFR **);
template hkDebugDisplay & hkSingleton<hkDebugDisplay>::getInstance();
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, TESBoundObject * a0, int a1, ITEM_REMOVE_REASON a2, unsigned int a3, TESObjectREFR * a4, const NiPoint3 * a5, const NiPoint3 * a6) { ::new (p) TESObjectREFR::RemoveItemData(a0, a1, a2, a3, a4, a5, a6); }
void EmitCall2(ExamineConfirmMenu::ICallback *p) { p->ExamineConfirmMenu::ICallback::~ICallback(); }
#pragma inline_depth()
