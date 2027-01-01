#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptarraywrapper.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "bsscript/bsscriptunlinkedtypes.h"
#include "bsscript/bsscriptvariable.h"
#include "game/ai/actor.h"
#include "game/script/eventhandlers/bgsgamescriptcombateventhandler.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSScriptObjectBindings.cpp"
namespace GameScript { namespace { void mem_ScriptObject_AddInventoryEventFilter(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, TESForm *); }}
namespace GameScript { namespace { bool latentMem_ScriptObject_CallFunction(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, const BSFixedString &, BSScript::ArrayWrapper<BSScript::Variable>); }}
namespace GameScript { namespace { void mem_ScriptObject_CallFunctionNoWait(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, const BSFixedString &, BSScript::ArrayWrapper<BSScript::Variable>); }}
namespace GameScript { namespace { void mem_ScriptObject_CancelTimer(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, unsigned int); }}
namespace GameScript { namespace { void mem_ScriptObject_CancelTimerGameTime(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, unsigned int); }}
namespace GameScript { namespace { BSTSmartPointer<BSScript::Object> mem_ScriptObject_CastAs(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, const BSFixedString &); }}
namespace GameScript { namespace { bool latentMem_ScriptObject_GetPropertyValue(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, const BSFixedString &); }}
namespace GameScript { namespace { bool mem_ScriptObject_IsBoundGameObjectAvailable(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *); }}
namespace GameScript { namespace { bool mem_ScriptObject_RegisterForAnimationEvent(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, TESObjectREFR *, const BSFixedString &); }}
namespace GameScript { namespace { void mem_ScriptObject_RegisterForCustomEvent(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSScript::Object *, const BSFixedString &); }}
namespace GameScript { namespace { void mem_ScriptObject_RegisterForDetectionLOSGain(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, Actor *, TESObjectREFR *); }}
namespace GameScript { namespace { void mem_ScriptObject_RegisterForDetectionLOSLost(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, Actor *, TESObjectREFR *); }}
namespace GameScript { namespace { void mem_ScriptObject_RegisterForDirectLOSGain(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, TESObjectREFR *, TESObjectREFR *, const BSFixedString &, const BSFixedString &); }}
namespace GameScript { namespace { void mem_ScriptObject_RegisterForDirectLOSLost(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, TESObjectREFR *, TESObjectREFR *, const BSFixedString &, const BSFixedString &); }}
namespace GameScript { namespace { void mem_ScriptObject_RegisterForDistanceLessThanEvent(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSScript::Object *, BSScript::Object *, float); }}
namespace GameScript { namespace { void mem_ScriptObject_RegisterForDistanceGreaterThanEvent(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSScript::Object *, BSScript::Object *, float); }}
namespace GameScript { namespace { void mem_ScriptObject_RegisterForHitEvent(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSScript::Object *, BSScript::Object *, TESForm *, TESForm *, int, int, int, int, bool); }}
namespace GameScript { namespace { void mem_ScriptObject_RegisterForLooksMenuEvent(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *); }}
namespace GameScript { namespace { void mem_ScriptObject_RegisterForMagicEffectApplyEvent(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSScript::Object *, BSScript::Object *, TESForm *, bool); }}
namespace GameScript { namespace { void mem_ScriptObject_RegisterForMenuOpenCloseEvent(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, const BSFixedString &); }}
namespace GameScript { namespace { void mem_ScriptObject_RegisterForPlayerSleep(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *); }}
namespace GameScript { namespace { void mem_ScriptObject_RegisterForPlayerTeleport(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *); }}
namespace GameScript { namespace { void mem_ScriptObject_RegisterForPlayerWait(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *); }}
namespace GameScript { namespace { void mem_ScriptObject_RegisterForRadiationDamageEvent(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSScript::Object *); }}
namespace GameScript { namespace { bool mem_ScriptObject_RegisterForRemoteEvent(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSScript::Object *, const BSFixedString &); }}
namespace GameScript { namespace { void mem_ScriptObject_RegisterForTrackedStatsEvent(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, const BSFixedString &, int); }}
namespace GameScript { namespace { void mem_ScriptObject_RegisterForTutorialEvent(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, const BSFixedString &); }}
namespace GameScript { namespace { void mem_ScriptObject_RemoveAllInventoryEventFilters(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *); }}
namespace GameScript { namespace { void mem_ScriptObject_RemoveInventoryEventFilter(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, TESForm *); }}
namespace GameScript { namespace { void mem_ScriptObject_SendCustomEvent(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, const BSFixedString &, BSScript::ArrayWrapper<BSScript::Variable>); }}
namespace GameScript { namespace { bool latentMem_ScriptObject_SetPropertyValue(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, const BSFixedString &, BSScript::Variable); }}
namespace GameScript { namespace { void mem_ScriptObject_SetPropertyValueNoWait(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, const BSFixedString &, BSScript::Variable); }}
namespace GameScript { namespace { void mem_ScriptObject_StartTimer(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, float, unsigned int); }}
namespace GameScript { namespace { void mem_ScriptObject_StartTimerGameTime(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, float, unsigned int); }}
namespace GameScript { namespace { void mem_ScriptObject_UnregisterForAllEvents(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *); }}
namespace GameScript { namespace { void mem_ScriptObject_UnregisterForAllCustomEvents(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *); }}
namespace GameScript { namespace { void mem_ScriptObject_UnregisterForAllHitEvents(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSScript::Object *); }}
namespace GameScript { namespace { void mem_ScriptObject_UnregisterForAllMagicEffectApplyEvents(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSScript::Object *); }}
namespace GameScript { namespace { void mem_ScriptObject_UnregisterForAllMenuOpenCloseEvents(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *); }}
namespace GameScript { namespace { void mem_ScriptObject_UnregisterForAllRadiationDamageEvents(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *); }}
namespace GameScript { namespace { void mem_ScriptObject_UnregisterForAllRemoteEvents(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *); }}
namespace GameScript { namespace { void mem_ScriptObject_UnregisterForAllTrackedStatsEvents(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *); }}
namespace GameScript { namespace { void mem_ScriptObject_UnregisterForAnimationEvent(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, TESObjectREFR *, const BSFixedString &); }}
namespace GameScript { namespace { void mem_ScriptObject_UnregisterForCustomEvent(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSScript::Object *, const BSFixedString &); }}
namespace GameScript { namespace { void mem_ScriptObject_UnregisterForDistanceEvents(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSScript::Object *, BSScript::Object *); }}
namespace GameScript { namespace { void mem_ScriptObject_UnregisterForHitEvent(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSScript::Object *, BSScript::Object *, TESForm *, TESForm *, int, int, int, int, bool); }}
namespace GameScript { namespace { void mem_ScriptObject_UnregisterForLooksMenuEvent(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *); }}
namespace GameScript { namespace { void mem_ScriptObject_UnregisterForLOS(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, TESObjectREFR *, TESObjectREFR *); }}
namespace GameScript { namespace { void mem_ScriptObject_UnregisterForMagicEffectApplyEvent(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSScript::Object *, BSScript::Object *, TESForm *, bool); }}
namespace GameScript { namespace { void mem_ScriptObject_UnregisterForMenuOpenCloseEvent(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, const BSFixedString &); }}
namespace GameScript { namespace { void mem_ScriptObject_UnregisterForPlayerSleep(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *); }}
namespace GameScript { namespace { void mem_ScriptObject_UnregisterForPlayerTeleport(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *); }}
namespace GameScript { namespace { void mem_ScriptObject_UnregisterForPlayerWait(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *); }}
namespace GameScript { namespace { void mem_ScriptObject_UnregisterForRadiationDamageEvent(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSScript::Object *); }}
namespace GameScript { namespace { void mem_ScriptObject_UnregisterForRemoteEvent(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSScript::Object *, const BSFixedString &); }}
namespace GameScript { namespace { void mem_ScriptObject_UnregisterForTrackedStatsEvent(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, const BSFixedString &); }}
namespace GameScript { namespace { void mem_ScriptObject_UnregisterForTutorialEvent(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, const BSFixedString &); }}

