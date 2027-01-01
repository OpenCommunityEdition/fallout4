// The inline functions and templates of headers that the original's compiler wrote out for BGSGameScriptBasicEventHandler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <functional>
#include <typeinfo>
#include <xrefwrap>
#include <xtr1common>
#include <xutility>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/bstscrapstlallocator.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscripttypetraitsobject.inl"
#include "bsscript/bsscriptvariable.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/misc/radiomanager.h"
#include "game/script/bgsgamescriptargumenthelpers.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/eventhandlers/bgsgamescriptbasiceventhandler.h"
#include "shared/ai/actorvalue.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/workshop.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/objects/bgsmod_object.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_Actor)(const Actor *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<Actor>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESForm)(const TESForm *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESForm>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_BGSMod_Attachment_Mod)(const BGSMod::Attachment::Mod *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<BGSMod::Attachment::Mod>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_BGSLocation)(const BGSLocation *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<BGSLocation>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESObjectREFR)(const TESObjectREFR *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESObjectREFR>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_ActorValueInfo)(const ActorValueInfo *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<ActorValueInfo>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_BGSKeyword)(const BGSKeyword *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<BGSKeyword>;
void (*pBSScript_Internal_BindCObject_Actor)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const Actor *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<Actor>;
void (*pBSScript_Internal_BindCObject_TESForm)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESForm *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESForm>;
void (*pBSScript_Internal_BindCObject_BGSMod_Attachment_Mod)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const BGSMod::Attachment::Mod *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<BGSMod::Attachment::Mod>;
void (*pBSScript_Internal_BindCObject_BGSLocation)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const BGSLocation *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<BGSLocation>;
void (*pBSScript_Internal_BindCObject_TESObjectREFR)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESObjectREFR *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESObjectREFR>;
void (*pBSScript_Internal_BindCObject_ActorValueInfo)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const ActorValueInfo *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<ActorValueInfo>;
void (*pBSScript_Internal_BindCObject_BGSKeyword)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const BGSKeyword *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<BGSKeyword>;
template std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Func_impl(std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0> &, BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>> const &);
template std::_Callable_base<GameScript::SingleSimpleArgument<bool>, 0>::_Callable_base(GameScript::SingleSimpleArgument<bool> &);
template std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>::_Callable_obj(GameScript::SingleSimpleArgument<bool> &);
template std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Func_impl(GameScript::SingleSimpleArgument<bool> &, BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>> const &);
template std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Func_impl(std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0> &&, BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>> const &);
template BSTThreadScrapFunction<bool (BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction(GameScript::SingleSimpleArgument<bool> &&);
template std::_Callable_base<GameScript::SingleSimpleArgument<bool>, 0>::_Callable_base(GameScript::SingleSimpleArgument<bool> &&);
template std::function<bool (BSScrapArray<BSScript::Variable> &)>::function(std::allocator_arg_t, BSTThreadScrapSTLAllocator<void> const &, GameScript::SingleSimpleArgument<bool>);
template BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::BSTThreadScrapSTLAllocator(BSTThreadScrapSTLAllocator<void> const &);
template std::function<bool (BSScrapArray<BSScript::Variable> &)> BSCore::CreateThreadScrapFunction<bool (BSScrapArray<BSScript::Variable> &), GameScript::SingleSimpleArgument<bool>>(GameScript::SingleSimpleArgument<bool> &&);
template bool std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>::_ApplyX<bool, BSScrapArray<BSScript::Variable> &>(BSScrapArray<BSScript::Variable> &);
template void std::_Func_class<bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Do_alloc<std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>, GameScript::SingleSimpleArgument<bool> &, BSTThreadScrapSTLAllocator<void>>(GameScript::SingleSimpleArgument<bool> &, BSTThreadScrapSTLAllocator<void>);
template void std::_Func_class<bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Reset_alloc<GameScript::SingleSimpleArgument<bool> &, BSTThreadScrapSTLAllocator<void>>(GameScript::SingleSimpleArgument<bool> &, BSTThreadScrapSTLAllocator<void>);
template std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0> & std::forward<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0> &>(std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0> &);
template GameScript::SingleSimpleArgument<bool> & std::forward<GameScript::SingleSimpleArgument<bool> &>(GameScript::SingleSimpleArgument<bool> &);
template std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0> && std::forward<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>>(std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0> &);
template GameScript::SingleSimpleArgument<bool> && std::forward<GameScript::SingleSimpleArgument<bool>>(GameScript::SingleSimpleArgument<bool> &);
template std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0> && std::move<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0> &>(std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0> &);
template BSTSingletonSDM<GameScript::BasicEventHandler, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<GameScript::BasicEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::BasicEventHandler>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<GameScript::BasicEventHandler>::BSTSingletonSDMOpStaticBuffer();
template BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::BSTThreadScrapSTLAllocator(BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>> const &);
template BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::BSTThreadScrapSTLAllocator();
template GameScript::SingleSimpleArgument<bool>::SingleSimpleArgument(GameScript::SingleSimpleArgument<bool> const &);
template GameScript::SingleSimpleArgument<bool>::SingleSimpleArgument(bool, BSScript::IVirtualMachine &);
template std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>::_Callable_obj(std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0> &&);
template std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>::_Callable_obj(std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0> &);
template BSTEventSink<BGSLocationLoadedEvent>::~BSTEventSink();
template BSTEventSink<BGSOnPlayerCompanionDismiss>::~BSTEventSink();
template BSTEventSink<BGSOnPlayerCreateRobotEvent>::~BSTEventSink();
template BSTEventSink<BGSOnPlayerEnterVertibirdEvent>::~BSTEventSink();
template BSTEventSink<BGSOnPlayerFallLongDistances>::~BSTEventSink();
template BSTEventSink<BGSOnPlayerFireWeaponEvent>::~BSTEventSink();
template BSTEventSink<BGSOnPlayerHealTeammateEvent>::~BSTEventSink();
template BSTEventSink<BGSOnPlayerModArmorWeaponEvent>::~BSTEventSink();
template BSTEventSink<BGSOnPlayerModRobotEvent>::~BSTEventSink();
template BSTEventSink<BGSOnPlayerSwimmingEvent>::~BSTEventSink();
template BSTEventSink<BGSOnPlayerUseWorkBenchEvent>::~BSTEventSink();
template BSTEventSink<BGSOnSpeechChallengeAvailable>::~BSTEventSink();
template BSTEventSink<Workshop::ItemGrabbedEvent>::~BSTEventSink();
template BSTEventSink<Workshop::ItemMovedEvent>::~BSTEventSink();
template BSTEventSink<Workshop::ItemRepairedEvent>::~BSTEventSink();
template BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>::~BSTEventSink();
template BSTEventSink<Workshop::PowerOffEvent>::~BSTEventSink();
template BSTEventSink<Workshop::PowerOnEvent>::~BSTEventSink();
template BSTEventSink<TESActivateEvent>::~BSTEventSink();
template BSTEventSink<TESActiveEffectApplyRemoveEvent>::~BSTEventSink();
template BSTEventSink<TESActorLocationChangeEvent>::~BSTEventSink();
template BSTEventSink<TESBookReadEvent>::~BSTEventSink();
template BSTEventSink<TESCellAttachDetachEvent>::~BSTEventSink();
template BSTEventSink<TESCellFullyLoadedEvent>::~BSTEventSink();
template BSTEventSink<TESCombatEvent>::~BSTEventSink();
template BSTEventSink<TESCommandModeCompleteCommandEvent>::~BSTEventSink();
template BSTEventSink<TESCommandModeGiveCommandEvent>::~BSTEventSink();
template BSTEventSink<TESConsciousnessEvent>::~BSTEventSink();
template BSTEventSink<TESDeferredKillEvent>::~BSTEventSink();
template BSTEventSink<TESEnterBleedoutEvent>::~BSTEventSink();
template BSTEventSink<TESEnterSneakingEvent>::~BSTEventSink();
template BSTEventSink<TESEscortWaitStartEvent>::~BSTEventSink();
template BSTEventSink<TESEscortWaitStopEvent>::~BSTEventSink();
template BSTEventSink<TESExitFurnitureEvent>::~BSTEventSink();
template BSTEventSink<TESGrabReleaseEvent>::~BSTEventSink();
template BSTEventSink<TESLimbCrippleEvent>::~BSTEventSink();
template BSTEventSink<TESLockChangedEvent>::~BSTEventSink();
template BSTEventSink<TESObjectLoadedEvent>::~BSTEventSink();
template BSTEventSink<TESObjectREFRTranslationEvent>::~BSTEventSink();
template BSTEventSink<TESOnPCDialogueTargetEvent>::~BSTEventSink();
template BSTEventSink<TESPickpocketFailedEvent>::~BSTEventSink();
template BSTEventSink<TESQuestInitEvent>::~BSTEventSink();
template BSTEventSink<TESResetEvent>::~BSTEventSink();
template BSTEventSink<TESSellEvent>::~BSTEventSink();
template BSTEventSink<TESSwitchRaceCompleteEvent>::~BSTEventSink();
template BSTEventSink<TESTrapHitEvent>::~BSTEventSink();
template BSTEventSink<WorkshopNPCTransferEvent>::~BSTEventSink();
template BSTSingletonSDM<GameScript::BasicEventHandler, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<GameScript::BasicEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::BasicEventHandler>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<GameScript::BasicEventHandler>::~BSTSingletonSDMOpStaticBuffer();
template BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::~BSTThreadScrapSTLAllocator();
template std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_impl();
template bool GameScript::SingleSimpleArgument<bool>::operator()(BSScrapArray<BSScript::Variable> &) const;
template BSScript::Variable BSScript::TypeTraits<BGSMod::Attachment::Mod *>::CreateVarFromValue(BGSMod::Attachment::Mod *, BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<BGSMod::Attachment::Mod const *>::QTypeInfo(BSScript::IVirtualMachine &);
template std::_Func_base<bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> * std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Copy(void *);
template void std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Delete_this(bool);
template bool std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Do_call(BSScrapArray<BSScript::Variable> &);
template GameScript::SingleSimpleArgument<bool> & std::_Callable_base<GameScript::SingleSimpleArgument<bool>, 0>::_Get();
template GameScript::SingleSimpleArgument<bool> const & std::_Callable_base<GameScript::SingleSimpleArgument<bool>, 0>::_Get() const;
template void const * std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Get() const;
template std::_Func_base<bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> * std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Move(void *);
template type_info const & std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Target_type() const;
template std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> * BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocate(unsigned __int64, void const *);
template void BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::deallocate(std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *, unsigned __int64);
template void BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::destroy(std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
