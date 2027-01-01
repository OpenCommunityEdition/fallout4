// The inline functions and templates of headers that the original's compiler wrote out for TESScriptFunctions.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) DefaultMessageBoxCallback;
class __declspec(dllexport) TrapData;
class __declspec(dllexport) BSInputEnableLayer;
class __declspec(dllexport) CombatController;
class __declspec(dllexport) BSTestObjects;
class __declspec(dllexport) BGSQuestObjective;
class __declspec(dllexport) Main;
class __declspec(dllexport) TESQuestStage;
class __declspec(dllexport) ActorState;
class __declspec(dllexport) TESImageSpaceModifier;
class __declspec(dllexport) BGSMessage;
class __declspec(dllexport) Actor;
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) bhkCharacterController;
class __declspec(dllexport) BGSBodyPart;
class __declspec(dllexport) BGSReferenceEffect;
class __declspec(dllexport) BGSInstancedQuestObjective;
class __declspec(dllexport) ActorValueInfo;
struct __declspec(dllexport) QUEST_STAGE_DATA;
class __declspec(dllexport) ActorValue;
class __declspec(dllexport) BGSRelationshipChangeRankEvent;
class __declspec(dllexport) BGSScriptEvent;
class __declspec(dllexport) BGSBaseAlias;
class __declspec(dllexport) TESTopic;
class __declspec(dllexport) TESQuest;
class __declspec(dllexport) BGSDialogueBranch;
class __declspec(dllexport) TESObjectDOOR;
class __declspec(dllexport) BGSEncounterZone;
class __declspec(dllexport) TESFaction;
class __declspec(dllexport) hkbBehaviorGraph;
class __declspec(dllexport) hknpMotion;
class __declspec(dllexport) hkHalf;
class __declspec(dllexport) hkbBehaviorGraphData;
#ifdef BETAVERSION
class __declspec(dllexport) TESQuestStageItem;
class __declspec(dllexport) BSPathingRequest;
class __declspec(dllexport) BSPathingGoal;
class __declspec(dllexport) BSAwardsSystemUtility;
#endif