namespace GameScript { namespace {

CombatEventHandler::BoolFilter ConvertCombatBoolFilter(int aiBoolFilter) {
    if (aiBoolFilter < 0)
        return CombatEventHandler::FILTER_DO_NOT_CARE;
    return aiBoolFilter != 0 ? CombatEventHandler::FILTER_TRUE_ONLY : CombatEventHandler::FILTER_FALSE_ONLY;
}

}}  // namespace GameScript

namespace GameScript {

void BindScriptObjectToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 1232);

    BIND_MEM(1, BSScript::Object, ScriptObject, AddInventoryEventFilter, void, TESForm *);
    apVM->SetCallableFromTasklets("ScriptObject", "AddInventoryEventFilter", true);
    BIND_LATENT_MEM(2, BSScript::Object, ScriptObject, CallFunction, BSScript::Variable, const BSFixedString &,
                    BSScript::ArrayWrapper<BSScript::Variable>);
    apVM->SetCallableFromTasklets("ScriptObject", "CallFunction", true);
    BIND_MEM(2, BSScript::Object, ScriptObject, CallFunctionNoWait, void, const BSFixedString &,
             BSScript::ArrayWrapper<BSScript::Variable>);
    apVM->SetCallableFromTasklets("ScriptObject", "CallFunctionNoWait", true);
    BIND_MEM(1, BSScript::Object, ScriptObject, CancelTimer, void, unsigned int);
    apVM->SetCallableFromTasklets("ScriptObject", "CancelTimer", true);
    BIND_MEM(1, BSScript::Object, ScriptObject, CancelTimerGameTime, void, unsigned int);
    apVM->SetCallableFromTasklets("ScriptObject", "CancelTimerGameTime", true);
    BIND_MEM(1, BSScript::Object, ScriptObject, CastAs, BSTSmartPointer<BSScript::Object>, const BSFixedString &);
    apVM->SetCallableFromTasklets("ScriptObject", "CastAs", true);
    BIND_LATENT_MEM(1, BSScript::Object, ScriptObject, GetPropertyValue, BSScript::Variable, const BSFixedString &);
    apVM->SetCallableFromTasklets("ScriptObject", "GetPropertyValue", true);
    BIND_MEM(0, BSScript::Object, ScriptObject, IsBoundGameObjectAvailable, bool);
    apVM->SetCallableFromTasklets("ScriptObject", "IsBoundGameObjectAvailable", true);
    BIND_MEM(2, BSScript::Object, ScriptObject, RegisterForAnimationEvent, bool, TESObjectREFR *, const BSFixedString &);
    apVM->SetCallableFromTasklets("ScriptObject", "RegisterForAnimationEvent", true);
    BIND_MEM(2, BSScript::Object, ScriptObject, RegisterForCustomEvent, void, BSScript::Object *, const BSFixedString &);
    apVM->SetCallableFromTasklets("ScriptObject", "RegisterForCustomEvent", true);
    BIND_MEM(2, BSScript::Object, ScriptObject, RegisterForDetectionLOSGain, void, Actor *, TESObjectREFR *);
    apVM->SetCallableFromTasklets("ScriptObject", "RegisterForDetectionLOSGain", true);
    BIND_MEM(2, BSScript::Object, ScriptObject, RegisterForDetectionLOSLost, void, Actor *, TESObjectREFR *);
    apVM->SetCallableFromTasklets("ScriptObject", "RegisterForDetectionLOSLost", true);
    BIND_MEM(4, BSScript::Object, ScriptObject, RegisterForDirectLOSGain, void, TESObjectREFR *, TESObjectREFR *, const BSFixedString &,
             const BSFixedString &);
    apVM->SetCallableFromTasklets("ScriptObject", "RegisterForDirectLOSGain", true);
    BIND_MEM(4, BSScript::Object, ScriptObject, RegisterForDirectLOSLost, void, TESObjectREFR *, TESObjectREFR *, const BSFixedString &,
             const BSFixedString &);
    apVM->SetCallableFromTasklets("ScriptObject", "RegisterForDirectLOSLost", true);
    BIND_MEM(3, BSScript::Object, ScriptObject, RegisterForDistanceLessThanEvent, void, BSScript::Object *, BSScript::Object *, float);
    apVM->SetCallableFromTasklets("ScriptObject", "RegisterForDistanceLessThanEvent", true);
    BIND_MEM(3, BSScript::Object, ScriptObject, RegisterForDistanceGreaterThanEvent, void, BSScript::Object *, BSScript::Object *, float);
    apVM->SetCallableFromTasklets("ScriptObject", "RegisterForDistanceGreaterThanEvent", true);
    BIND_MEM(9, BSScript::Object, ScriptObject, RegisterForHitEvent, void, BSScript::Object *, BSScript::Object *, TESForm *, TESForm *,
             int, int, int, int, bool);
    apVM->SetCallableFromTasklets("ScriptObject", "RegisterForHitEvent", true);
    BIND_MEM(0, BSScript::Object, ScriptObject, RegisterForLooksMenuEvent, void);
    apVM->SetCallableFromTasklets("ScriptObject", "RegisterForLooksMenuEvent", true);
    BIND_MEM(4, BSScript::Object, ScriptObject, RegisterForMagicEffectApplyEvent, void, BSScript::Object *, BSScript::Object *, TESForm *,
             bool);
    apVM->SetCallableFromTasklets("ScriptObject", "RegisterForMagicEffectApplyEvent", true);
    BIND_MEM(1, BSScript::Object, ScriptObject, RegisterForMenuOpenCloseEvent, void, const BSFixedString &);
    apVM->SetCallableFromTasklets("ScriptObject", "RegisterForMenuOpenCloseEvent", true);
    BIND_MEM(0, BSScript::Object, ScriptObject, RegisterForPlayerSleep, void);
    apVM->SetCallableFromTasklets("ScriptObject", "RegisterForPlayerSleep", true);
    BIND_MEM(0, BSScript::Object, ScriptObject, RegisterForPlayerTeleport, void);
    apVM->SetCallableFromTasklets("ScriptObject", "RegisterForPlayerTeleport", true);
    BIND_MEM(0, BSScript::Object, ScriptObject, RegisterForPlayerWait, void);
    apVM->SetCallableFromTasklets("ScriptObject", "RegisterForPlayerWait", true);
    BIND_MEM(1, BSScript::Object, ScriptObject, RegisterForRadiationDamageEvent, void, BSScript::Object *);
    apVM->SetCallableFromTasklets("ScriptObject", "RegisterForRadiationDamageEvent", true);
    BIND_MEM(2, BSScript::Object, ScriptObject, RegisterForRemoteEvent, bool, BSScript::Object *, const BSFixedString &);
    apVM->SetCallableFromTasklets("ScriptObject", "RegisterForRemoteEvent", true);
    BIND_MEM(2, BSScript::Object, ScriptObject, RegisterForTrackedStatsEvent, void, const BSFixedString &, int);
    apVM->SetCallableFromTasklets("ScriptObject", "RegisterForTrackedStatsEvent", true);
    BIND_MEM(1, BSScript::Object, ScriptObject, RegisterForTutorialEvent, void, const BSFixedString &);
    apVM->SetCallableFromTasklets("ScriptObject", "RegisterForTutorialEvent", true);
    BIND_MEM(0, BSScript::Object, ScriptObject, RemoveAllInventoryEventFilters, void);
    apVM->SetCallableFromTasklets("ScriptObject", "RemoveAllInventoryEventFilters", true);
    BIND_MEM(1, BSScript::Object, ScriptObject, RemoveInventoryEventFilter, void, TESForm *);
    apVM->SetCallableFromTasklets("ScriptObject", "RemoveInventoryEventFilter", true);
    BIND_MEM(2, BSScript::Object, ScriptObject, SendCustomEvent, void, const BSFixedString &, BSScript::ArrayWrapper<BSScript::Variable>);
    apVM->SetCallableFromTasklets("ScriptObject", "SendCustomEvent", true);
    BIND_LATENT_MEM(2, BSScript::Object, ScriptObject, SetPropertyValue, void, const BSFixedString &, BSScript::Variable);
    apVM->SetCallableFromTasklets("ScriptObject", "SetPropertyValue", true);
    BIND_MEM(2, BSScript::Object, ScriptObject, SetPropertyValueNoWait, void, const BSFixedString &, BSScript::Variable);
    apVM->SetCallableFromTasklets("ScriptObject", "SetPropertyValueNoWait", true);
    BIND_MEM(2, BSScript::Object, ScriptObject, StartTimer, void, float, unsigned int);
    apVM->SetCallableFromTasklets("ScriptObject", "StartTimer", true);
    BIND_MEM(2, BSScript::Object, ScriptObject, StartTimerGameTime, void, float, unsigned int);
    apVM->SetCallableFromTasklets("ScriptObject", "StartTimerGameTime", true);
    BIND_MEM(0, BSScript::Object, ScriptObject, UnregisterForAllEvents, void);
    apVM->SetCallableFromTasklets("ScriptObject", "UnregisterForAllEvents", true);
    BIND_MEM(0, BSScript::Object, ScriptObject, UnregisterForAllCustomEvents, void);
    apVM->SetCallableFromTasklets("ScriptObject", "UnregisterForAllCustomEvents", true);
    BIND_MEM(1, BSScript::Object, ScriptObject, UnregisterForAllHitEvents, void, BSScript::Object *);
    apVM->SetCallableFromTasklets("ScriptObject", "UnregisterForAllHitEvents", true);
    BIND_MEM(1, BSScript::Object, ScriptObject, UnregisterForAllMagicEffectApplyEvents, void, BSScript::Object *);
    apVM->SetCallableFromTasklets("ScriptObject", "UnregisterForAllMagicEffectApplyEvents", true);
    BIND_MEM(0, BSScript::Object, ScriptObject, UnregisterForAllMenuOpenCloseEvents, void);
    apVM->SetCallableFromTasklets("ScriptObject", "UnregisterForAllMenuOpenCloseEvents", true);
    BIND_MEM(0, BSScript::Object, ScriptObject, UnregisterForAllRadiationDamageEvents, void);
    apVM->SetCallableFromTasklets("ScriptObject", "UnregisterForAllRadiationDamageEvents", true);
    BIND_MEM(0, BSScript::Object, ScriptObject, UnregisterForAllRemoteEvents, void);
    apVM->SetCallableFromTasklets("ScriptObject", "UnregisterForAllRemoteEvents", true);
    BIND_MEM(0, BSScript::Object, ScriptObject, UnregisterForAllTrackedStatsEvents, void);
    apVM->SetCallableFromTasklets("ScriptObject", "UnregisterForAllTrackedStatsEvents", true);
    BIND_MEM(2, BSScript::Object, ScriptObject, UnregisterForAnimationEvent, void, TESObjectREFR *, const BSFixedString &);
    apVM->SetCallableFromTasklets("ScriptObject", "UnregisterForAnimationEvent", true);
    BIND_MEM(2, BSScript::Object, ScriptObject, UnregisterForCustomEvent, void, BSScript::Object *, const BSFixedString &);
    apVM->SetCallableFromTasklets("ScriptObject", "UnregisterForCustomEvent", true);
    BIND_MEM(2, BSScript::Object, ScriptObject, UnregisterForDistanceEvents, void, BSScript::Object *, BSScript::Object *);
    apVM->SetCallableFromTasklets("ScriptObject", "UnregisterForDistanceEvents", true);
    BIND_MEM(9, BSScript::Object, ScriptObject, UnregisterForHitEvent, void, BSScript::Object *, BSScript::Object *, TESForm *, TESForm *,
             int, int, int, int, bool);
    apVM->SetCallableFromTasklets("ScriptObject", "UnregisterForHitEvent", true);
    BIND_MEM(0, BSScript::Object, ScriptObject, UnregisterForLooksMenuEvent, void);
    apVM->SetCallableFromTasklets("ScriptObject", "UnregisterForLooksMenuEvent", true);
    BIND_MEM(2, BSScript::Object, ScriptObject, UnregisterForLOS, void, TESObjectREFR *, TESObjectREFR *);
    apVM->SetCallableFromTasklets("ScriptObject", "UnregisterForLOS", true);
    BIND_MEM(4, BSScript::Object, ScriptObject, UnregisterForMagicEffectApplyEvent, void, BSScript::Object *, BSScript::Object *,
             TESForm *, bool);
    apVM->SetCallableFromTasklets("ScriptObject", "UnregisterForMagicEffectApplyEvent", true);
    BIND_MEM(1, BSScript::Object, ScriptObject, UnregisterForMenuOpenCloseEvent, void, const BSFixedString &);
    apVM->SetCallableFromTasklets("ScriptObject", "UnregisterForMenuOpenCloseEvent", true);
    BIND_MEM(0, BSScript::Object, ScriptObject, UnregisterForPlayerSleep, void);
    apVM->SetCallableFromTasklets("ScriptObject", "UnregisterForPlayerSleep", true);
    BIND_MEM(0, BSScript::Object, ScriptObject, UnregisterForPlayerTeleport, void);
    apVM->SetCallableFromTasklets("ScriptObject", "UnregisterForPlayerTeleport", true);
    BIND_MEM(0, BSScript::Object, ScriptObject, UnregisterForPlayerWait, void);
    apVM->SetCallableFromTasklets("ScriptObject", "UnregisterForPlayerWait", true);
    BIND_MEM(1, BSScript::Object, ScriptObject, UnregisterForRadiationDamageEvent, void, BSScript::Object *);
    apVM->SetCallableFromTasklets("ScriptObject", "UnregisterForRadiationDamageEvent", true);
    BIND_MEM(2, BSScript::Object, ScriptObject, UnregisterForRemoteEvent, void, BSScript::Object *, const BSFixedString &);
    apVM->SetCallableFromTasklets("ScriptObject", "UnregisterForRemoteEvent", true);
    BIND_MEM(1, BSScript::Object, ScriptObject, UnregisterForTrackedStatsEvent, void, const BSFixedString &);
    apVM->SetCallableFromTasklets("ScriptObject", "UnregisterForTrackedStatsEvent", true);
    BIND_MEM(1, BSScript::Object, ScriptObject, UnregisterForTutorialEvent, void, const BSFixedString &);
    apVM->SetCallableFromTasklets("ScriptObject", "UnregisterForTutorialEvent", true);
}

}  // namespace GameScript
