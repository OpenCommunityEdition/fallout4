// The inline functions and templates of headers that the original's compiler wrote out for TESObjectREFR.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSDecalGroup;
struct __declspec(dllexport) BSAnimationGraphEvent;
class __declspec(dllexport) BSHandleRefObject;
namespace InventoryInterface { struct __declspec(dllexport) CountChangedEvent; }
namespace HeadPart { struct __declspec(dllexport) HideHeadPartFunctor; }
class __declspec(dllexport) NonActorMagicCaster;
class __declspec(dllexport) OwnedCameraEffectController;
class __declspec(dllexport) OwnedController;
namespace MagicUtilities { struct __declspec(dllexport) QuickReleaseParameters; }
namespace RagdollSystemUtils { struct __declspec(dllexport) SetUnlockedBoneConstraintsEnabledFunctor; }
class __declspec(dllexport) ActorValueOwner;
struct __declspec(dllexport) EquipSlotData;
class __declspec(dllexport) TESMagicTargetForm;
class __declspec(dllexport) NiPoint3;
class __declspec(dllexport) NiControllerManager;
namespace BSConnectPoint { class __declspec(dllexport) Children; }
class __declspec(dllexport) BGSSaveGameBuffer;
class __declspec(dllexport) BGSInventoryList;
class __declspec(dllexport) ExtraDismemberedLimbs;
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) AIProcess;
class __declspec(dllexport) NiControllerSequence;
class __declspec(dllexport) BGSTextureSet;
class __declspec(dllexport) DecalData;
class __declspec(dllexport) TESForm;
class __declspec(dllexport) TESRace;
class __declspec(dllexport) BSAudioManager;
class __declspec(dllexport) MultiBoundMarkerData;
class __declspec(dllexport) DialogueResponse;
class __declspec(dllexport) BGSMovableStatic;
class __declspec(dllexport) TESObjectACTI;
class __declspec(dllexport) NiTimeController;
class __declspec(dllexport) TESPackage;
class __declspec(dllexport) BGSBendableSpline;
class __declspec(dllexport) Main;
class __declspec(dllexport) DialogueItem;
class __declspec(dllexport) TESObjectCONT;
class __declspec(dllexport) BGSLoadFormData;
class __declspec(dllexport) TESTopic;
class __declspec(dllexport) BGSAddonNode;
class __declspec(dllexport) TESObjectLIGH;
class __declspec(dllexport) ActorPackage;
class __declspec(dllexport) BGSDestructibleObjectForm;
class __declspec(dllexport) TESObjectCELL;
class __declspec(dllexport) MapMarkerData;
class __declspec(dllexport) BGSSaveFormBuffer;
class __declspec(dllexport) Actor;
class __declspec(dllexport) BGSObjectInstance;
class __declspec(dllexport) BGSLoadGameBuffer;
class __declspec(dllexport) IAnimationGraphManagerHolder;
class __declspec(dllexport) ExtraInitActions;
namespace BGSWaterCollisionManager { class __declspec(dllexport) AutoWater; }
class __declspec(dllexport) TESWaterForm;
class __declspec(dllexport) BGSSoundOutput;
class __declspec(dllexport) ActorValue;
class __declspec(dllexport) MenuTopicManager;
class __declspec(dllexport) TESContainer;
class __declspec(dllexport) BSXFlags;
class __declspec(dllexport) BGSProjectile;
class __declspec(dllexport) TESNPC;
class __declspec(dllexport) ActorValueInfo;
class __declspec(dllexport) TESSound;
class __declspec(dllexport) EffectSetting;
class __declspec(dllexport) TESTopicInfo;
class __declspec(dllexport) BGSHeadPart;
class __declspec(dllexport) BSFadeNode;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) ContainerItemExtra;
class __declspec(dllexport) PlayerCamera;
class __declspec(dllexport) TESObjectDOOR;
class __declspec(dllexport) LipSynchAnim;
class __declspec(dllexport) BSLight;
class __declspec(dllexport) Explosion;
class __declspec(dllexport) bhkCharacterController;
namespace TESSoundDefs { struct __declspec(dllexport) RepeaterData; }
class __declspec(dllexport) BGSScene;
class __declspec(dllexport) ExtraAnimationSequencer;
class __declspec(dllexport) BGSDialogueBranch;
class __declspec(dllexport) BGSEncounterZone;
class __declspec(dllexport) ExtraDataList;
class __declspec(dllexport) bhkPickData;
class __declspec(dllexport) BSSoundHandle;
class __declspec(dllexport) BSValueNode;
class __declspec(dllexport) bhkNPCollisionObjectBase;
class __declspec(dllexport) ActorState;
namespace BGSWaterCollisionManager { class __declspec(dllexport) BGSWaterUpdateI; }
class __declspec(dllexport) hkVector4f;
class __declspec(dllexport) hkAabb;
class __declspec(dllexport) hkVector4fComparison;
struct __declspec(dllexport) hkcdRay;
#ifdef BETAVERSION
class __declspec(dllexport) BGSPrimitive;
class __declspec(dllexport) DoorTeleportData;
class __declspec(dllexport) PatrolRefData;
class __declspec(dllexport) BGSEquipIndex;
struct __declspec(dllexport) REFR_LOCK;
#endif