#include <functional>
#include <xmmintrin.h>
#include <xtr1common>
#include "bsanimation/animationfilemanagersingleton.h"
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bshkbanimationgraph.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/bstscrapstlallocator.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsattachtechniques.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstestobjects.h"
#include "bsmain/bstexturedb.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/ui.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bspathingdoor.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actorstate.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/hitdata.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/audio/tesaudio.h"
#include "game/interface/helpmessagemanager.h"
#include "game/interface/menus/bartermenu.h"
#include "game/interface/uimessagedata.h"
#include "game/magic/modelreferenceeffect.h"
#include "game/magic/referenceeffect.h"
#include "game/misc/bgsimpactmanager.h"
#include "game/misc/main.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphdata.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphstringdata.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotion.h"
#include "shared/ai/actorvalue.h"
#include "shared/animation/animationsystemutils_visitor.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/events/bgsmiscevents.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesactorbasedata.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/havok/testraplistener.h"
#include "shared/misc/bgsinventoryequipslots.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/misc/xgamesetting.h"
#include "shared/pathfinding/pathing/teleportpath.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsbodypart.h"
#include "shared/tesforms/character/bgsbodypartdata.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/character/bgsdialoguebranch.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/character/bgsheadpart.h"
#include "shared/tesforms/character/bgsinstancedquestobjective.h"
#include "shared/tesforms/character/bgsquestobjective.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/tesqueststage.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/gameplay/bgsmessage.h"
#include "shared/tesforms/gameplay/tesscript.h"
#include "shared/tesforms/gameplay/tesscriptfunctions.local.h"
#include "shared/tesforms/objects/bgsartobject.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectdoor.h"
#include "shared/tesforms/world/bgsencounterzone.h"
#include "shared/tesforms/world/bgsreferenceeffect.h"
#include "shared/tesforms/world/imagespacemodifierinstance.h"
#include "shared/tesforms/world/tesimagespacemodifier.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"
#ifdef BETAVERSION
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bssystemutilities/bsawardssystemutility.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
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
template unsigned int BSTArray<TESForm *, BSTArrayHeapAllocator>::Add<TESBoundObject *>(TESBoundObject *);
template unsigned int BGSStoryEventManager::AddEvent<BGSRelationshipChangeRankEvent>(BGSRelationshipChangeRankEvent const &);
template unsigned int BGSStoryEventManager::AddEvent<BGSScriptEvent>(BGSScriptEvent const &);
template void BSTArray<TESForm *, BSTArrayHeapAllocator>::ConstructItems<TESBoundObject *>(unsigned int, unsigned int, TESBoundObject *);
template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<DisplayInventoryFunctor>(DisplayInventoryFunctor &) const;
template void BGSInventoryList::ForEach<DisplayInventoryFunctor>(DisplayInventoryFunctor &) const;
template void BGSInventoryList::ForEach<GatherDataFunctor>(GatherDataFunctor &) const;
template void BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::VisithkbGraphFunctor<SetAnimationGraphVarFunctor>>(AnimationSystemUtils::VisithkbGraphFunctor<SetAnimationGraphVarFunctor> &);
template void TESDataHandler::ForEachFormOfType<ModifyMapMarkerFunctor>(ENUM_FORM_ID, ModifyMapMarkerFunctor &);
template void TESObjectREFR::ForEachInventoryItem<DisplayInventoryFunctor>(DisplayInventoryFunctor &, bool) const;
template void TESObjectREFR::ForEachInventoryItem<GatherDataFunctor>(GatherDataFunctor &, bool) const;
template ModelReferenceEffect * ReferenceEffect::InstantiateTransientHitEffect<BGSArtObject, ModelReferenceEffect>(TESObjectREFR *, BGSArtObject *, float, TESObjectREFR *, bool, bool, NiAVObject *, bool);
template bool BShkbAnimationGraph::SetVariable<int>(BSFixedString const &, int const &);
template bool BShkbAnimationGraph::SetVariable<float>(BSFixedString const &, float const &);
template bool BShkbAnimationGraph::SetVariable<NiPoint3>(BSFixedString const &, NiPoint3 const &);
template bool BShkbAnimationGraph::SetVariable<bool>(BSFixedString const &, bool const &);
template void BSAnimationGraphManager::VisitActiveGraph<RequestIdleFunctor>(RequestIdleFunctor const &) const;
template BSFixedString & std::forward<BSFixedString &>(BSFixedString &);
template void hkVector4f::load<4, (hkMathIoMode)2>(hkHalf const *);
template void hkSimdFloat32::setReciprocal<(hkMathAccuracyMode)1, (hkMathDivByZeroMode)1>(hkSimdFloat32 const &);
template BSScrapArray<BGSHeadPart *>::BSScrapArray();
template BSScrapArray<TESNPC *>::BSScrapArray();
template BSTArray<BGSHeadPart *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>>::BSTArray();
template BSTArray<TESForm *, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<TESNPC *, BSScrapArrayAllocator>::BSTArray();
template BSTArrayConstIterator<BGSQuestObjective *>::BSTArrayConstIterator(BGSQuestObjective *const *);
template BSTArrayConstIterator<TESFaction *>::BSTArrayConstIterator(TESFaction *const *);
template BSTArrayConstIterator<TESQuestStage *>::BSTArrayConstIterator(TESQuestStage *const *);
template BSTArrayConstIterator<BGSInstancedQuestObjective>::BSTArrayConstIterator(BGSInstancedQuestObjective const *);
template BSTArrayIterator<TESFaction *>::BSTArrayIterator(TESFaction **);
template BSTArrayIterator<BGSInstancedQuestObjective>::BSTArrayIterator(BGSInstancedQuestObjective *);
template BSTSmallArray<TESFaction *, 128>::BSTSmallArray();
template BSTSmallArrayHeapAllocator<1024>::BSTSmallArrayHeapAllocator();
template BSTSmartPointer<REFREventCallbacks::IEventCallback, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template AnimationSystemUtils::VisithkbGraphFunctor<SetAnimationGraphVarFunctor>::VisithkbGraphFunctor(SetAnimationGraphVarFunctor &);
template BSTArray<BGSHeadPart *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>>::~BSTArray();
template BSTArray<TESNPC *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<BGSQuestObjective *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<TESFaction *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<TESQuestStage *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BGSInstancedQuestObjective>::~BSTArrayConstIterator();
template BSTArrayIterator<TESFaction *>::~BSTArrayIterator();
template BSTArrayIterator<BGSInstancedQuestObjective>::~BSTArrayIterator();
template BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTThreadScrapFunction<void (BSFixedString &)>::~BSTThreadScrapFunction();
template std::_Func_base<void, BSFixedString &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base();
template std::_Func_class<void, BSFixedString &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class();
template std::function<void (BSFixedString &)>::~function();
template SettingT<GameSettingCollection> const & SettingT<GameSettingCollection>::operator=(int);
template SettingT<GameSettingCollection> const & SettingT<GameSettingCollection>::operator=(unsigned int);
template SettingT<GameSettingCollection> const & SettingT<GameSettingCollection>::operator=(char const *);
template SettingT<GameSettingCollection> const & SettingT<GameSettingCollection>::operator=(bool);
template SettingT<INISettingCollection> const & SettingT<INISettingCollection>::operator=(unsigned int);
template SettingT<INISettingCollection> const & SettingT<INISettingCollection>::operator=(char const *);
template bool BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>::operator==(BSPathingDoor const *) const;
template bool BSTArrayConstIterator<BGSQuestObjective *>::operator!=(BSTArrayConstIterator<BGSQuestObjective *> const &) const;
template bool BSTArrayConstIterator<TESFaction *>::operator!=(BSTArrayConstIterator<TESFaction *> const &) const;
template bool BSTArrayConstIterator<TESQuestStage *>::operator!=(BSTArrayConstIterator<TESQuestStage *> const &) const;
template bool BSTArrayConstIterator<BGSInstancedQuestObjective>::operator!=(BSTArrayConstIterator<BGSInstancedQuestObjective> const &) const;
template bool BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>::operator!=(BSPathingDoor const *) const;
template TESNPC *& BSTArray<TESNPC *, BSScrapArrayAllocator>::operator[](unsigned int);
template ParentSpaceNode & BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>::operator[](unsigned int);
template TeleportLink & BSTArray<TeleportLink, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::operator[](unsigned int);
template hkStringPtr & hkArrayBase<hkStringPtr>::operator[](int);
template hkbVariableInfo & hkArrayBase<hkbVariableInfo>::operator[](int);
template struct EmitConversion<hkEnum<hkbVariableInfo::VariableType, signed char>, hkbVariableInfo::VariableType>;
template struct EmitConversion<hkRefPtr<hkbBehaviorGraphData>, hkbBehaviorGraphData *>;
template struct EmitConversion<hkRefPtr<hkbBehaviorGraphStringData>, hkbBehaviorGraphStringData *>;
template ImageSpaceModifierInstance * NiPointer<ImageSpaceModifierInstance>::operator->() const;
template BGSQuestObjective *const & BSTArrayConstIterator<BGSQuestObjective *>::operator*() const;
template TESQuestStage *const & BSTArrayConstIterator<TESQuestStage *>::operator*() const;
template TESFaction *& BSTArrayIterator<TESFaction *>::operator*() const;
template BGSInstancedQuestObjective & BSTArrayIterator<BGSInstancedQuestObjective>::operator*() const;
template BSTArrayConstIterator<BGSQuestObjective *> & BSTArrayConstIterator<BGSQuestObjective *>::operator++();
template BSTArrayConstIterator<TESQuestStage *> & BSTArrayConstIterator<TESQuestStage *>::operator++();
template BSTArrayIterator<TESFaction *> & BSTArrayIterator<TESFaction *>::operator++();
template BSTArrayIterator<BGSInstancedQuestObjective> & BSTArrayIterator<BGSInstancedQuestObjective>::operator++();
template BSContainer::ForEachResult AnimationSystemUtils::VisithkbGraphFunctor<SetAnimationGraphVarFunctor>::operator()(BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount> &);
template void BSTArray<BGSHeadPart *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>>::Clear(bool);
template void BSTArray<TESNPC *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::Clear(bool);
template struct Emit<void (*)(), &Script::ClearButtonPressed>;
template void BSTArray<BGSHeadPart *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESNPC *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template struct Emit<bool (TESActorBaseData::*)() const, &TESActorBaseData::GetNoRumors>;
template bool BSTArray<TESForm *, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template struct Emit<const BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> * (ProcessLists::*)() const, &ProcessLists::QAllProcessArrays>;
template bool BSTSingletonSDMBase<BSTSDMTraits<UI, BSTSingletonSDMOpStaticBuffer<UI>>>::QInitialized();
template BGSImpactManager & BSTSingletonSDM<BGSImpactManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template HelpMessageManager & BSTSingletonSDM<HelpMessageManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template TESAudio::ScriptedMusicState & BSTSingletonSDM<TESAudio::ScriptedMusicState, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BGSImpactManager & BSTSingletonSDMBase<BSTSDMTraits<BGSImpactManager, BSTSingletonSDMOpStaticBuffer<BGSImpactManager>>>::QInstance();
template HelpMessageManager & BSTSingletonSDMBase<BSTSDMTraits<HelpMessageManager, BSTSingletonSDMOpStaticBuffer<HelpMessageManager>>>::QInstance();
template TESAudio::ScriptedMusicState & BSTSingletonSDMBase<BSTSDMTraits<TESAudio::ScriptedMusicState, BSTSingletonSDMOpStaticBuffer<TESAudio::ScriptedMusicState>>>::QInstance();
template BGSImpactManager *& BSTSingletonSDMBase<BSTSDMTraits<BGSImpactManager, BSTSingletonSDMOpStaticBuffer<BGSImpactManager>>>::QInstancePtr();
template HelpMessageManager *& BSTSingletonSDMBase<BSTSDMTraits<HelpMessageManager, BSTSingletonSDMOpStaticBuffer<HelpMessageManager>>>::QInstancePtr();
template TESAudio::ScriptedMusicState *& BSTSingletonSDMBase<BSTSDMTraits<TESAudio::ScriptedMusicState, BSTSingletonSDMOpStaticBuffer<TESAudio::ScriptedMusicState>>>::QInstancePtr();
template struct Emit<BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> & (PlayerCharacter::*)(), &PlayerCharacter::QObjectiveList>;
template void BSTSmartPointerIntrusiveRefCount<BSPathingDoor>::Release(BSPathingDoor *);
template struct Emit<void (HitData::*)(BGSBodyPartDefs::LIMB_ENUM), &HitData::SetDamageLimb>;
template struct Emit<void (TESActorBaseData::*)(bool), &TESActorBaseData::SetEssential>;
template struct Emit<void (HitData::*)(HitData::Flag, bool), &HitData::SetFlag>;
template struct Emit<void (TESActorBaseData::*)(bool), &TESActorBaseData::SetMatchesPCLevel>;
template bool std::_Func_class<void, BSFixedString &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
template void std::_Func_class<void, BSFixedString &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<void, BSFixedString &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
template void std::_Func_class<void, BSFixedString &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Tidy();
template struct Emit<float (*)(float), &asin>;
template BSTArrayConstIterator<BGSQuestObjective *> BSTArray<BGSQuestObjective *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<TESFaction *> BSTArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>>::begin();
template BSTArrayConstIterator<TESQuestStage *> BSTArray<TESQuestStage *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BGSInstancedQuestObjective> BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BGSQuestObjective *> BSTArray<BGSQuestObjective *, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<TESFaction *> BSTArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>>::end();
template BSTArrayConstIterator<TESQuestStage *> BSTArray<TESQuestStage *, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BGSInstancedQuestObjective> BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>::end();
template int hkArrayBase<hkStringPtr>::getSize() const;
template struct Emit<float (*)(float), &log>;
template struct Emit<float (*)(float), &tan>;
template hkbBehaviorGraphData * hkRefPtr<hkbBehaviorGraphData>::val() const;
template hkbBehaviorGraphStringData * hkRefPtr<hkbBehaviorGraphStringData>::val() const;

#ifdef BETAVERSION
template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequest *);
template BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList<DisplayInventoryFunctor>(DisplayInventoryFunctor &) const;
template BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSPathingSolution *);
#ifndef BETAVERSION
template NiPointer<PathingDebugGeometryData>::NiPointer(PathingDebugGeometryData *);
#endif
#ifndef BETAVERSION
template NiPointer<PathingDebugGeometryData>::~NiPointer();
#endif
#ifndef BETAVERSION
template PathingDebugGeometryData * NiPointer<PathingDebugGeometryData>::operator->() const;
#endif
template PathingRequest * BSTSmartPointerIntrusiveRefCount<PathingRequest>::Acquire(PathingRequest *);
#ifndef BETAVERSION
template PathingDebugGeometryData * NiPointer<PathingDebugGeometryData>::Acquire(PathingDebugGeometryData *);
#endif
#ifndef BETAVERSION
template void NiPointer<PathingDebugGeometryData>::Release(PathingDebugGeometryData *);
#endif
#endif
