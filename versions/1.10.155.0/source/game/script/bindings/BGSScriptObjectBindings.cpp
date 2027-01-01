#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsscript/bsscriptarraywrapper.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptobjecttypeinfo.h"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/bgsgamevm.h"
#include "game/script/eventhandlers/bgsgamescriptanimcallbackmgr.h"
#include "game/script/eventhandlers/bgsgamescriptcombateventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptcustomeventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptdistanceeventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptinventoryeventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptloseventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptmenueventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptsleepeventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptteleporteventhandler.h"
#include "game/script/eventhandlers/bgsgamescripttimereventhandler.h"
#include "game/script/eventhandlers/bgsgamescripttrackedstatseventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptwaiteventhandler.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSScriptObjectBindings.cpp"

namespace GameScript { namespace {

CombatEventHandler::BoolFilter ConvertCombatBoolFilter(int aiBoolFilter) {
    if (aiBoolFilter < 0)
        return CombatEventHandler::FILTER_DO_NOT_CARE;
    return aiBoolFilter != 0 ? CombatEventHandler::FILTER_TRUE_ONLY : CombatEventHandler::FILTER_FALSE_ONLY;
}

void mem_ScriptObject_AddInventoryEventFilter(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
                                              TESForm *arg1) {
    if (apSelf->GetBoundToCObject()) {
        InventoryEventHandler &rEventHandler = InventoryEventHandler::QInstance();
        if (rEventHandler.ValidInventoryFilter(arg1))
            rEventHandler.AddInventoryEventFilter(apSelf, arg1);
        else
            LogFormError(arg1, "is not a valid inventory item or form list", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    } else {
        apVM->PostErrorToLogger("Cannot add an inventory filter to an unbound script", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

bool latentMem_ScriptObject_CallFunction(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
                                         const BSFixedString &arg1, BSScript::ArrayWrapper<BSScript::Variable> arg2) {
    // the name can be one in the stack, which is gone when the function runs
    BSFixedString functionName(arg1);
    GameVM::QInstance().CallMemberFunctionLatent(
        apSelf, functionName,
        [&arg2, apVM](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
            arg2.GetArrayCopy(arArgs, *apVM);
            return true;
        },
        auiStackID);
    return true;
}

void mem_ScriptObject_CallFunctionNoWait(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
                                         const BSFixedString &arg1, BSScript::ArrayWrapper<BSScript::Variable> arg2) {
    const bool success = apVM->DispatchMethodCall(BSTSmartPointer<BSScript::Object>(apSelf), arg1, [&arg2, apVM](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
        arg2.GetArrayCopy(arArgs, *apVM);
        return true;
    });
    if (!success) {
        apVM->PostErrorToLogger(
            [apSelf, &arg1](BSFixedString &arMessage) {
                char objectName[1024];
                apSelf->CastToString(objectName, sizeof(objectName), false);
                BSStaticStringT<1024> buffer;
                buffer.SPrintF("Failed to call member function %s on %s - function name likely invalid, or object incorrect type",
                               static_cast<const char *>(arg1), objectName);
                arMessage << buffer.QString();
            },
            auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ScriptObject_CancelTimer(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf, unsigned int arg1) {
    BSScript::Object *object = apSelf;
    if (object)
        object->IncRef();
    GameScript::TimerEventHandler::QInstance().CancelTimer(arg1, *reinterpret_cast<const BSTSmartPointer<BSScript::Object> *>(&object));
    BSScript::Object *heldObject = object;
    if (heldObject) {
        if (!heldObject->DecRef())
            delete heldObject;
    }
}

void mem_ScriptObject_CancelTimerGameTime(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
    unsigned int arg1) {
    BSScript::Object *object = apSelf;
    if (object)
        object->IncRef();
    GameScript::TimerEventHandler::QInstance().CancelGameTimeTimer(arg1,
        *reinterpret_cast<const BSTSmartPointer<BSScript::Object> *>(&object));
    BSScript::Object *heldObject = object;
    if (heldObject) {
        if (!heldObject->DecRef())
            delete heldObject;
    }
}

BSTSmartPointer<BSScript::Object> mem_ScriptObject_CastAs(BSScript::IVirtualMachine *apVM, unsigned int auiStackID,
                                                          BSScript::Object *apSelf, const BSFixedString &arg1) {
    BSTSmartPointer<BSScript::Object> spRetVal;
    if (!arg1.QEmpty()) {
        BSTSmartPointer<BSScript::ObjectTypeInfo> spType;
        if (apVM->GetScriptObjectType(arg1, spType) && spType && spType->QValid())
            apVM->CastObject(apSelf, spType, spRetVal);
    } else {
        apVM->PostErrorToLogger("Cannot cast to a script with no name", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
    return spRetVal;
}

bool latentMem_ScriptObject_GetPropertyValue(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
                                             const BSFixedString &arg1) {
    BSFixedString propertyName(arg1);
    GameVM::QInstance().GetPropertyValueLatent(apSelf, propertyName, auiStackID);
    return true;
}

bool mem_ScriptObject_IsBoundGameObjectAvailable(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf) {
    return apVM->GetObjectHandlePolicy().IsHandleObjectAvailable(apSelf->GetHandle());
}

bool mem_ScriptObject_RegisterForAnimationEvent(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
                                                TESObjectREFR *arg1, const BSFixedString &arg2) {
    bool retVal = false;
    if (apSelf->GetBoundToCObject()) {
        if (arg1) {
            retVal = AnimCallbackMgr::QInstance().AddEvent(AnimCallbackMgr::AnimEvent(arg1->GetFormID(), arg2), apSelf);
        } else {
            apVM->PostErrorToLogger("Cannot register for an animation event on an None object", auiStackID,
                                    BSScript::ErrorLogger::ERR_ERROR);
        }
    } else {
        apVM->PostErrorToLogger("Cannot register unbound script to receive animation events", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
    return retVal;
}

void mem_ScriptObject_RegisterForCustomEvent(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
                                             BSScript::Object *arg1, const BSFixedString &arg2) {
    if (apSelf->GetBoundToCObject()) {
        if (arg1) {
            BSTSmartPointer<BSScript::Object> spSelf(apSelf);
            if (CustomEventHandler::QInstance().CanReceiveCustomEvent(spSelf, arg2)) {
                CustomEventHandler::QInstance().RegisterForCustomEvent(arg1, arg2, spSelf);
            } else {
                char objName[256];
                spSelf->CastToString(objName, sizeof(objName), false);
                char buffer[1024];
                BSsprintf(buffer, sizeof(buffer), "%s cannot register for %s events, because it cannot handle them", objName,
                          static_cast<const char *>(arg2));
                apVM->PostErrorToLogger(buffer, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
            }
        } else {
            apVM->PostErrorToLogger("Cannot register for a custom event on an None object", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        }
    } else {
        apVM->PostErrorToLogger("Cannot register unbound script to receive custom events", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ScriptObject_RegisterForDetectionLOSGain(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
                                                  Actor *arg1, TESObjectREFR *arg2) {
    if (apSelf->GetBoundToCObject()) {
        if (CheckDetectionLOSValid(arg1, arg2, apVM, auiStackID)) {
            const BSScript::IObjectHandlePolicy &rHandlePolicy = apVM->GetObjectHandlePolicy();
            const unsigned __int64 viewerHandle = rHandlePolicy.GetHandleForObject(arg1->GetFormType(), arg1);
            const unsigned __int64 targetHandle = rHandlePolicy.GetHandleForObject(arg2->GetFormType(), arg2);
            LOSEventHandler::QInstance().RegisterForDetectGainLOSEvent(apSelf, viewerHandle, targetHandle);
        }
    } else {
        apVM->PostErrorToLogger("Cannot register unbound script to receive LOS events", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ScriptObject_RegisterForDetectionLOSLost(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
                                                  Actor *arg1, TESObjectREFR *arg2) {
    if (apSelf->GetBoundToCObject()) {
        if (CheckDetectionLOSValid(arg1, arg2, apVM, auiStackID)) {
            const BSScript::IObjectHandlePolicy &rHandlePolicy = apVM->GetObjectHandlePolicy();
            const unsigned __int64 viewerHandle = rHandlePolicy.GetHandleForObject(arg1->GetFormType(), arg1);
            const unsigned __int64 targetHandle = rHandlePolicy.GetHandleForObject(arg2->GetFormType(), arg2);
            LOSEventHandler::QInstance().RegisterForDetectLostLOSEvent(apSelf, viewerHandle, targetHandle);
        }
    } else {
        apVM->PostErrorToLogger("Cannot register unbound script to receive LOS events", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ScriptObject_RegisterForDirectLOSGain(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
                                               TESObjectREFR *arg1, TESObjectREFR *arg2, const BSFixedString &arg3,
                                               const BSFixedString &arg4) {
    if (apSelf->GetBoundToCObject()) {
        if (arg1) {
            if (arg2) {
                const BSScript::IObjectHandlePolicy &rHandlePolicy = apVM->GetObjectHandlePolicy();
                const unsigned __int64 viewerHandle = rHandlePolicy.GetHandleForObject(arg1->GetFormType(), arg1);
                const unsigned __int64 targetHandle = rHandlePolicy.GetHandleForObject(arg2->GetFormType(), arg2);
                LOSEventHandler::QInstance().RegisterForDirectGainLOSEvent(apSelf, viewerHandle, arg3, targetHandle, arg4);
            } else {
                apVM->PostErrorToLogger("Cannot register for LOS gain events with a None target", auiStackID,
                                        BSScript::ErrorLogger::ERR_ERROR);
            }
        } else {
            apVM->PostErrorToLogger("Cannot register for LOS gain events with a None source", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        }
    } else {
        apVM->PostErrorToLogger("Cannot register unbound script to receive LOS events", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ScriptObject_RegisterForDirectLOSLost(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
                                               TESObjectREFR *arg1, TESObjectREFR *arg2, const BSFixedString &arg3,
                                               const BSFixedString &arg4) {
    if (apSelf->GetBoundToCObject()) {
        if (arg1) {
            if (arg2) {
                const BSScript::IObjectHandlePolicy &rHandlePolicy = apVM->GetObjectHandlePolicy();
                const unsigned __int64 viewerHandle = rHandlePolicy.GetHandleForObject(arg1->GetFormType(), arg1);
                const unsigned __int64 targetHandle = rHandlePolicy.GetHandleForObject(arg2->GetFormType(), arg2);
                LOSEventHandler::QInstance().RegisterForDirectLostLOSEvent(apSelf, viewerHandle, arg3, targetHandle, arg4);
            } else {
                apVM->PostErrorToLogger("Cannot register for LOS lost events with a None target", auiStackID,
                                        BSScript::ErrorLogger::ERR_ERROR);
            }
        } else {
            apVM->PostErrorToLogger("Cannot register for LOS lost events with a None source", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        }
    } else {
        apVM->PostErrorToLogger("Cannot register unbound script to receive LOS events", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ScriptObject_RegisterForDistanceLessThanEvent(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
                                                       BSScript::Object *arg1, BSScript::Object *arg2, float arg3) {
    if (apSelf->GetBoundToCObject()) {
        const unsigned __int64 emptyHandle = apVM->GetObjectHandlePolicy().EmptyHandle();
        const unsigned __int64 obj1 = arg1 ? arg1->GetHandle() : emptyHandle;
        const unsigned __int64 obj2 = arg2 ? arg2->GetHandle() : emptyHandle;
        DistanceEventHandler &rDistanceEventHandler = DistanceEventHandler::QInstance();
        if (rDistanceEventHandler.ValidDistanceObject(obj1)) {
            if (rDistanceEventHandler.ValidDistanceObject(obj2)) {
                if (arg3 >= 0.0f) {
                    DistanceEventHandler::QInstance().RegisterForDistanceLessThanEvent(apSelf, obj1, obj2, arg3);
                } else {
                    apVM->PostErrorToLogger("Cannot register for a distance less than event with a negative distance", auiStackID,
                                            BSScript::ErrorLogger::ERR_ERROR);
                }
            } else {
                LogHandleError(obj2, "is not a valid object to check distance with", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
            }
        } else {
            LogHandleError(obj1, "is not a valid object to check distance with", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        }
    } else {
        apVM->PostErrorToLogger("Cannot register unbound script to receive distance events", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ScriptObject_RegisterForDistanceGreaterThanEvent(BSScript::IVirtualMachine *apVM, unsigned int auiStackID,
                                                          BSScript::Object *apSelf, BSScript::Object *arg1, BSScript::Object *arg2,
                                                          float arg3) {
    if (apSelf->GetBoundToCObject()) {
        const unsigned __int64 emptyHandle = apVM->GetObjectHandlePolicy().EmptyHandle();
        const unsigned __int64 obj1 = arg1 ? arg1->GetHandle() : emptyHandle;
        const unsigned __int64 obj2 = arg2 ? arg2->GetHandle() : emptyHandle;
        DistanceEventHandler &rDistanceEventHandler = DistanceEventHandler::QInstance();
        if (rDistanceEventHandler.ValidDistanceObject(obj1)) {
            if (rDistanceEventHandler.ValidDistanceObject(obj2)) {
                if (arg3 >= 0.0f) {
                    DistanceEventHandler::QInstance().RegisterForDistanceGreaterThanEvent(apSelf, obj1, obj2, arg3);
                } else {
                    apVM->PostErrorToLogger("Cannot register for a distance greater than event with a negative distance", auiStackID,
                                            BSScript::ErrorLogger::ERR_ERROR);
                }
            } else {
                LogHandleError(obj2, "is not a valid object to check distance with", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
            }
        } else {
            LogHandleError(obj1, "is not a valid object to check distance with", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        }
    } else {
        apVM->PostErrorToLogger("Cannot register unbound script to receive animation events", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ScriptObject_RegisterForHitEvent(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
                                          BSScript::Object *arg1, BSScript::Object *arg2, TESForm *arg3, TESForm *arg4, int arg5, int arg6,
                                          int arg7, int arg8, bool arg9) {
    if (apSelf->GetBoundToCObject()) {
        const unsigned __int64 emptyHandle = apVM->GetObjectHandlePolicy().EmptyHandle();
        const unsigned __int64 target = arg1 ? arg1->GetHandle() : emptyHandle;
        const unsigned __int64 casterFilter = arg2 ? arg2->GetHandle() : emptyHandle;
        CombatEventHandler &rCombatEventHandler = CombatEventHandler::QInstance();
        if (rCombatEventHandler.ValidHitTarget(target)) {
            if (rCombatEventHandler.ValidHitCauseFilter(casterFilter)) {
                if (rCombatEventHandler.ValidHitSourceFilter(arg3)) {
                    if (rCombatEventHandler.ValidHitProjectileFilter(arg4)) {
                        rCombatEventHandler.RegisterForHitEvent(
                            BSTSmartPointer<BSScript::Object>(apSelf), target, casterFilter, arg3, arg4, ConvertCombatBoolFilter(arg5),
                            ConvertCombatBoolFilter(arg6), ConvertCombatBoolFilter(arg7), ConvertCombatBoolFilter(arg8), arg9);
                    } else {
                        LogFormError(arg4, "is not a valid OnHit projectile filter", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
                    }
                } else {
                    LogFormError(arg3, "is not a valid OnHit source filter", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
                }
            } else {
                LogHandleError(casterFilter, "is not a valid OnHit cause filter", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
            }
        } else {
            LogHandleError(target, "is not a valid OnHit target", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        }
    } else {
        apVM->PostErrorToLogger("Cannot register unbound script to receive hit events", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ScriptObject_RegisterForLooksMenuEvent(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf) {
    if (apSelf->GetBoundToCObject()) {
        MenuEventHandler::QInstance().RegisterForLooksMenuEvent(apSelf);
    } else {
        apVM->PostErrorToLogger("Cannot register unbound script to receive menu events", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ScriptObject_RegisterForMagicEffectApplyEvent(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
                                                       BSScript::Object *arg1, BSScript::Object *arg2, TESForm *arg3, bool arg4) {
    if (apSelf->GetBoundToCObject()) {
        const unsigned __int64 emptyHandle = apVM->GetObjectHandlePolicy().EmptyHandle();
        const unsigned __int64 target = arg1 ? arg1->GetHandle() : emptyHandle;
        const unsigned __int64 casterFilter = arg2 ? arg2->GetHandle() : emptyHandle;
        CombatEventHandler &rCombatEventHandler = CombatEventHandler::QInstance();
        if (rCombatEventHandler.ValidMagicEffectApplyTarget(target)) {
            if (rCombatEventHandler.ValidMagicEffectApplyCasterFilter(casterFilter)) {
                if (rCombatEventHandler.ValidMagicEffectApplyEffectFilter(arg3))
                    rCombatEventHandler.RegisterForMagicEffectApplyEvent(apSelf, target, casterFilter, arg3, arg4);
                else
                    LogFormError(arg3, "is not a valid magic effect apply effect filter", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
            } else {
                LogHandleError(casterFilter, "is not a valid magic effect apply caster filter", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
            }
        } else {
            LogHandleError(target, "is not a valid magic effect apply target", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        }
    } else {
        apVM->PostErrorToLogger("Cannot register unbound script to receive magic effect apply events", auiStackID,
                                BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ScriptObject_RegisterForMenuOpenCloseEvent(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
                                                    const BSFixedString &arg1) {
    if (apSelf->GetBoundToCObject()) {
        MenuEventHandler &rMenuEventHandler = MenuEventHandler::QInstance();
        if (rMenuEventHandler.ValidMenuName(arg1)) {
            rMenuEventHandler.RegisterForMenuOpenCloseEvent(apSelf, arg1);
        } else {
            char buffer[1024];
            BSsprintf(buffer, sizeof(buffer), "\"%s\" is not a valid menu name.", static_cast<const char *>(arg1));
            apVM->PostErrorToLogger(buffer, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        }
    } else {
        apVM->PostErrorToLogger("Cannot register unbound script to receive menu events", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ScriptObject_RegisterForPlayerSleep(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf) {
    if (apSelf->GetBoundToCObject()) {
        SleepEventHandler::QInstance().RegisterObjForEvents(apSelf);
    } else {
        apVM->PostErrorToLogger("Cannot register unbound script to receive player sleep events", auiStackID,
                                BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ScriptObject_RegisterForPlayerTeleport(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf) {
    if (apSelf->GetBoundToCObject()) {
        TeleportEventHandler::QInstance().RegisterObjForEvents(apSelf);
    } else {
        apVM->PostErrorToLogger("Cannot register unbound script to receive player teleport events", auiStackID,
                                BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ScriptObject_RegisterForPlayerWait(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf) {
    if (apSelf->GetBoundToCObject()) {
        WaitEventHandler::QInstance().RegisterObjForEvents(apSelf);
    } else {
        apVM->PostErrorToLogger("Cannot register unbound script to receive player wait events", auiStackID,
                                BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ScriptObject_RegisterForRadiationDamageEvent(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
                                                      BSScript::Object *arg1) {
    if (apSelf->GetBoundToCObject()) {
        const unsigned __int64 emptyHandle = apVM->GetObjectHandlePolicy().EmptyHandle();
        const unsigned __int64 target = arg1 ? arg1->GetHandle() : emptyHandle;
        CombatEventHandler &rCombatEventHandler = CombatEventHandler::QInstance();
        if (rCombatEventHandler.ValidRadiationDamageTarget(target))
            rCombatEventHandler.RegisterForRadiationDamageEvent(apSelf, target);
        else
            LogHandleError(target, "is not a valid radiation damage target", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    } else {
        apVM->PostErrorToLogger("Cannot register unbound script to receive radiation damage events", auiStackID,
                                BSScript::ErrorLogger::ERR_ERROR);
    }
}

bool mem_ScriptObject_RegisterForRemoteEvent(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
                                             BSScript::Object *arg1, const BSFixedString &arg2) {
    bool retVal = false;
    if (apSelf->GetBoundToCObject()) {
        if (arg1) {
            unsigned __int64 sourceObj = arg1->GetHandle();
            if (apVM->HandleImplementsEvent(sourceObj, arg2)) {
                retVal = apVM->AddEventRelay(sourceObj, arg2, apSelf);
            } else {
                char errorBuffer[1024];
                char objBuffer[1024];
                arg1->CastToString(objBuffer, sizeof(objBuffer), false);
                BSsprintf(errorBuffer, sizeof(errorBuffer), "%s does not receive \"%s\" events, registration request ignored", objBuffer,
                          static_cast<const char *>(arg2));
                apVM->PostErrorToLogger(errorBuffer, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
            }
        } else {
            apVM->PostErrorToLogger("Cannot register for an event from a None object", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        }
    } else {
        apVM->PostErrorToLogger("Cannot register unbound script to receive remote events", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
    return retVal;
}

void mem_ScriptObject_RegisterForTrackedStatsEvent(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
                                                   const BSFixedString &arg1, int arg2) {
    if (apSelf->GetBoundToCObject()) {
        if (!TrackedStatsEventHandler::QInstance().RegisterObjForEvent(apSelf, arg1, arg2)) {
            apVM->PostErrorToLogger(
                [&arg1](BSFixedString &arMessage) {
                    BSStaticStringT<1024> buffer;
                    buffer.SPrintF("\"%s\" is not a valid stat, registration ignored", static_cast<const char *>(arg1));
                    arMessage << buffer.QString();
                },
                BSScript::ErrorLogger::ERR_ERROR);
        }
    } else {
        apVM->PostErrorToLogger("Cannot register unbound script to receive tracked stats events", auiStackID,
                                BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ScriptObject_RegisterForTutorialEvent(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
                                               const BSFixedString &arg1) {
    if (!apSelf->GetBoundToCObject()) {
        apVM->PostErrorToLogger("Cannot register unbound script to receive tutorial events", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    } else if (arg1 == BSFixedString::QEmptyString()) {
        apVM->PostErrorToLogger("Cannot register script to receive tutorial events with no event name", auiStackID,
                                BSScript::ErrorLogger::ERR_ERROR);
    } else {
        MenuEventHandler::QInstance().RegisterForTutorialEvent(apSelf, arg1);
    }
}

void mem_ScriptObject_RemoveAllInventoryEventFilters(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf) {
    InventoryEventHandler::QInstance().RemoveAllInventoryEventFilters(apSelf);
}

void mem_ScriptObject_RemoveInventoryEventFilter(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
    TESForm *arg1) {
    BSScript::Object *found = apSelf;
    if (found)
        found->IncRef();
    GameScript::InventoryEventHandler::QInstance().RemoveInventoryEventFilter(*reinterpret_cast<const BSTSmartPointer<BSScript::Object> *>(&found), arg1);
    BSScript::Object *pObject = found;
    if (pObject) {
        if (!pObject->DecRef())
            delete pObject;
    }
}

void mem_ScriptObject_SendCustomEvent(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
                                      const BSFixedString &arg1, BSScript::ArrayWrapper<BSScript::Variable> arg2) {
    BSScrapArray<BSScript::Variable> kEventArgs;
    arg2.GetArrayCopy(kEventArgs, *apVM);
    CustomEventHandler::QInstance().SendCustomEvent(apSelf, arg1, kEventArgs);
}

bool latentMem_ScriptObject_SetPropertyValue(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
                                             const BSFixedString &arg1, BSScript::Variable arg2) {
    BSFixedString propertyName(arg1);
    GameVM::QInstance().SetPropertyValueLatent(apSelf, propertyName, arg2, auiStackID);
    return true;
}

void mem_ScriptObject_SetPropertyValueNoWait(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
                                             const BSFixedString &arg1, BSScript::Variable arg2) {
    if (!apVM->SetPropertyValue(BSTSmartPointer<BSScript::Object>(apSelf), arg1, arg2,
                                BSTSmartPointer<BSScript::IStackCallbackFunctor>())) {
        apVM->PostErrorToLogger(
            [apSelf, &arg1](BSFixedString &arMessage) {
                char objectName[1024];
                apSelf->CastToString(objectName, sizeof(objectName), false);
                BSStaticStringT<1024> buffer;
                buffer.SPrintF("Failed to set property %s on %s - the name may be invalid or the property may be read only or const",
                               static_cast<const char *>(arg1), objectName);
                arMessage << buffer.QString();
            },
            auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ScriptObject_StartTimer(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf, float arg1,
                                 unsigned int arg2) {
    if (apSelf->GetBoundToCObject()) {
        TimerEventHandler::QInstance().StartTimer(arg1, arg2, apSelf);
    } else {
        apVM->PostErrorToLogger("Unbound scripts cannot start timers", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ScriptObject_StartTimerGameTime(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf, float arg1,
                                         unsigned int arg2) {
    if (apSelf->GetBoundToCObject()) {
        TimerEventHandler::QInstance().StartGameTimeTimer(arg1, arg2, apSelf);
    } else {
        apVM->PostErrorToLogger("Unbound scripts cannot start timers", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ScriptObject_UnregisterForAllEvents(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf) {
    BSScript::Object *apSelfa = apSelf;
    if (apSelf)
        apSelf->IncRef();
    GameVM::QInstance().UnregisterForAllEvents(*reinterpret_cast<const BSTSmartPointer<BSScript::Object> *>(&apSelfa));
    BSScript::Object *held = apSelfa;
    if (held && !held->DecRef())
        delete held;
}

void mem_ScriptObject_UnregisterForAllCustomEvents(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf) {
    CustomEventHandler::QInstance().UnregisterForAllCustomEvents(apSelf);
}

void mem_ScriptObject_UnregisterForAllHitEvents(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
                                                BSScript::Object *arg1) {
    const unsigned __int64 hTarget = arg1 ? arg1->GetHandle() : apVM->GetObjectHandlePolicy().EmptyHandle();
    CombatEventHandler::QInstance().UnregisterForAllHitEvents(apSelf, hTarget);
}

void mem_ScriptObject_UnregisterForAllMagicEffectApplyEvents(BSScript::IVirtualMachine *apVM, unsigned int auiStackID,
                                                             BSScript::Object *apSelf, BSScript::Object *arg1) {
    const unsigned __int64 hTarget = arg1 ? arg1->GetHandle() : apVM->GetObjectHandlePolicy().EmptyHandle();
    CombatEventHandler::QInstance().UnregisterForAllMagicEffectApplyEvents(apSelf, hTarget);
}

void mem_ScriptObject_UnregisterForAllMenuOpenCloseEvents(BSScript::IVirtualMachine *apVM, unsigned int auiStackID,
                                                          BSScript::Object *apSelf) {
    MenuEventHandler::QInstance().UnregisterForAllMenuOpenCloseEvents(apSelf);
}

void mem_ScriptObject_UnregisterForAllRadiationDamageEvents(BSScript::IVirtualMachine *apVM, unsigned int auiStackID,
                                                            BSScript::Object *apSelf) {
    CombatEventHandler::QInstance().UnregisterForAllRadiationDamageEvents(apSelf);
}

void mem_ScriptObject_UnregisterForAllRemoteEvents(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf) {
    BSScript::Object *held = apSelf;
    if (held)
        held->IncRef();
    apVM->RemoveAllEventRelays(*reinterpret_cast<const BSTSmartPointer<BSScript::Object> *>(&held));
    BSScript::Object *obj = held;
    if (obj) {
        if (!obj->DecRef())
            delete obj;
    }
}

void mem_ScriptObject_UnregisterForAllTrackedStatsEvents(BSScript::IVirtualMachine *apVM, unsigned int auiStackID,
                                                         BSScript::Object *apSelf) {
    TrackedStatsEventHandler::QInstance().UnregisterForAllStatEvents(apSelf);
}

void mem_ScriptObject_UnregisterForAnimationEvent(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
                                                  TESObjectREFR *arg1, const BSFixedString &arg2) {
    if (arg1) {
        AnimCallbackMgr::QInstance().RemoveEvent(AnimCallbackMgr::AnimEvent(arg1->GetFormID(), arg2), apSelf);
    } else {
        apVM->PostErrorToLogger("Cannot unregister for an animation event on an None object", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ScriptObject_UnregisterForCustomEvent(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
                                               BSScript::Object *arg1, const BSFixedString &arg2) {
    if (arg1) {
        CustomEventHandler::QInstance().UnregisterForCustomEvent(arg1, arg2, apSelf);
    } else {
        apVM->PostErrorToLogger("Cannot unregister for a custom event on an None object", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ScriptObject_UnregisterForDistanceEvents(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
    BSScript::Object *arg1, BSScript::Object *arg2) {
    if (arg1) {
        if (arg2) {
            BSScript::Object *apObject = apSelf;
            if (apSelf)
                apSelf->IncRef();
            GameScript::DistanceEventHandler::QInstance().UnregisterForDistanceEvents(*reinterpret_cast<const BSTSmartPointer<BSScript::Object> *>(&apObject), arg1->GetHandle(), arg2->GetHandle());
            BSScript::Object *pPtr = apObject;
            if (pPtr && !pPtr->DecRef())
                delete pPtr;
        } else {
            apVM->PostErrorToLogger("Cannot unregister for distance events for a None target", auiStackID,
                BSScript::ErrorLogger::ERR_ERROR);
        }
    } else {
        apVM->PostErrorToLogger("Cannot unregister for distance events from a None source", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ScriptObject_UnregisterForHitEvent(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
                                            BSScript::Object *arg1, BSScript::Object *arg2, TESForm *arg3, TESForm *arg4, int arg5,
                                            int arg6, int arg7, int arg8, bool arg9) {
    if (arg1) {
        const unsigned __int64 hSourceFilter = arg2 ? arg2->GetHandle() : apVM->GetObjectHandlePolicy().EmptyHandle();
        CombatEventHandler::QInstance().UnregisterForHitEvent(
            BSTSmartPointer<BSScript::Object>(apSelf), arg1->GetHandle(), hSourceFilter, arg3, arg4, ConvertCombatBoolFilter(arg5),
            ConvertCombatBoolFilter(arg6), ConvertCombatBoolFilter(arg7), ConvertCombatBoolFilter(arg8), arg9);
    } else {
        apVM->PostErrorToLogger("Cannot unregister for a hit event from a None target", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ScriptObject_UnregisterForLooksMenuEvent(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf) {
    BSScript::Object *slot = apSelf;
    if (slot)
        slot->IncRef();
    GameScript::MenuEventHandler::QInstance().UnregisterForLooksMenuEvent(*reinterpret_cast<const BSTSmartPointer<BSScript::Object> *>(&slot));
    BSScript::Object *held = slot;
    if (held) {
        if (!held->DecRef())
            delete held;
    }
}

void mem_ScriptObject_UnregisterForLOS(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
                                       TESObjectREFR *arg1, TESObjectREFR *arg2) {
    if (arg1) {
        if (arg2) {
            const BSScript::IObjectHandlePolicy &rHandlePolicy = apVM->GetObjectHandlePolicy();
            const unsigned __int64 viewerHandle = rHandlePolicy.GetHandleForObject(arg1->GetFormType(), arg1);
            const unsigned __int64 targetHandle = rHandlePolicy.GetHandleForObject(arg2->GetFormType(), arg2);
            LOSEventHandler::QInstance().UnregisterForLOSEvents(apSelf, viewerHandle, targetHandle);
        } else {
            apVM->PostErrorToLogger("Cannot unregister for a LOS event for a None target", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        }
    } else {
        apVM->PostErrorToLogger("Cannot unregister for a LOS event from a None actor", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ScriptObject_UnregisterForMagicEffectApplyEvent(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
                                                         BSScript::Object *arg1, BSScript::Object *arg2, TESForm *arg3, bool arg4) {
    if (arg1) {
        const unsigned __int64 hCasterFilter = arg2 ? arg2->GetHandle() : apVM->GetObjectHandlePolicy().EmptyHandle();
        CombatEventHandler::QInstance().UnregisterForMagicEffectApplyEvent(apSelf, arg1->GetHandle(), hCasterFilter, arg3, arg4);
    } else {
        apVM->PostErrorToLogger("Cannot unregister for a magic effect apply event from a None target", auiStackID,
                                BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ScriptObject_UnregisterForMenuOpenCloseEvent(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
                                                      const BSFixedString &arg1) {
    MenuEventHandler &rMenuEventHandler = MenuEventHandler::QInstance();
    if (rMenuEventHandler.ValidMenuName(arg1)) {
        rMenuEventHandler.UnregisterForMenuOpenCloseEvent(apSelf, arg1);
    } else {
        char buffer[1024];
        BSsprintf(buffer, sizeof(buffer), "\"%s\" is not a valid menu name.", static_cast<const char *>(arg1));
        apVM->PostErrorToLogger(buffer, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ScriptObject_UnregisterForPlayerSleep(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf) {
    SleepEventHandler::QInstance().UnregisterObjForEvents(apSelf);
}

void mem_ScriptObject_UnregisterForPlayerTeleport(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf) {
    TeleportEventHandler::QInstance().UnregisterObjForEvents(apSelf);
}

void mem_ScriptObject_UnregisterForPlayerWait(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf) {
    WaitEventHandler::QInstance().UnregisterObjForEvents(apSelf);
}

void mem_ScriptObject_UnregisterForRadiationDamageEvent(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
                                                        BSScript::Object *arg1) {
    if (arg1) {
        CombatEventHandler::QInstance().UnregisterForRadiationDamageEvent(apSelf, arg1->GetHandle());
    } else {
        apVM->PostErrorToLogger("Cannot unregister for a radiation damage event from a None target", auiStackID,
                                BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ScriptObject_UnregisterForRemoteEvent(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
                                               BSScript::Object *arg1, const BSFixedString &arg2) {
    if (arg1) {
        unsigned __int64 hSourceObj = arg1->GetHandle();
        apVM->RemoveEventRelay(hSourceObj, arg2, apSelf);
    } else {
        apVM->PostErrorToLogger("Cannot unregister for an event from a None object", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ScriptObject_UnregisterForTrackedStatsEvent(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
                                                     const BSFixedString &arg1) {
    TrackedStatsEventHandler::QInstance().UnregisterObjForEvent(apSelf, arg1);
}

void mem_ScriptObject_UnregisterForTutorialEvent(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSScript::Object *apSelf,
                                                 const BSFixedString &arg1) {
    MenuEventHandler::QInstance().UnregisterForTutorialEvent(apSelf, arg1);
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