#include <new>
#include <xmmintrin.h>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bsanimationgraphevent.h"
#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bshkbanimationgraph.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bscrc32.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstoptional.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bscore/bstvalueevent.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkphysicssystem.h"
#include "bshavok/bhkragdollpenetrationutil.h"
#include "bshavok/bhkttnode.h"
#include "bshavok/bhkworld.h"
#include "bshavok/bsconnectpoint.h"
#include "bsmain/bshandlerefobject.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsmultibound.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsportal.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bsmain/bsvaluenode.h"
#include "bsmain/bsxflags.h"
#include "bsmain/setting.h"
#include "bspathfinding/bsdynamicnavmesh.h"
#include "bspathfinding/istaticavoidnodemanager.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bslight.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actordef.h"
#include "game/ai/actorequipmanager.h"
#include "game/ai/actorpackage.h"
#include "game/ai/actorstate.h"
#include "game/ai/aiprocess.h"
#include "game/ai/animation/animationobjects.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/combat/explosion.h"
#include "game/ai/playercharacter.h"
#include "game/ai/refrinteraction.h"
#include "game/dialogue/dialogueitem.h"
#include "game/dialogue/dialogueresponse.h"
#include "game/dialogue/menutopic.h"
#include "game/magic/magicutilities.h"
#include "game/magic/nonactormagiccaster.h"
#include "game/magic/referenceeffect.h"
#include "game/magic/referenceeffectcontrollers.h"
#include "game/magic/shaderreferenceeffect.h"
#include "game/misc/main.h"
#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nianimation/nicontrollermanager.h"
#include "gamebryo/corelibs/nianimation/nicontrollersequence.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitdefaultallocator.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nimain/nitlistbase.h"
#include "gamebryo/corelibs/nimain/nitmap.h"
#include "gamebryo/corelibs/nimain/nitmapbase.h"
#include "gamebryo/corelibs/nimain/nitpointerallocator.h"
#include "gamebryo/corelibs/nimain/nitpointerlistbase.h"
#include "gamebryo/corelibs/nimain/nitset.h"
#include "gamebryo/gamebryoenums.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkptrandint.h"
#include "havok/source/common/base/types/hksignalslots.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/geometry/internal/types/hkcdray.h"
#include "havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"
#include "havok/source/physics/physics/collide/query/dispatcher/hknpcollisionquerydispatcher.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpevents.h"
#include "havok/source/physics/physics/hknptypes.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/actorvalueowner.h"
#include "shared/ai/package.h"
#include "shared/animation/animationsystemmanagerutils.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/animation/ragdollsystemutils.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/extradata/containeritemextra.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/extradata/extrainitactions.h"
#include "shared/extradata/mapmarkerdata.h"
#include "shared/extradata/multiboundmarkerdata.h"
#include "shared/fileio/modelloader.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/tesactorbasedata.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/havok/havokstream.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/tesmagictargetform.h"
#include "shared/misc/bgsdecalmanager.h"
#include "shared/misc/bgsinventoryequipslots.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/bipedanim.h"
#include "shared/misc/handletypes.h"
#include "shared/misc/lipsynchanim.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsdialoguebranch.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/character/bgsheadpart.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/character/testopicinfo.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/gameplay/bgssoundoutput.h"
#include "shared/tesforms/gameplay/bgstextureset.h"
#include "shared/tesforms/gameplay/decaldata.h"
#include "shared/tesforms/gameplay/tessound.h"
#include "shared/tesforms/objects/bgsaddonnode.h"
#include "shared/tesforms/objects/bgsbendablespline.h"
#include "shared/tesforms/objects/bgsmovablestatic.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/bgsoutfit.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#include "shared/tesforms/objects/teseffectshader.h"
#include "shared/tesforms/objects/teslight.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectacti.h"
#include "shared/tesforms/objects/tesobjectarmo.h"
#include "shared/tesforms/objects/tesobjectcont.h"
#include "shared/tesforms/objects/tesobjectdoor.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/bgsencounterzone.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr.local.h"
#include "shared/tesforms/world/teswaterform.h"
#include "shared/water/bgswatercollisionmanager.h"
#ifdef BETAVERSION
#include <functional>
#include <xmemory0>
#include <xtr1common>
#include "bscore/bscoremessage.h"
#include "bssystem/bsfixedstring.h"
#include "shared/ai/packagedatapatrol.h"
#include "shared/extradata/teleportdata.h"
#include "shared/misc/bgsprimitive.h"
#include "shared/tesforms/character/bgsequipindex.h"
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
template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *), &notImplementedClosestPoints>;
template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *), &nopClosestPoints>;
template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *), &notImplementedShapeCast>;
template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *), &nopShapeCast>;
template BSTSmartPointer<ExtraDataList const, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> const &);
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, void *, char const *);
template bool BGSObjectInstance::operator!=<TESObjectARMO>(TESObjectARMO *) const;
template struct EmitConversion<BGSObjectInstance, TESForm const *>;
template struct EmitConversion<BGSObjectInstance, TESObject *>;
template struct EmitConversion<BGSObjectInstance, TESObjectARMO *>;
template unsigned int BSTArray<BSTEventSource<BSAnimationGraphEvent> *, BSScrapArrayAllocator>::Add<BShkbAnimationGraph *>(BShkbAnimationGraph *);
template unsigned int BSTArray<BSTTuple<TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData>, BSTArrayHeapAllocator>::Add<TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData>(TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData);
template unsigned int AddUnique<TBO_InstanceData *, BSTSmallArrayHeapAllocator<512>>(BSTArray<TBO_InstanceData *, BSTSmallArrayHeapAllocator<512>> &, TBO_InstanceData *const &);
template unsigned int AddUnique<TESForm *, BSScrapArrayAllocator>(BSTArray<TESForm *, BSScrapArrayAllocator> &, TESForm *const &);
template unsigned int AddUnique<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>(BSTArray<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> &, BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int AddUnique<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>(BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32> &, NiPointer<NiAVObject> const &);
template TESObjectACTI * BSBetaDyncast<TESObjectACTI *, TESBoundObject *>(TESBoundObject *);
template unsigned int BSCRC32::CRC<unsigned short>(unsigned short const &, unsigned int);
template unsigned int BSCRC32::CRC<unsigned short>(unsigned short const &, unsigned int, BSIntToType<2>);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template void BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *const &>(unsigned int, unsigned int, BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *const &);
template void BSTArray<BSTEventSink<BSAnimationGraphEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSAnimationGraphEvent> *const &>(unsigned int, unsigned int, BSTEventSink<BSAnimationGraphEvent> *const &);
template void BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<InventoryInterface::CountChangedEvent> *const &>(unsigned int, unsigned int, BSTEventSink<InventoryInterface::CountChangedEvent> *const &);
template void BSTArray<BSTEventSink<Activation::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<Activation::Event> *const &>(unsigned int, unsigned int, BSTEventSink<Activation::Event> *const &);
template void BSTArray<NiAVObject *, BSScrapArrayAllocator>::ConstructItems<NiAVObject *const &>(unsigned int, unsigned int, NiAVObject *const &);
template void BSTArray<TBO_InstanceData *, BSTSmallArrayHeapAllocator<512>>::ConstructItems<TBO_InstanceData *const &>(unsigned int, unsigned int, TBO_InstanceData *const &);
template void BSTArray<ColObjSaveLoad, BSScrapArrayAllocator>::ConstructItems<ColObjSaveLoad const &>(unsigned int, unsigned int, ColObjSaveLoad const &);
template void BSTArray<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::ConstructItems<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTArray<BSTEventSource<BSAnimationGraphEvent> *, BSScrapArrayAllocator>::ConstructItems<BShkbAnimationGraph *>(unsigned int, unsigned int, BShkbAnimationGraph *);
template void BSTArray<BSTTuple<TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData>, BSTArrayHeapAllocator>::ConstructItems<TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData>(unsigned int, unsigned int, TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData);
template unsigned int Find<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *, ArrayEqualFunctor<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *, BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *>(BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *, BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *> const &);
template unsigned int Find<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *, BSTArrayHeapAllocator, BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *>(BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *const &);
template unsigned int Find<BSTEventSink<BSAnimationGraphEvent> *, ArrayEqualFunctor<BSTEventSink<BSAnimationGraphEvent> *, BSTEventSink<BSAnimationGraphEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSAnimationGraphEvent> *>(BSTArray<BSTEventSink<BSAnimationGraphEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSAnimationGraphEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSAnimationGraphEvent> *, BSTEventSink<BSAnimationGraphEvent> *> const &);
template unsigned int Find<BSTEventSink<BSAnimationGraphEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSAnimationGraphEvent> *>(BSTArray<BSTEventSink<BSAnimationGraphEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSAnimationGraphEvent> *const &);
template unsigned int Find<BSTEventSink<InventoryInterface::CountChangedEvent> *, ArrayEqualFunctor<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTEventSink<InventoryInterface::CountChangedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<InventoryInterface::CountChangedEvent> *>(BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<InventoryInterface::CountChangedEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTEventSink<InventoryInterface::CountChangedEvent> *> const &);
template unsigned int Find<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator, BSTEventSink<InventoryInterface::CountChangedEvent> *>(BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<InventoryInterface::CountChangedEvent> *const &);
template unsigned int Find<BSTEventSink<Activation::Event> *, ArrayEqualFunctor<BSTEventSink<Activation::Event> *, BSTEventSink<Activation::Event> *>, BSTArrayHeapAllocator, BSTEventSink<Activation::Event> *>(BSTArray<BSTEventSink<Activation::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<Activation::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<Activation::Event> *, BSTEventSink<Activation::Event> *> const &);
template unsigned int Find<BSTEventSink<Activation::Event> *, BSTArrayHeapAllocator, BSTEventSink<Activation::Event> *>(BSTArray<BSTEventSink<Activation::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<Activation::Event> *const &);
template unsigned int Find<TBO_InstanceData *, ArrayEqualFunctor<TBO_InstanceData *, TBO_InstanceData *>, BSTSmallArrayHeapAllocator<512>, TBO_InstanceData *>(BSTArray<TBO_InstanceData *, BSTSmallArrayHeapAllocator<512>> const &, TBO_InstanceData *const &, unsigned int, ArrayEqualFunctor<TBO_InstanceData *, TBO_InstanceData *> const &);
template unsigned int Find<TBO_InstanceData *, BSTSmallArrayHeapAllocator<512>, TBO_InstanceData *>(BSTArray<TBO_InstanceData *, BSTSmallArrayHeapAllocator<512>> const &, TBO_InstanceData *const &);
template unsigned int Find<TESForm *, BSScrapArrayAllocator, TESForm *>(BSTArray<TESForm *, BSScrapArrayAllocator> const &, TESForm *const &);
template unsigned int Find<EquipSlotData, ArrayEqualFunctor<EquipSlotData, BGSEquipSlot const *>, BSTArrayHeapAllocator, BGSEquipSlot const *>(BSTArray<EquipSlotData, BSTArrayHeapAllocator> const &, BGSEquipSlot const *const &, unsigned int, ArrayEqualFunctor<EquipSlotData, BGSEquipSlot const *> const &);
template unsigned int Find<EquipSlotData, BSTArrayHeapAllocator, BGSEquipSlot const *>(BSTArray<EquipSlotData, BSTArrayHeapAllocator> const &, BGSEquipSlot const *const &);
template unsigned int Find<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator, BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> const &, BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> const &, unsigned int, ArrayEqualFunctor<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>> const &);
template unsigned int Find<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator, BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> const &, BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int Find<NiPointer<NiAVObject>, ArrayEqualFunctor<NiPointer<NiAVObject>, NiPointer<NiAVObject>>, BSTObjectArenaScrapAlloc, NiPointer<NiAVObject>, 32>(BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32> const &, NiPointer<NiAVObject> const &, ArrayEqualFunctor<NiPointer<NiAVObject>, NiPointer<NiAVObject>> const &);
template unsigned int Find<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, NiPointer<NiAVObject>, 32>(BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32> const &, NiPointer<NiAVObject> const &);
template BSContainer::ForEachResult BSTArray<BGSHeadPart *, BSTArrayHeapAllocator>::ForEach<HeadPart::HideHeadPartFunctor>(HeadPart::HideHeadPartFunctor const &);
template BSContainer::ForEachResult BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>::ForEach<AddCalcedObjectToInventoryFunctor>(AddCalcedObjectToInventoryFunctor &) const;
template BSContainer::ForEachResult BSTArray<TESForm *, BSTArrayHeapAllocator>::ForEach<TESObjectREFR::AddOutfitFunctor>(TESObjectREFR::AddOutfitFunctor &);
template void BGSInventoryList::ForEach<CopyToListFunctor>(CopyToListFunctor &) const;
template void BGSInventoryList::ForEach<CountInventoryFunctor>(CountInventoryFunctor &) const;
template void BGSInventoryList::ForEach<FindFormIDFunctor>(FindFormIDFunctor &) const;
template void BGSInventoryList::ForEach<TESObjectREFR::FindLeveledItemObjectFunctor>(TESObjectREFR::FindLeveledItemObjectFunctor &) const;
template void BGSInventoryList::ForEach<FindOutfitFunctor>(FindOutfitFunctor &) const;
template void BGSInventoryList::ForEach<TESObjectREFR::FindRefFunctor>(TESObjectREFR::FindRefFunctor &) const;
template void BGSInventoryList::ForEach<FindTextDataFunctor>(FindTextDataFunctor &) const;
template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<GetBestAmmoFunctor>(GetBestAmmoFunctor &) const;
template void BGSInventoryList::ForEach<GetBestAmmoFunctor>(GetBestAmmoFunctor &) const;
template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<GetBestArmorFunctor>(GetBestArmorFunctor &) const;
template void BGSInventoryList::ForEach<GetBestArmorFunctor>(GetBestArmorFunctor &) const;
template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<GetBestLightFunctor>(GetBestLightFunctor &) const;
template void BGSInventoryList::ForEach<GetBestLightFunctor>(GetBestLightFunctor &) const;
template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<GetBestWeaponFunctor>(GetBestWeaponFunctor &) const;
template void BGSInventoryList::ForEach<GetBestWeaponFunctor>(GetBestWeaponFunctor &) const;
template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<GetKeywordItemCountFunctor>(GetKeywordItemCountFunctor &) const;
template void BGSInventoryList::ForEach<GetKeywordItemCountFunctor>(GetKeywordItemCountFunctor &) const;
template void BGSInventoryList::ForEach<GetWornMaskVisitor>(GetWornMaskVisitor &) const;
template BSContainer::ForEachResult BSTArray<BSTTuple<TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData>, BSTArrayHeapAllocator>::ForEach<TESObjectREFR::HandleOutfitItemsFunctor>(TESObjectREFR::HandleOutfitItemsFunctor &);
template void BGSInventoryList::ForEach<HasAliasedObjectFunctor>(HasAliasedObjectFunctor &) const;
template void BGSInventoryList::ForEach<HasQuestObjectFunctor>(HasQuestObjectFunctor &) const;
template void BGSInventoryList::ForEach<InitWornFunctor>(InitWornFunctor &) const;
template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<RemoveOutfitItemsFunctor>(RemoveOutfitItemsFunctor &) const;
template void BGSInventoryList::ForEach<RemoveOutfitItemsFunctor>(RemoveOutfitItemsFunctor &) const;
template void BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::GetEventSourcePointersFunctor<BSAnimationGraphEvent>>(AnimationSystemUtils::GetEventSourcePointersFunctor<BSAnimationGraphEvent> &);
template void BSAnimationGraphManager::ForEachAnimationGraph<RagdollSystemUtils::SetUnlockedBoneConstraintsEnabledFunctor>(RagdollSystemUtils::SetUnlockedBoneConstraintsEnabledFunctor &);
template void IAnimationGraphManagerHolder::ForEachAnimationGraph<RagdollSystemUtils::SetUnlockedBoneConstraintsEnabledFunctor>(RagdollSystemUtils::SetUnlockedBoneConstraintsEnabledFunctor &);
template void TESObjectREFR::ForEachEquippedItem<BGSInventoryList::CanUnequipObjectFunctor>(BGSInventoryList::CanUnequipObjectFunctor &) const;
template void TESObjectREFR::ForEachEquippedItem<FindEquippedObjectFunctor>(FindEquippedObjectFunctor &) const;
template void BGSHeadPart::ForEachExtraHeadPart<HeadPart::HideHeadPartFunctor>(HeadPart::HideHeadPartFunctor const &);
template void BGSOutfit::ForEachItem<TESObjectREFR::AddOutfitFunctor>(TESObjectREFR::AddOutfitFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BGSScene *>(BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESTopic const *const &, BGSScene *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<bool>(BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned short const &, bool &) const;
template bool AnimationSystemUtils::GetEventSourcePointersFromGraph<BSAnimationGraphEvent>(BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount> const &, BSScrapArray<BSTEventSource<BSAnimationGraphEvent> *> &);
template ShaderReferenceEffect * ReferenceEffect::InstantiateTransientHitEffect<TESEffectShader, ShaderReferenceEffect>(TESObjectREFR *, TESEffectShader *, float, TESObjectREFR *, bool, bool, NiAVObject *, bool);
template bool IsInArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *, ArrayEqualFunctor<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *, BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *>(BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *const &, ArrayEqualFunctor<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *, BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *> const &);
template bool IsInArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *, BSTArrayHeapAllocator, BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *>(BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *const &);
template bool IsInArray<BSTEventSink<BSAnimationGraphEvent> *, ArrayEqualFunctor<BSTEventSink<BSAnimationGraphEvent> *, BSTEventSink<BSAnimationGraphEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSAnimationGraphEvent> *>(BSTArray<BSTEventSink<BSAnimationGraphEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSAnimationGraphEvent> *const &, ArrayEqualFunctor<BSTEventSink<BSAnimationGraphEvent> *, BSTEventSink<BSAnimationGraphEvent> *> const &);
template bool IsInArray<BSTEventSink<BSAnimationGraphEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSAnimationGraphEvent> *>(BSTArray<BSTEventSink<BSAnimationGraphEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSAnimationGraphEvent> *const &);
template bool IsInArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, ArrayEqualFunctor<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTEventSink<InventoryInterface::CountChangedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<InventoryInterface::CountChangedEvent> *>(BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<InventoryInterface::CountChangedEvent> *const &, ArrayEqualFunctor<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTEventSink<InventoryInterface::CountChangedEvent> *> const &);
template bool IsInArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator, BSTEventSink<InventoryInterface::CountChangedEvent> *>(BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<InventoryInterface::CountChangedEvent> *const &);
template bool IsInArray<BSTEventSink<Activation::Event> *, ArrayEqualFunctor<BSTEventSink<Activation::Event> *, BSTEventSink<Activation::Event> *>, BSTArrayHeapAllocator, BSTEventSink<Activation::Event> *>(BSTArray<BSTEventSink<Activation::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<Activation::Event> *const &, ArrayEqualFunctor<BSTEventSink<Activation::Event> *, BSTEventSink<Activation::Event> *> const &);
template bool IsInArray<BSTEventSink<Activation::Event> *, BSTArrayHeapAllocator, BSTEventSink<Activation::Event> *>(BSTArray<BSTEventSink<Activation::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<Activation::Event> *const &);
template bool IsInObjectArena<NiPointer<NiAVObject>, ArrayEqualFunctor<NiPointer<NiAVObject>, NiPointer<NiAVObject>>, BSTObjectArenaScrapAlloc, NiPointer<NiAVObject>, 32>(BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32> const &, NiPointer<NiAVObject> const &, ArrayEqualFunctor<NiPointer<NiAVObject>, NiPointer<NiAVObject>> const &);
template bool IsInObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, NiPointer<NiAVObject>, 32>(BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32> const &, NiPointer<NiAVObject> const &);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned short const &, bool const &)>(void (&)(unsigned short const &, bool const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount> const &)>(void (&)(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount> const &), bool);
template void BGSSaveGameBuffer::SaveSimpleData<NiQuaternion>(NiQuaternion);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned short const &, bool const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount> const &, BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned short const &, bool const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount> const &, BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSVisit::BSVisitControl BSVisit::TraverseScenegraphAVObjects<CurrentPlaneCollector>(NiAVObject *, CurrentPlaneCollector &);
template BSVisit::BSVisitControl BSVisit::TraverseScenegraphNodes<CullAddonsFunctor>(NiAVObject *, CullAddonsFunctor &);
template void BGSInventoryList::UnequipAll<CompletelyRemoveWornFunctor>(CompletelyRemoveWornFunctor &);
template bool hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::hasSubscription<void, void (*)(hknpEventHandlerInput const &, hknpEvent const &)>(void *, void (*)(hknpEventHandlerInput const &, hknpEvent const &));
template bhkNPCollisionObject *&& std::move<bhkNPCollisionObject *&>(bhkNPCollisionObject *&);
template BSTTuple<bhkNPCollisionObject *, bhkNPCollisionObject *> && std::move<BSTTuple<bhkNPCollisionObject *, bhkNPCollisionObject *> &>(BSTTuple<bhkNPCollisionObject *, bhkNPCollisionObject *> &);
template BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int> && std::move<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int> &>(BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int> &);
template NiPointer<bhkNPCollisionObjectBase> && std::move<NiPointer<bhkNPCollisionObjectBase> &>(NiPointer<bhkNPCollisionObjectBase> &);
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::Slot * hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::subscribe<void (*)(hknpEventHandlerInput const &, hknpEvent const &)>(void (*)(hknpEventHandlerInput const &, hknpEvent const &), char const *);
template HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>>::AsKeyStorage(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount> const &);
template BGSObjectInstanceT<TESObjectWEAP>::BGSObjectInstanceT(BGSObjectInstanceT<TESObjectWEAP> const &);
template BSScrapArray<BSTEventSource<BSAnimationGraphEvent> *>::BSScrapArray(unsigned int);
template BSScrapArray<NiAVObject *>::BSScrapArray();
template BSScrapArray<TESBoundObject *>::BSScrapArray();
template BSScrapArray<BSTTuple<bhkNPCollisionObject *, bhkNPCollisionObject *>>::BSScrapArray(unsigned int);
template BSScrapArray<ColObjSaveLoad>::BSScrapArray(unsigned int);
template BSScrapArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::BSScrapArray();
template BSScrapArray<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>>::BSScrapArray(unsigned int);
template BSStaticStringT<256>::BSStaticStringT();
template BSStringT<char, 256, ::FixedLengthMemoryManagementPol>::BSStringT();
template BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<Activation::Event> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSource<BSAnimationGraphEvent> *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<DECAL_CREATION_DATA *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiAVObject *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<TBO_InstanceData *, BSTSmallArrayHeapAllocator<512>>::BSTArray();
template BSTArray<TESBoundObject *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSTTuple<TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTTuple<bhkNPCollisionObject *, bhkNPCollisionObject *>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<ColObjSaveLoad, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<512> *);
template BSTArrayConstIterator<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *>::BSTArrayConstIterator(BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<BSAnimationGraphEvent> *>::BSTArrayConstIterator(BSTEventSink<BSAnimationGraphEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<InventoryInterface::CountChangedEvent> *>::BSTArrayConstIterator(BSTEventSink<InventoryInterface::CountChangedEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<Activation::Event> *>::BSTArrayConstIterator(BSTEventSink<Activation::Event> *const *);
template BSTArrayConstIterator<BSTEventSource<BSAnimationGraphEvent> *>::BSTArrayConstIterator(BSTEventSource<BSAnimationGraphEvent> *const *);
template BSTArrayConstIterator<BGSHeadPart *>::BSTArrayConstIterator(BGSHeadPart *const *);
template BSTArrayConstIterator<TBO_InstanceData *>::BSTArrayConstIterator(TBO_InstanceData *const *);
template BSTArrayConstIterator<TESBoundObject *>::BSTArrayConstIterator(TESBoundObject *const *);
template BSTArrayConstIterator<BSTTuple<TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData>>::BSTArrayConstIterator(BSTTuple<TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData> const *);
template BSTArrayConstIterator<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>>::BSTArrayConstIterator(BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int> const *);
template BSTArrayConstIterator<ColObjSaveLoad>::BSTArrayConstIterator(ColObjSaveLoad const *);
template BSTArrayConstIterator<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> const *);
template BSTArrayIterator<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *>::BSTArrayIterator(BSTEventSink<ActorValueEvents::ActorValueChangedEvent> **);
template BSTArrayIterator<BSTEventSink<BSAnimationGraphEvent> *>::BSTArrayIterator(BSTEventSink<BSAnimationGraphEvent> **);
template BSTArrayIterator<BSTEventSink<InventoryInterface::CountChangedEvent> *>::BSTArrayIterator(BSTEventSink<InventoryInterface::CountChangedEvent> **);
template BSTArrayIterator<BSTEventSink<Activation::Event> *>::BSTArrayIterator(BSTEventSink<Activation::Event> **);
template BSTArrayIterator<BSTEventSource<BSAnimationGraphEvent> *>::BSTArrayIterator(BSTEventSource<BSAnimationGraphEvent> **);
template BSTArrayIterator<BGSHeadPart *>::BSTArrayIterator(BGSHeadPart **);
template BSTArrayIterator<TBO_InstanceData *>::BSTArrayIterator(TBO_InstanceData **);
template BSTArrayIterator<TESBoundObject *>::BSTArrayIterator(TESBoundObject **);
template BSTArrayIterator<BSTTuple<TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData>>::BSTArrayIterator(BSTTuple<TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData> *);
template BSTArrayIterator<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>>::BSTArrayIterator(BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int> *);
template BSTArrayIterator<ColObjSaveLoad>::BSTArrayIterator(ColObjSaveLoad *);
template BSTArrayIterator<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> *);
template BSTDefaultScatterTable<unsigned short, bool>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>>::BSTDefaultScatterTable();
template BSTEventSource<ActorValueEvents::ActorValueChangedEvent>::BSTEventSource();
template BSTEventSource<Activation::Event>::BSTEventSource();
template BSTHashMap<unsigned short, bool, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned short, bool, BSTDefaultScatterTable<unsigned short, bool>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>>>>::BSTHashMapBase();
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTScatterTable<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<unsigned short>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<unsigned short, bool>::BSTScatterTableDefaultKVStorage(unsigned short const &, bool const &);
template BSTScatterTableDefaultKVStorage<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>>::BSTScatterTableDefaultKVStorage(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned short const &, bool const &);
template BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTSmallArray<TBO_InstanceData *, 64>::BSTSmallArray();
template BSTSmallArrayHeapAllocator<512>::BSTSmallArrayHeapAllocator();
template BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(RefrAudioUtils::RefrLoopingSoundEntry *);
template BSTSmartPointer<bhkRagdollPenetrationUtil, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTTuple<TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData>::BSTTuple(TESBoundObject *const &, TESObjectREFR::HandleOutfitItemsFunctor::SecondData const &);
template BSTTuple<bhkNPCollisionObject *, bhkNPCollisionObject *>::BSTTuple(BSTTuple<bhkNPCollisionObject *, bhkNPCollisionObject *> &&);
template BSTTuple<bhkNPCollisionObject *, bhkNPCollisionObject *>::BSTTuple(bhkNPCollisionObject *const &, bhkNPCollisionObject *const &);
template BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>::BSTTuple(BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int> &&);
template BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>::BSTTuple(NiPointer<bhkNPCollisionObjectBase> const &, unsigned int const &);
template FixedLengthMemoryManagementPol<char, 256>::FixedLengthMemoryManagementPol();
template AnimationSystemUtils::GetEventSourcePointersFunctor<BSAnimationGraphEvent>::GetEventSourcePointersFunctor(BSScrapArray<BSTEventSource<BSAnimationGraphEvent> *> &);
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::GlobalSlot<void (*)(hknpEventHandlerInput const &, hknpEvent const &)>::GlobalSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, void (*)(hknpEventHandlerInput const &, hknpEvent const &), char const *);
template NiPointer<bhkNPCollisionObjectBase>::NiPointer(NiPointer<bhkNPCollisionObjectBase> const &);
template NiPointer<bhkNPCollisionObjectBase>::NiPointer(bhkNPCollisionObjectBase *);
template NiTMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::NiTMap(unsigned int);
template NiTMapBase<DFALL<NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::NiTMapBase(unsigned int);
template NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::NiTMapItem();
template DFALL<NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>>::AllocNode::AllocNode();
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const *);
#endif
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &);
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::Iterator(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const *);
#endif
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Page **&);
template HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>>::~AsKeyStorage();
template BSStringT<char, 256, ::FixedLengthMemoryManagementPol>::~BSStringT();
template BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<Activation::Event> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSource<BSAnimationGraphEvent> *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<NiAVObject *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<TBO_InstanceData *, BSTSmallArrayHeapAllocator<512>>::~BSTArray();
template BSTArray<TESBoundObject *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTTuple<TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTTuple<bhkNPCollisionObject *, bhkNPCollisionObject *>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<ColObjSaveLoad, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512>>::~BSTArrayAllocatorFunctor();
template BSTArrayConstIterator<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<BSAnimationGraphEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<InventoryInterface::CountChangedEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<Activation::Event> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSource<BSAnimationGraphEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BGSHeadPart *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<TBO_InstanceData *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<TESBoundObject *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<ColObjSaveLoad>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<BSAnimationGraphEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<InventoryInterface::CountChangedEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<Activation::Event> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSource<BSAnimationGraphEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BGSHeadPart *>::~BSTArrayIterator();
template BSTArrayIterator<TBO_InstanceData *>::~BSTArrayIterator();
template BSTArrayIterator<TESBoundObject *>::~BSTArrayIterator();
template BSTArrayIterator<BSTTuple<TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData>>::~BSTArrayIterator();
template BSTArrayIterator<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>>::~BSTArrayIterator();
template BSTArrayIterator<ColObjSaveLoad>::~BSTArrayIterator();
template BSTArrayIterator<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayIterator();
template BSTDefaultScatterTable<unsigned short, bool>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>>::~BSTDefaultScatterTable();
template BSTEventSink<BSActiveGraphIfInactiveEvent>::~BSTEventSink();
template BSTEventSink<BSAnimationGraphEvent>::~BSTEventSink();
template BSTEventSink<BGSInventoryListEvent::Event>::~BSTEventSink();
template BSTHashMap<unsigned short, bool, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned short, bool, BSTDefaultScatterTable<unsigned short, bool>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>>>>::~BSTHashMapBase();
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTScatterTable<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<unsigned short>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTSmartPointer<ExtraDataList const, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<bhkRagdollPenetrationUtil, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template FixedLengthMemoryManagementPol<char, 256>::~FixedLengthMemoryManagementPol();
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::GlobalSlot<void (*)(hknpEventHandlerInput const &, hknpEvent const &)>::~GlobalSlot();
template NiTMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::~NiTMap();
template NiTMapBase<DFALL<NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::~NiTMapBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::~Iterator();
template void * hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::GlobalSlot<void (*)(hknpEventHandlerInput const &, hknpEvent const &)>::operator new(unsigned __int64);
template void hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::GlobalSlot<void (*)(hknpEventHandlerInput const &, hknpEvent const &)>::operator delete(void *, unsigned __int64);
template BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const & BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>::operator=(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const &);
template BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount> const &);
template NiPointer<NiLight> & NiPointer<NiLight>::operator=(NiLight *);
template BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>> & BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::operator=(BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>> const &);
template void hkEnum<hknpMaterial::TriggerType, unsigned char>::operator=(hknpMaterial::TriggerType);
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const & BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::operator=(BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(bool const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool NiPointer<BSMultiBound>::operator==(BSMultiBound *) const;
template bool BSTArrayConstIterator<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<BSAnimationGraphEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSAnimationGraphEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<InventoryInterface::CountChangedEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<InventoryInterface::CountChangedEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<Activation::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<Activation::Event> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSource<BSAnimationGraphEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSource<BSAnimationGraphEvent> *> const &) const;
template bool BSTArrayConstIterator<BGSHeadPart *>::operator!=(BSTArrayConstIterator<BGSHeadPart *> const &) const;
template bool BSTArrayConstIterator<TBO_InstanceData *>::operator!=(BSTArrayConstIterator<TBO_InstanceData *> const &) const;
template bool BSTArrayConstIterator<TESBoundObject *>::operator!=(BSTArrayConstIterator<TESBoundObject *> const &) const;
template bool BSTArrayConstIterator<BSTTuple<TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData>>::operator!=(BSTArrayConstIterator<BSTTuple<TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData>> const &) const;
template bool BSTArrayConstIterator<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>>::operator!=(BSTArrayConstIterator<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>> const &) const;
template bool BSTArrayConstIterator<ColObjSaveLoad>::operator!=(BSTArrayConstIterator<ColObjSaveLoad> const &) const;
template bool BSTArrayConstIterator<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>>::operator!=(BSTArrayConstIterator<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>> const &) const;
template bool BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>::operator!=(RefrInteraction const *) const;
template bool BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::operator!=(BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> const *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template unsigned int & BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::operator[](unsigned int);
template BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *const & BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSAnimationGraphEvent> *const & BSTArray<BSTEventSink<BSAnimationGraphEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<InventoryInterface::CountChangedEvent> *const & BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<Activation::Event> *const & BSTArray<BSTEventSink<Activation::Event> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template NiAVObject *& BSTArray<NiAVObject *, BSScrapArrayAllocator>::operator[](unsigned int);
template TBO_InstanceData *const & BSTArray<TBO_InstanceData *, BSTSmallArrayHeapAllocator<512>>::operator[](unsigned int) const;
template BSTTuple<bhkNPCollisionObject *, bhkNPCollisionObject *> & BSTArray<BSTTuple<bhkNPCollisionObject *, bhkNPCollisionObject *>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> & BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template struct EmitConversion<BSStringT<char, 256, ::FixedLengthMemoryManagementPol>, char const *>;
template struct EmitConversion<NiPointer<BSLight>, BSLight *>;
template struct EmitConversion<NiPointer<bhkNPCollisionObjectBase>, bhkNPCollisionObjectBase *>;
template RefrAudioUtils::RefrLoopingSoundEntry * BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template bhkRagdollPenetrationUtil * BSTSmartPointer<bhkRagdollPenetrationUtil, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSMultiBound * NiPointer<BSMultiBound>::operator->() const;
template CALCED_OBJECT const & BSTArrayConstIterator<CALCED_OBJECT>::operator*() const;
template BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *& BSTArrayIterator<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *>::operator*() const;
template BSTEventSink<BSAnimationGraphEvent> *& BSTArrayIterator<BSTEventSink<BSAnimationGraphEvent> *>::operator*() const;
template BSTEventSink<InventoryInterface::CountChangedEvent> *& BSTArrayIterator<BSTEventSink<InventoryInterface::CountChangedEvent> *>::operator*() const;
template BSTEventSink<Activation::Event> *& BSTArrayIterator<BSTEventSink<Activation::Event> *>::operator*() const;
template BSTEventSource<BSAnimationGraphEvent> *& BSTArrayIterator<BSTEventSource<BSAnimationGraphEvent> *>::operator*() const;
template BGSHeadPart *& BSTArrayIterator<BGSHeadPart *>::operator*() const;
template TBO_InstanceData *& BSTArrayIterator<TBO_InstanceData *>::operator*() const;
template TESBoundObject *& BSTArrayIterator<TESBoundObject *>::operator*() const;
template BSTTuple<TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData> & BSTArrayIterator<BSTTuple<TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData>>::operator*() const;
template BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int> & BSTArrayIterator<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>>::operator*() const;
template ColObjSaveLoad & BSTArrayIterator<ColObjSaveLoad>::operator*() const;
template BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> & BSTArrayIterator<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template BSTArrayConstIterator<CALCED_OBJECT> & BSTArrayConstIterator<CALCED_OBJECT>::operator++();
template BSTArrayIterator<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *> & BSTArrayIterator<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<BSAnimationGraphEvent> *> & BSTArrayIterator<BSTEventSink<BSAnimationGraphEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<InventoryInterface::CountChangedEvent> *> & BSTArrayIterator<BSTEventSink<InventoryInterface::CountChangedEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<Activation::Event> *> & BSTArrayIterator<BSTEventSink<Activation::Event> *>::operator++();
template BSTArrayIterator<BSTEventSource<BSAnimationGraphEvent> *> & BSTArrayIterator<BSTEventSource<BSAnimationGraphEvent> *>::operator++();
template BSTArrayIterator<BGSHeadPart *> & BSTArrayIterator<BGSHeadPart *>::operator++();
template BSTArrayIterator<TBO_InstanceData *> & BSTArrayIterator<TBO_InstanceData *>::operator++();
template BSTArrayIterator<TESBoundObject *> & BSTArrayIterator<TESBoundObject *>::operator++();
template BSTArrayIterator<BSTTuple<TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData>> & BSTArrayIterator<BSTTuple<TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData>>::operator++();
template BSTArrayIterator<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>> & BSTArrayIterator<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>>::operator++();
template BSTArrayIterator<ColObjSaveLoad> & BSTArrayIterator<ColObjSaveLoad>::operator++();
template BSTArrayIterator<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>> & BSTArrayIterator<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>>::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const & BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::operator++();
template bool ArrayEqualFunctor<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *, BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *>::operator()(BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *const &, BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<BSAnimationGraphEvent> *, BSTEventSink<BSAnimationGraphEvent> *>::operator()(BSTEventSink<BSAnimationGraphEvent> *const &, BSTEventSink<BSAnimationGraphEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTEventSink<InventoryInterface::CountChangedEvent> *>::operator()(BSTEventSink<InventoryInterface::CountChangedEvent> *const &, BSTEventSink<InventoryInterface::CountChangedEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<Activation::Event> *, BSTEventSink<Activation::Event> *>::operator()(BSTEventSink<Activation::Event> *const &, BSTEventSink<Activation::Event> *const &) const;
template bool ArrayEqualFunctor<TBO_InstanceData *, TBO_InstanceData *>::operator()(TBO_InstanceData *const &, TBO_InstanceData *const &) const;
template bool ArrayEqualFunctor<EquipSlotData, BGSEquipSlot const *>::operator()(EquipSlotData const &, BGSEquipSlot const *const &) const;
template bool ArrayEqualFunctor<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>>::operator()(BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> const &, BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template BSContainer::ForEachResult AnimationSystemUtils::GetEventSourcePointersFunctor<BSAnimationGraphEvent>::operator()(BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template RefrAudioUtils::RefrLoopingSoundEntry * BSTSmartPointerIntrusiveRefCount<RefrAudioUtils::RefrLoopingSoundEntry>::Acquire(RefrAudioUtils::RefrLoopingSoundEntry *);
template bhkNPCollisionObjectBase * NiPointer<bhkNPCollisionObjectBase>::Acquire(bhkNPCollisionObjectBase *);
template unsigned int BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *const &);
template unsigned int BSTArray<BSTEventSink<BSAnimationGraphEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSAnimationGraphEvent> *const &);
template unsigned int BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<InventoryInterface::CountChangedEvent> *const &);
template unsigned int BSTArray<BSTEventSink<Activation::Event> *, BSTArrayHeapAllocator>::Add(BSTEventSink<Activation::Event> *const &);
template unsigned int BSTArray<NiAVObject *, BSScrapArrayAllocator>::Add(NiAVObject *const &);
template unsigned int BSTArray<TBO_InstanceData *, BSTSmallArrayHeapAllocator<512>>::Add(TBO_InstanceData *const &);
template unsigned int BSTArray<TESBoundObject *, BSScrapArrayAllocator>::Add(TESBoundObject *&&);
template unsigned int BSTArray<BSTTuple<bhkNPCollisionObject *, bhkNPCollisionObject *>, BSScrapArrayAllocator>::Add(BSTTuple<bhkNPCollisionObject *, bhkNPCollisionObject *> &&);
template unsigned int BSTArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>, BSScrapArrayAllocator>::Add(BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int> &&);
template unsigned int BSTArray<ColObjSaveLoad, BSScrapArrayAllocator>::Add(ColObjSaveLoad const &);
template unsigned int BSTArray<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::Add(BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Add(bhkNPCollisionObject *&&);
template unsigned int BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Add(HavokBodySaveLoad const &);
template unsigned int BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<BSAnimationGraphEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<Activation::Event> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSource<BSAnimationGraphEvent> *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<NiAVObject *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<TBO_InstanceData *, BSTSmallArrayHeapAllocator<512>>::AddUninitialized();
template unsigned int BSTArray<TESBoundObject *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<bhkNPCollisionObject *, bhkNPCollisionObject *>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<ColObjSaveLoad, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512>>::Allocate(unsigned int, unsigned int) const;
template BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template bool BSTSmallArrayHeapAllocator<512>::Allocate(unsigned int, unsigned int);
template void * DFALL<NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>>::Allocate();
template unsigned __int64 FixedLengthMemoryManagementPol<char, 256>::Allocate(unsigned __int64, char *&);
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl();
template void BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<BSAnimationGraphEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<Activation::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSource<BSAnimationGraphEvent> *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<NiAVObject *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<TBO_InstanceData *, BSTSmallArrayHeapAllocator<512>>::Clear(bool);
template void BSTArray<TESBoundObject *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<bhkNPCollisionObject *, bhkNPCollisionObject *>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<ColObjSaveLoad, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::Clear(bool);
template void BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void NiTMapBase<DFALL<NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::ClearValue(NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> *);
template void BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned short const &, bool const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSStringT<char, 256, ::FixedLengthMemoryManagementPol>::CopyFrom(unsigned __int64, char const *, unsigned __int64);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512>>::Deallocate() const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTSmallArrayHeapAllocator<512>::Deallocate();
template void DFALL<NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>>::Deallocate(void *);
template void FixedLengthMemoryManagementPol<char, 256>::Deallocate(char *&);
template void NiTMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::DeleteItem(NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> *);
template void NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSPortal *>::DeleteItem(NiTListItem<BSPortal *> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSAnimationGraphEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Activation::Event> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSource<BSAnimationGraphEvent> *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiAVObject *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TBO_InstanceData *, BSTSmallArrayHeapAllocator<512>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESBoundObject *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<bhkNPCollisionObject *, bhkNPCollisionObject *>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<ColObjSaveLoad, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl();
template void * NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSPortal *>::FindPos(BSPortal *const &, void *) const;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned short, bool, BSTDefaultScatterTable<unsigned short, bool>>>::GetAt(unsigned short const &, bool &) const;
template bool BSTHashMapBase<BSTHashMapTraits<TESTopic const *, BGSScene *, BSTDefaultScatterTable<TESTopic const *, BGSScene *>>>::GetAt(TESTopic const *const &, BGSScene *&) const;
template BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned short const &) const;
template BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESTopic const *const &) const;
template BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &) const;
template NiControllerSequence *& NiTSet<NiControllerSequence *, NiTMallocInterface<NiControllerSequence *>>::GetAt(unsigned int);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned short const &, bool &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(TESTopic const *const &, BGSScene *&) const;
template struct Emit<OBJ_REFR * (TESObjectREFR::*)(), &TESObjectREFR::GetData>;
template bhkTTNode<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> * bhkTTNode<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::GetEntry(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>);
template BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const *);
template struct Emit<BShkbAnimationGraph * (*)(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> &), &GetPtr>;
template struct Emit<bool (TESObjectREFR::*)() const, &TESObjectREFR::GetRefOriginalPersistent>;
template struct Emit<bool (TESObjectREFR::*)() const, &TESObjectREFR::GetRefPermanentlyDeleted>;
template struct Emit<bool (TESObjectREFR::*)() const, &TESObjectREFR::GetRefSearchForLights>;
template struct Emit<bool (TESActorBaseData::*)() const, &TESActorBaseData::GetRespawn>;
template struct Emit<bool (BGSSaveLoadGame::*)() const, &BGSSaveLoadGame::GetSaveGameSaving>;
template unsigned int NiTSet<NiControllerSequence *, NiTMallocInterface<NiControllerSequence *>>::GetSize() const;
template unsigned int BSTScatterTableDefaultHashPolicy<unsigned short>::Hash(unsigned short const &) const;
template BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSStringT<char, 256, ::FixedLengthMemoryManagementPol>::Init();
template bool BSTArray<BSTEventSource<BSAnimationGraphEvent> *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTTuple<bhkNPCollisionObject *, bhkNPCollisionObject *>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<ColObjSaveLoad, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *);
template bool NiTMapBase<DFALL<NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::IsKeysEqual(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>) const;
template unsigned int NiTMapBase<DFALL<NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::KeyToHashIndex(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>) const;
template void BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSAnimationGraphEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Activation::Event> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> * NiTMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::NewItem();
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned short const &, bool const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTEventSource<ActorValueEvents::ActorValueChangedEvent>::Notify(ActorValueEvents::ActorValueChangedEvent const &);
template void BSTEventSource<BSAnimationGraphEvent>::Notify(BSAnimationGraphEvent const &);
template void BSTEventSource<InventoryInterface::CountChangedEvent>::Notify(InventoryInterface::CountChangedEvent const &);
template void BSTEventSource<Activation::Event>::Notify(Activation::Event const &);
template unsigned int BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::QAllocSize() const;
template unsigned int BSTSmallArrayHeapAllocator<512>::QAllocSize() const;
template void const * BSTOptional<COMMAND_TYPE>::QBuffer() const;
template void * BSTSmallArrayHeapAllocator<512>::QBuffer();
template void const * BSTSmallArrayHeapAllocator<512>::QBuffer() const;
template bool BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>>>>::QContainsKey(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKey(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKeyImpl(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &) const;
template struct Emit<unsigned int (TESObjectREFR::FindLeveledItemObjectFunctor::*)() const, &TESObjectREFR::FindLeveledItemObjectFunctor::QCount>;
template bool BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template struct Emit<bool (TESObjectREFR::IsObjectStackEquippedFunctor::*)() const, &TESObjectREFR::IsObjectStackEquippedFunctor::QEquipped>;
template struct Emit<bool (TESObjectREFR::FindLeveledItemObjectFunctor::*)() const, &TESObjectREFR::FindLeveledItemObjectFunctor::QFound>;
template struct Emit<bool (TESObjectREFR::FindRefFunctor::*)() const, &TESObjectREFR::FindRefFunctor::QFound>;
template struct Emit<TESBoundObject * (TESObjectREFR::FindLeveledItemObjectFunctor::*)() const, &TESObjectREFR::FindLeveledItemObjectFunctor::QFoundObj>;
template struct Emit<unsigned int (TESObjectREFR::FindLeveledItemObjectFunctor::*)() const, &TESObjectREFR::FindLeveledItemObjectFunctor::QFoundStackID>;
template struct Emit<unsigned int (TESObjectREFR::FindRefFunctor::*)() const, &TESObjectREFR::FindRefFunctor::QFoundStackID>;
template struct Emit<bool (TESObjectREFR::*)(unsigned char) const, &TESObjectREFR::QHasExtra>;
template bool BSTSingletonSDMBase<BSTSDMTraits<AnimationObjects, BSTSingletonSDMOpStaticBuffer<AnimationObjects>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<DynamicNavmesh, BSTSingletonSDMOpStaticBuffer<DynamicNavmesh>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<ModelLoader, BSTSingletonSDMOpStaticBuffer<ModelLoader>>>::QInitialized();
template IStaticAvoidNodeManager & BSTSingletonExplicit<IStaticAvoidNodeManager>::QInstance();
template ActorEquipManager & BSTSingletonSDM<ActorEquipManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template AnimationObjects & BSTSingletonSDM<AnimationObjects, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template ActorEquipManager & BSTSingletonSDMBase<BSTSDMTraits<ActorEquipManager, BSTSingletonSDMOpStaticBuffer<ActorEquipManager>>>::QInstance();
template AnimationObjects & BSTSingletonSDMBase<BSTSDMTraits<AnimationObjects, BSTSingletonSDMOpStaticBuffer<AnimationObjects>>>::QInstance();
template TESObjectARMO::InstanceData const * BGSObjectInstanceT<TESObjectARMO>::QInstanceData() const;
template ActorEquipManager *& BSTSingletonSDMBase<BSTSDMTraits<ActorEquipManager, BSTSingletonSDMOpStaticBuffer<ActorEquipManager>>>::QInstancePtr();
template AnimationObjects *& BSTSingletonSDMBase<BSTSDMTraits<AnimationObjects, BSTSingletonSDMOpStaticBuffer<AnimationObjects>>>::QInstancePtr();
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>>::QKey() const;
template unsigned short const & BSTScatterTableDefaultKVStorage<unsigned short, bool>::QKey() const;
template unsigned short const & BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template struct Emit<bool (TESObjectREFR::*)() const, &TESObjectREFR::QLODRespectsEnableState>;
template unsigned __int64 BSStringT<char, 256, ::FixedLengthMemoryManagementPol>::QMaxLength() const;
template bhkTTNode<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> * bhkTTNode<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::QNext();
template struct Emit<bool (BGSInventoryList::CanUnequipObjectFunctor::*)() const, &BGSInventoryList::CanUnequipObjectFunctor::QOK>;
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> bhkTTNode<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::QReference();
template struct Emit<bool (TESObjectREFR::*)() const, &TESObjectREFR::QRespawnFlag>;
template unsigned int BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template char const * BSStringT<char, 256, ::FixedLengthMemoryManagementPol>::QString() const;
template BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount> const & HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>>::QValue() const;
template COMMAND_TYPE const & BSTOptional<COMMAND_TYPE>::QValue() const;
template bool const & BSTScatterTableDefaultKVStorage<unsigned short, bool>::QValue() const;
template bool const & BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount> const & BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template COMMAND_TYPE const & BSTValueEventSource<PlayerCommandTypeEvent>::QValue() const;
template IStaticAvoidNodeManager *& BSTSingletonExplicit<IStaticAvoidNodeManager>::QinstancePtr();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<512>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template void BSTEventSource<Activation::Event>::RegisterSink(BSTEventSink<Activation::Event> *);
template void BSTEventSource<BGSInventoryListEvent::Event>::RegisterSink(BSTEventSink<BGSInventoryListEvent::Event> *);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTSmartPointerIntrusiveRefCount<ExtraDataList const>::Release(ExtraDataList const *);
template void BSTSmartPointerIntrusiveRefCount<RefrAudioUtils::RefrLoopingSoundEntry>::Release(RefrAudioUtils::RefrLoopingSoundEntry *);
template void BSTSmartPointerIntrusiveRefCount<bhkRagdollPenetrationUtil>::Release(bhkRagdollPenetrationUtil *);
template bool BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>>>>::Remove(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template void NiTMapBase<DFALL<NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::RemoveAll();
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAtImpl(BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const &);
template struct Emit<void (TESObjectREFR::*)(), &TESObjectREFR::RemoveDefaultLeveledItems>;
template void BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSAnimationGraphEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Activation::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSPortal * NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSPortal *>::RemoveHead();
template void BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template BSPortal * NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSPortal *>::RemovePos(void *&);
template BSPortal * NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSPortal *>::RemoveTail();
template void * BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Reserve();
template int BSStringT<char, 256, ::FixedLengthMemoryManagementPol>::SPrintF(char const *, ...);
template void HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>>::Set(HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>> const &);
template bool BSStringT<char, 256, ::FixedLengthMemoryManagementPol>::Set(char const *, unsigned __int64);
template struct Emit<void (bhkPhysicsSystem::*)(bool), &bhkPhysicsSystem::SetActivateOnAdd>;
template bool BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::SetAllocSize(unsigned int);
template bool BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned short, bool, BSTDefaultScatterTable<unsigned short, bool>>>::SetAt(unsigned short const &, bool const &);
template bool BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>>>>::SetAt(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned short const &, bool const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount> const &);
template void NiTFlags<unsigned char, BSValueNode>::SetBit(bool, unsigned char);
template void BSStringT<char, 256, ::FixedLengthMemoryManagementPol>::SetLength(unsigned __int64);
template void BSStringT<char, 256, ::FixedLengthMemoryManagementPol>::SetMaxLength(unsigned __int64);
template struct Emit<void (TESObjectREFR::AddOutfitFunctor::*)(BGSOutfit *), &TESObjectREFR::AddOutfitFunctor::SetOutfit>;
template struct Emit<void (TESObjectREFR::*)(bool), &TESObjectREFR::SetRefPermanentlyDeleted>;
template struct Emit<void (*)(ExtraDataList &, unsigned int, TESObjectREFR::HandleOutfitItemsFunctor::SecondData &), &TESObjectREFR::HandleOutfitItemsFunctor::SetSecondDataAsStackIndex>;
template bool BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>>::SetValue(BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTScatterTableDefaultKVStorage<unsigned short, bool>::SetValue(bool const &);
template void BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>::SetValue(bool const &);
template void BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>::SetValue(BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount> const &);
template void NiTMapBase<DFALL<NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::SetValue(NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>);
template void BSTEventSource<Activation::Event>::UnregisterSink(BSTEventSink<Activation::Event> *);
template void BSTEventSource<BGSInventoryListEvent::Event>::UnregisterSink(BSTEventSink<BGSInventoryListEvent::Event> *);
template int BSStringT<char, 256, ::FixedLengthMemoryManagementPol>::VSPrintF(char const *, char *);
template BSTArrayIterator<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *> BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSAnimationGraphEvent> *> BSTArray<BSTEventSink<BSAnimationGraphEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<InventoryInterface::CountChangedEvent> *> BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<Activation::Event> *> BSTArray<BSTEventSink<Activation::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSource<BSAnimationGraphEvent> *> BSTArray<BSTEventSource<BSAnimationGraphEvent> *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BGSHeadPart *> BSTArray<BGSHeadPart *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<TBO_InstanceData *> BSTArray<TBO_InstanceData *, BSTSmallArrayHeapAllocator<512>>::begin();
template BSTArrayIterator<TESBoundObject *> BSTArray<TESBoundObject *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<TESBoundObject *> BSTArray<TESBoundObject *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTTuple<TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData>> BSTArray<BSTTuple<TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>> BSTArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>, BSScrapArrayAllocator>::begin();
template BSTArrayConstIterator<CALCED_OBJECT> BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>::begin() const;
template BSTArrayIterator<ColObjSaveLoad> BSTArray<ColObjSaveLoad, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::begin();
template void hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::GlobalSlot<void (*)(hknpEventHandlerInput const &, hknpEvent const &)>::call(hknpEventHandlerInput const &, hknpEvent const &);
template BSTArrayIterator<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *> BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<BSAnimationGraphEvent> *> BSTArray<BSTEventSink<BSAnimationGraphEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<InventoryInterface::CountChangedEvent> *> BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<Activation::Event> *> BSTArray<BSTEventSink<Activation::Event> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSource<BSAnimationGraphEvent> *> BSTArray<BSTEventSource<BSAnimationGraphEvent> *, BSScrapArrayAllocator>::end();
template BSTArrayIterator<BGSHeadPart *> BSTArray<BGSHeadPart *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<TBO_InstanceData *> BSTArray<TBO_InstanceData *, BSTSmallArrayHeapAllocator<512>>::end();
template BSTArrayIterator<TESBoundObject *> BSTArray<TESBoundObject *, BSScrapArrayAllocator>::end();
template BSTArrayIterator<TESBoundObject *> BSTArray<TESBoundObject *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTTuple<TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData>> BSTArray<BSTTuple<TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData>, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>> BSTArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>, BSScrapArrayAllocator>::end();
template BSTArrayConstIterator<CALCED_OBJECT> BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>::end() const;
template BSTArrayIterator<ColObjSaveLoad> BSTArray<ColObjSaveLoad, BSScrapArrayAllocator>::end();
template BSTArrayIterator<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::end();
template unsigned int hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::GlobalSlot<void (*)(hknpEventHandlerInput const &, hknpEvent const &)>::matchMethod(void const *, int) const;
template void hkFlags<void, int>::orWith(int);

#ifdef BETAVERSION
template short BSLimit<short>(short, short, short);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor>(BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESObjectREFR const *const &, BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor &);
template void BGSInventoryList::ForEach<CollectUsedUniqueIDsVisitor>(CollectUsedUniqueIDsVisitor &) const;
template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<InitWornFunctor>(InitWornFunctor &) const;
template void TESObjectREFR::ForEachEquippedItem<FindEquippedObjFunctor>(FindEquippedObjFunctor &) const;
template void TESObjectREFR::ForEachEquippedItem<TESObjectREFR::IsObjectStackEquippedFunctor>(TESObjectREFR::IsObjectStackEquippedFunctor &) const;
template BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList<CollectUsedUniqueIDsVisitor>(CollectUsedUniqueIDsVisitor &) const;
template BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList<FindFormIDFunctor>(FindFormIDFunctor &) const;
template BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList<FindOutfitFunctor>(FindOutfitFunctor &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSFixedString>(BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESObjectREFR const *const &, BSFixedString &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (TESObjectREFR const *const &, BSFixedString const &)>(void (&)(TESObjectREFR const *const &, BSFixedString const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESObjectREFR const *const &, BSFixedString const &, BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(TESObjectREFR const *const &, BSFixedString const &, BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template TESForm *&& std::forward<TESForm *>(TESForm *&);
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> && std::forward<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> &);
template ExtraDataList & mustDerefHelper::mustDerefT<BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount>>(BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> const &, char const *);
template ExtraDataList & mustDerefHelper::mustDerefT<ExtraDataList>(ExtraDataList *, char const *);
template BSTDefaultScatterTable<TESObjectREFR const *, BSFixedString>::BSTDefaultScatterTable();
template BSTHashMap<TESObjectREFR const *, BSFixedString, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<TESObjectREFR const *, BSFixedString, BSTDefaultScatterTable<TESObjectREFR const *, BSFixedString>>>::BSTHashMapBase();
template BSTScatterTable<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<TESObjectREFR const *, BSFixedString>::BSTScatterTableDefaultKVStorage(TESObjectREFR const *const &, BSFixedString const &);
template BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, TESObjectREFR const *const &, BSFixedString const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template std::allocator<std::_Func_class<TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator(std::allocator<std::_Func_class<TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>> const &);
template std::allocator<std::_Func_class<TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator();
template std::allocator<std::_Func_class<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator(std::allocator<std::_Func_class<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>> const &);
template std::allocator<std::_Func_class<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator();
template std::allocator<std::_Func_class<void, TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator(std::allocator<std::_Func_class<void, TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>> const &);
template std::allocator<std::_Func_class<void, TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator();
template std::allocator<std::_Func_class<void, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator(std::allocator<std::_Func_class<void, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>> const &);
template std::allocator<std::_Func_class<void, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator();
template BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::AlwaysMatchExtractValueFunctor(BSFixedString *);
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::Iterator(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTDefaultScatterTable<TESObjectREFR const *, BSFixedString>::~BSTDefaultScatterTable();
template BSTHashMap<TESObjectREFR const *, BSFixedString, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<TESObjectREFR const *, BSFixedString, BSTDefaultScatterTable<TESObjectREFR const *, BSFixedString>>>::~BSTHashMapBase();
template BSTScatterTable<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<TESObjectREFR const *, BSFixedString>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template std::_Func_base<TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base();
template std::_Func_base<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base();
template std::_Func_base<void, TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base();
template std::_Func_base<void, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base();
template std::_Func_class<TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class();
template std::_Func_class<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class();
template std::_Func_class<void, TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class();
template std::_Func_class<void, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class();
template std::function<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ()>::~function();
template std::function<TESForm * ()>::~function();
template std::function<void (TESForm *)>::~function();
template std::function<void (BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>)>::~function();
template void BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSFixedString const &);
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> std::_Func_class<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()() const;
template void std::_Func_class<void, TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(TESForm *) const;
template void std::_Func_class<void, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::operator()(TESObjectREFR const *const &, BSFixedString const &) const;
template BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, TESObjectREFR const *const &, BSFixedString const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTHashMapBase<BSTHashMapTraits<TESObjectREFR const *, BSFixedString, BSTDefaultScatterTable<TESObjectREFR const *, BSFixedString>>>::GetAt(TESObjectREFR const *const &, BSFixedString &) const;
template BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESObjectREFR const *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(TESObjectREFR const *const &, BSFixedString &) const;
template BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(TESObjectREFR const *const &, BSFixedString const &);
template bool BSTOptional<COMMAND_TYPE>::QHasValue() const;
template TESObjectREFR const *const & BSTScatterTableDefaultKVStorage<TESObjectREFR const *, BSFixedString>::QKey() const;
template TESObjectREFR const *const & BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSFixedString const & BSTScatterTableDefaultKVStorage<TESObjectREFR const *, BSFixedString>::QValue() const;
template BSFixedString const & BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template bool BSTHashMapBase<BSTHashMapTraits<TESObjectREFR const *, BSFixedString, BSTDefaultScatterTable<TESObjectREFR const *, BSFixedString>>>::RemoveAt(TESObjectREFR const *const &, BSFixedString &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAt(BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESObjectREFR const *const &, BSFixedString &);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAtImpl(TESObjectREFR const *const &, BSFixedString &);
template bool BSTHashMapBase<BSTHashMapTraits<TESObjectREFR const *, BSFixedString, BSTDefaultScatterTable<TESObjectREFR const *, BSFixedString>>>::SetAt(TESObjectREFR const *const &, BSFixedString const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(TESObjectREFR const *const &, BSFixedString const &);
template struct Emit<void (TESObjectREFR::*)(bool), &TESObjectREFR::SetIsGroundPiece>;
template struct Emit<void (TESObjectREFR::*)(bool), &TESObjectREFR::SetLODRespectsEnableState>;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<TESObjectREFR const *, BSFixedString>::SetValue(BSFixedString const &);
template void BSTScatterTableEntry<TESObjectREFR const *, BSFixedString, ::BSTScatterTableDefaultKVStorage>::SetValue(BSFixedString const &);
template bool std::_Func_class<TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
template bool std::_Func_class<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
template bool std::_Func_class<void, TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
template bool std::_Func_class<void, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
template void std::_Func_class<TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
template void std::_Func_class<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
template void std::_Func_class<void, TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<void, TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
template void std::_Func_class<void, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<void, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
template void std::_Func_class<TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Tidy();
template void std::_Func_class<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Tidy();
template void std::_Func_class<void, TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Tidy();
template void std::_Func_class<void, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Tidy();
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, TESObjectREFR * a0, unsigned short a1, BGSOutfit * a2) { ::new (p) TESObjectREFR::AddOutfitFunctor(a0, a1, a2); }
void EmitCall2(void *p, const BGSObjectInstance & a0, BGSInventoryEquipSlotIndex a1) { ::new (p) BGSInventoryList::CanUnequipObjectFunctor(a0, a1); }
void EmitCall3(void *p, unsigned int a0) { ::new (p) TESObjectREFR::FindLeveledItemObjectFunctor(a0); }
void EmitCall4(void *p, TESObjectREFR & a0) { ::new (p) TESObjectREFR::FindRefFunctor(a0); }
void EmitCall5(void *p, TESBoundObject * a0, unsigned int a1) { ::new (p) TESObjectREFR::IsObjectStackEquippedFunctor(a0, a1); }
#pragma inline_depth()
