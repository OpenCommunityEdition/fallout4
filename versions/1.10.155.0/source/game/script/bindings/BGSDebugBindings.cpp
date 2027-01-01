#include "bscore/bsautolock.h"
#include "bscore/bscoremessage.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsprecisiontimer.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/bslog.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/ui.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptobjecttypeinfo.h"
#include "bsscript/bsscripttypetraits.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/bgsactorevents.h"
#include "game/ai/detection/actorknowledge.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/interface/menus/messageboxmenu.h"
#include "game/misc/main.h"
#include "game/script/bgsgamescriptprofiler.h"
#include "game/script/bgsgamevm.h"
#include "game/script/bindings/bgsdebugbindings.local.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgslocalias.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/gameplay/tesscript.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"

#undef BS_FILE
#define BS_FILE "Script\\Bindings\\BGSDebugBindings.cpp"
static BSLog *pAliasDumpLog = 0;
static BSSpinLock kAliasDumpLogLock;
namespace BGSVersion { const char *GetConfigName(); }
namespace BGSVersion { const char *GetTargetFileName(); }
namespace BGSVersion { const char *GetVersionNumber(); }
namespace SendHUDMessage { void ShowHUDMessage(const char *, const char *, bool, bool); }
extern Main *appMain;
#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSDebugBindings.cpp"
extern SettingT<INISettingCollection> bVMEnableTrace;
namespace GameScript { namespace { BSLog *pAliasDumpLog = 0; } }

SettingT<INISettingCollection> bVMEnableTrace("bEnableTrace:Papyrus", false);

namespace GameScript { namespace {

void st_Debug_CenterOnCell(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, const BSFixedString &arg1) {
    if (!arg1.QEmpty())
        pPlayer->CenterOnCell(static_cast<const char *>(arg1), 0);
    else
        apVM->PostErrorToLogger("Cannot center on a cell with no name", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
}

LatentPlayerMover::LatentPlayerMover() : uiStackID(0), bMoving(false) {
    BSPrecisionTimer::Initialize();
}

LatentPlayerMover::~LatentPlayerMover() {}

// The function of the script returns when the player is there.
bool LatentPlayerMover::TryMovePlayer(const BSFixedString &astrDest, LatentPlayerMover::MOVE_TYPE aeMoveType, unsigned int auiStackID,
                                      BSScript::IVirtualMachine *apVM) {
    bool bCanMove = !astrDest.QEmpty() && !bMoving;
    if (bCanMove)
        MovePlayer(astrDest, aeMoveType, auiStackID, apVM);
    else
        apVM->PostErrorToLogger("Destination string is empty, or already teleporting", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    return bCanMove;
}

BSEventNotifyControl LatentPlayerMover::ProcessEvent(const BGSActorCellEvent &arEvt, BSTEventSource<BGSActorCellEvent> *apSrc) {
    if (arEvt.eType == BGSActorCellEvent::ENTERING_CELL) {
        if (apSrc)
            apSrc->UnregisterSink(this);
        if (pVM)
            pVM->ReturnFromLatent(uiStackID, BSScript::TypeTraits<float>::CreateVarFromValue(Timer.ElapsedTime() * 0.001f, *pVM));
        pVM = 0;
        uiStackID = 0;
        bMoving = false;
    }
    return Continue;
}

void LatentPlayerMover::MovePlayer(const BSFixedString &astrDest, LatentPlayerMover::MOVE_TYPE aeMoveType, unsigned int auiStackID,
                                   BSScript::IVirtualMachine *apVM) {
    pVM = apVM;
    Timer.Reset(0.0f);
    if (pVM) {
        bMoving = true;
        uiStackID = auiStackID;
        pPlayer->BSTEventSource<BGSActorCellEvent>::RegisterSink(this);
        switch (aeMoveType) {
        case MT_COC:
            pPlayer->CenterOnCell(static_cast<const char *>(astrDest), 0);
            break;
        case MT_MOVETO: {
            TESForm *dest = TESForm::GetFormByEditorID(astrDest);
            TESObjectREFR *destRef = dest ? dest->IsReference() : 0;
            if (destRef) {
                PLAYER_TARGET_LOC loc;
                loc.Location = destRef->GetLocationOnReference();
                loc.Angle = destRef->GetAngleOnReference();
                loc.bResetWeather = true;
                TESObjectCELL *pCell = destRef->GetParentCell();
                TESWorldSpace *pWorld = destRef->GetWorldSpace();
                if (pWorld)
                    loc.pWorld = pWorld;
                else if (pCell && pCell->GetInterior())
                    loc.pInterior = pCell;
                pPlayer->RequestPositionPlayer(loc);
            } else {
                char buf[128];
                BSsprintf(buf, sizeof(buf), "LatentPlayerMover could not find destination reference: %s", static_cast<const char *>(astrDest));
                pVM->PostErrorToLogger(buf, uiStackID, BSScript::ErrorLogger::ERR_ERROR);
                bMoving = false;
            }
            break;
        }
        }
    }
}

bool latentST_Debug_CenterOnCellAndWait(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, const BSFixedString &arg1) {
    // without a move there is nothing to wait for
    if (!LatentPlayerMover::QInstance().TryMovePlayer(arg1, LatentPlayerMover::MT_COC, auiStackID, apVM))
        apVM->ReturnFromLatent(auiStackID, BSScript::TypeTraits<float>::CreateVarFromValue(0.0f, *apVM));
    return true;
}

bool latentST_Debug_PlayerMoveToAndWait(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, const BSFixedString &arg1) {
    // without a move there is nothing to wait for
    if (!LatentPlayerMover::QInstance().TryMovePlayer(arg1, LatentPlayerMover::MT_MOVETO, auiStackID, apVM))
        apVM->ReturnFromLatent(auiStackID, BSScript::TypeTraits<float>::CreateVarFromValue(0.0f, *apVM));
    return true;
}

void st_Debug_CloseUserLog(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer,
                           const BSFixedString &arFixedString) {
    GameVM::QInstance().CloseUserLog(arFixedString);
}

BSSpinLock kAliasDumpLogLock;

AliasDumpFunctor::AliasDumpFunctor(const TESQuest &arkParent, BSLog &arkLog) : rkParent(arkParent), rkLog(arkLog) {}

BSContainer::ForEachResult AliasDumpFunctor::operator()(const BGSBaseAlias *apAlias) {
    if (apAlias) {
        char sAliasBuffer[1024];
        if (BGSRefAlias::IsRefAlias(apAlias)) {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > hObj(
                rkParent.GetAliasedRef(apAlias->QID()));
            if (hObj) {
                BSsprintf(sAliasBuffer, sizeof(sAliasBuffer), "REF '%s' -> '%s' (%08X)", static_cast<const char *>(apAlias->QName()),
                          hObj->GetFormEditorID(), hObj->GetFormID());
            } else {
                BSsprintf(sAliasBuffer, sizeof(sAliasBuffer), "REF '%s' -> NONE", static_cast<const char *>(apAlias->QName()));
            }
        } else if (BGSLocAlias::IsLocAlias(apAlias)) {
            BGSLocation *pLoc = rkParent.GetAliasedLoc(apAlias->QID());
            if (pLoc) {
                BSsprintf(sAliasBuffer, sizeof(sAliasBuffer), "LOC '%s' -> '%s' (%08X)", static_cast<const char *>(apAlias->QName()),
                          pLoc->GetFormEditorID(), pLoc->GetFormID());
            } else {
                BSsprintf(sAliasBuffer, sizeof(sAliasBuffer), "LOC '%s' -> NONE", static_cast<const char *>(apAlias->QName()));
            }
        }
        rkLog.WriteEntry(sAliasBuffer, false);
    }
    return BSContainer::Continue;
}

void st_Debug_DumpAliasData(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, TESQuest *arg1) {
    if (arg1) {
        BSAutoLock<BSSpinLock> kLock(kAliasDumpLogLock);
        if (!pAliasDumpLog)
            pAliasDumpLog = new BSLog("AliasDump", "Logs/Script/AliasDump", false, 4, 2048);
        char sBuffer[1024];
        BSsprintf(sBuffer, sizeof(sBuffer), "QUEST '%s' (%08X)", arg1->GetFormEditorID(), arg1->GetFormID());
        pAliasDumpLog->WriteEntry(sBuffer, false);
        AliasDumpFunctor kDumpFunctor(*arg1, *pAliasDumpLog);
        arg1->ForEachAlias(kDumpFunctor);
    } else {
        apVM->PostErrorToLogger("Cannot dump a None quest's aliases to the log", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void st_Debug_DumpEventRegistrations(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, BSScript::Object *arg1) {
    if (arg1) {
        BSTSmartPointer<BSScript::ObjectTypeInfo> spType;
        arg1->QObjectType(spType);
        GameVM::QInstance().DumpEventRegistrationsToLog(arg1->GetHandle(), spType->QName());
    } else {
        apVM->PostErrorToLogger("Cannot dump a None script's event registrations to the log", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void st_Debug_EnableAI(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer, bool abValue) {
    ProcessLists::QInstance().EnableAI(abValue);
}

void st_Debug_EnableCollisions(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, bool arg1) {
    TES::SetCollisionDisableFlag(!arg1);
    tes->SetCollisionState(TES::QCollisionDisableFlag());
}

void st_Debug_EnableDetection(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, bool arg1) {
    ProcessLists &ProcessInstance = ProcessLists::QInstance();
    ProcessInstance.bRunDetection = arg1;
    if (!arg1) {
        // the actors forget whom they have seen
        auto clearDetectionState = [](unsigned int, const NiPointer<ActorKnowledge> &aspKnowledge) -> BSContainer::ForEachResult {
            aspKnowledge->ClearDetectionState();
            return BSContainer::Continue;
        };
        ProcessInstance.ForHighProcessArray([&clearDetectionState](BSPointerHandle<Actor> ahActor) -> bool {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spActor(ahActor);
            if (spActor != 0) {
                AIProcess *pCurrentProcess = spActor->GetCurrentAIProcess();
                if (pCurrentProcess)
                    pCurrentProcess->ForEachActorKnowledge(clearDetectionState);
            }
            return true;
        });
        pPlayer->GetCurrentAIProcess()->ForEachActorKnowledge(clearDetectionState);
    }
}

void st_Debug_EnableMenus(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer, bool abValue) {
    UI::QInstance().SetMenuSystemVisible(abValue);
}

BSFixedString st_Debug_GetConfigName(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    return BSFixedString(BGSVersion::GetConfigName());
}

BSFixedString st_Debug_GetPlatformName(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    return BSFixedString(BGSVersion::GetTargetFileName());
}

BSFixedString st_Debug_GetVersionNumber(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    return BSFixedString(BGSVersion::GetVersionNumber());
}

void st_Debug_MessageBox(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer,
                         const BSFixedString &arFixedString) {
    const char *pString = arFixedString.QString();
    MessageMenuManager::QInstance().CreateOKMessage("DEBUG", pString, 0, WARN_SCRIPTS, false);
}

void st_Debug_Notification(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer,
                           const BSFixedString &arFixedString) {
    if (arFixedString.QLength() != 0)
        SendHUDMessage::ShowHUDMessage(arFixedString.QString(), 0, true, true);
}

bool st_Debug_OpenUserLog(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer,
                          const BSFixedString &arFixedString) {
    return GameVM::QInstance().OpenUserLog(arFixedString);
}

void st_Debug_QuitGame(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    appMain->QuitGame();
}

void st_Debug_SetGodMode(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer, bool abValue) {
    PlayerCharacter::SetGodMode(abValue);
}

void st_Debug_StartScriptProfiling(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, const BSFixedString &arg1) {
    Profiler *pProfiler = GameVM::QInstance().GetProfiler();
    if (pProfiler) {
        BSTSmartPointer<BSScript::ObjectTypeInfo> pObjType;
        if (apVM->GetScriptObjectType(arg1, pObjType) && pObjType) {
            if (pObjType->QValid()) {
                pProfiler->RegisterScriptForProfile(arg1);
            } else {
                char sBuffer[1024];
                BSsprintf(sBuffer, sizeof(sBuffer), "Script %s is not valid - ignoring profiling request", static_cast<const char *>(arg1));
                apVM->PostErrorToLogger(sBuffer, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
            }
        } else {
            char sBuffer[1024];
            BSsprintf(sBuffer, sizeof(sBuffer), "Script %s does not exist - ignoring profiling request", static_cast<const char *>(arg1));
            apVM->PostErrorToLogger(sBuffer, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        }
    } else {
        apVM->PostErrorToLogger("Script profiling is disabled - profiling request ignored", auiStackID, BSScript::ErrorLogger::ERR_WARNING);
    }
}

void st_Debug_StartStackProfiling(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    Profiler *pProfiler = GameVM::QInstance().GetProfiler();
    if (pProfiler) {
        pProfiler->RegisterStackForProfile(auiStackID);
    } else {
        apVM->PostErrorToLogger("Script profiling is disabled - profiling request ignored", auiStackID, BSScript::ErrorLogger::ERR_WARNING);
    }
}

void st_Debug_StartStackRootProfiling(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, const BSFixedString &arg1,
                                      BSScript::Object *arg2) {
    Profiler *pProfiler = GameVM::QInstance().GetProfiler();
    if (pProfiler) {
        BSTSmartPointer<BSScript::ObjectTypeInfo> pObjType;
        if (apVM->GetScriptObjectType(arg1, pObjType) && pObjType) {
            if (pObjType->QValid()) {
                pProfiler->RegisterStackRootForProfile(arg1, arg2 ? arg2->GetHandle() : apVM->GetObjectHandlePolicy().EmptyHandle());
            } else {
                apVM->PostErrorToLogger(
                    [&arg1](BSFixedString &arMessage) {
                        BSStaticStringT<1024> buffer;
                        buffer.SPrintF("Script %s is not valid - ignoring profiling request", static_cast<const char *>(arg1));
                        arMessage << buffer.QString();
                    },
                    auiStackID, BSScript::ErrorLogger::ERR_ERROR);
            }
        } else {
            apVM->PostErrorToLogger(
                [&arg1](BSFixedString &arMessage) {
                    BSStaticStringT<1024> buffer;
                    buffer.SPrintF("Script %s does not exist - ignoring profiling request", static_cast<const char *>(arg1));
                    arMessage << buffer.QString();
                },
                auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        }
    } else {
        apVM->PostErrorToLogger("Script profiling is disabled - profiling request ignored", auiStackID, BSScript::ErrorLogger::ERR_WARNING);
    }
}

void st_Debug_StopScriptProfiling(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, const BSFixedString &arg1) {
    GameScript::Profiler *pprofiler = GameVM::QInstance().GetProfiler();
    if (pprofiler)
        pprofiler->UnregisterScriptForProfile(arg1);
    else
        apVM->PostErrorToLogger("Script profiling is disabled - profiling request ignored", auiStackID, BSScript::ErrorLogger::ERR_WARNING);
}

void st_Debug_StopStackProfiling(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    Profiler *pProfiler = GameVM::QInstance().GetProfiler();
    if (pProfiler) {
        pProfiler->UnregisterStackForProfile(auiStackID);
    } else {
        apVM->PostErrorToLogger("Script profiling is disabled - profiling request ignored", auiStackID, BSScript::ErrorLogger::ERR_WARNING);
    }
}

void st_Debug_StopStackRootProfiling(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, const BSFixedString &arg1,
                                     BSScript::Object *arg2) {
    Profiler *pProfiler = GameVM::QInstance().GetProfiler();
    if (pProfiler) {
        pProfiler->UnregisterStackRootForProfile(arg1, arg2 ? arg2->GetHandle() : apVM->GetObjectHandlePolicy().EmptyHandle());
    } else {
        apVM->PostErrorToLogger("Script profiling is disabled - profiling request ignored", auiStackID, BSScript::ErrorLogger::ERR_WARNING);
    }
}

void st_Debug_Trace(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, const BSFixedString &arg1, unsigned int arg2) {
    if (bVMEnableTrace.Bool()) {
        if (arg2 >= BSScript::ErrorLogger::ERR_FATAL) {
            char sBuffer[128];
            BSsprintf(sBuffer, sizeof(sBuffer), "Trace error severity is out of range: %u", arg2);
            apVM->PostErrorToLogger(sBuffer, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        } else {
            GameVM::QInstance().LogMessage(static_cast<const char *>(arg1), static_cast<BSScript::ErrorLogger::Severity>(arg2));
        }
    }
}

void st_Debug_TraceFunction(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, const BSFixedString &arg1,
                            unsigned int arg2) {
    if (bVMEnableTrace.Bool()) {
        if (arg2 >= BSScript::ErrorLogger::ERR_FATAL) {
            char sBuffer[128];
            BSsprintf(sBuffer, sizeof(sBuffer), "Trace error severity is out of range: %u", arg2);
            apVM->PostErrorToLogger(sBuffer, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        } else {
            GameVM::QInstance().LogMessage(static_cast<const char *>(arg1), static_cast<BSScript::ErrorLogger::Severity>(arg2));
            // the frame of the function that called the one which wants the message
            GameVM::QInstance().DumpStackFrameToLog(auiStackID, 1);
        }
    }
}

void st_Debug_TraceStack(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, const BSFixedString &arg1, unsigned int arg2) {
    if (bVMEnableTrace.Bool()) {
        if (arg2 >= BSScript::ErrorLogger::ERR_FATAL) {
            char sBuffer[128];
            BSsprintf(sBuffer, sizeof(sBuffer), "Trace error severity is out of range: %u", arg2);
            apVM->PostErrorToLogger(sBuffer, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        } else {
            apVM->PostErrorToLogger(static_cast<const char *>(arg1), auiStackID, static_cast<BSScript::ErrorLogger::Severity>(arg2));
        }
    }
}

bool st_Debug_TraceUser(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, const BSFixedString &arg1,
                        const BSFixedString &arg2, unsigned int arg3) {
    bool bRetVal = false;
    if (bVMEnableTrace.Bool()) {
        if (arg3 >= BSScript::ErrorLogger::ERR_FATAL) {
            char sBuffer[128];
            BSsprintf(sBuffer, sizeof(sBuffer), "Trace error severity is out of range: %u", arg3);
            apVM->PostErrorToLogger(sBuffer, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        } else {
            bRetVal = GameVM::QInstance().LogToUserLog(arg1, static_cast<const char *>(arg2), static_cast<BSScript::ErrorLogger::Severity>(arg3));
        }
    }
    return bRetVal;
}

}}  // namespace GameScript

namespace GameScript {

void CreateRefIndicator(TESObjectREFR *apRef) {}

void BindDebugToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 843);

    BIND_STATIC(1, Debug, CenterOnCell, void, const BSFixedString &);
    BIND_LATENT_STATIC(1, Debug, CenterOnCellAndWait, float, const BSFixedString &);
    BIND_LATENT_STATIC(1, Debug, PlayerMoveToAndWait, float, const BSFixedString &);
    BIND_STATIC(1, Debug, CloseUserLog, void, const BSFixedString &);
    apVM->SetCallableFromTasklets("Debug", "CloseUserLog", true);
    BIND_STATIC(1, Debug, DumpAliasData, void, TESQuest *);
    apVM->SetCallableFromTasklets("Debug", "DumpAliasData", true);
    BIND_STATIC(1, Debug, DumpEventRegistrations, void, BSScript::Object *);
    apVM->SetCallableFromTasklets("Debug", "DumpEventRegistrations", true);
    BIND_STATIC(1, Debug, EnableAI, void, bool);
    BIND_STATIC(1, Debug, EnableCollisions, void, bool);
    BIND_STATIC(1, Debug, EnableDetection, void, bool);
    BIND_STATIC(1, Debug, EnableMenus, void, bool);
    BIND_STATIC(0, Debug, GetConfigName, BSFixedString);
    apVM->SetCallableFromTasklets("Debug", "GetConfigName", true);
    BIND_STATIC(0, Debug, GetPlatformName, BSFixedString);
    apVM->SetCallableFromTasklets("Debug", "GetPlatformName", true);
    BIND_STATIC(0, Debug, GetVersionNumber, BSFixedString);
    apVM->SetCallableFromTasklets("Debug", "GetVersionNumber", true);
    BIND_STATIC(1, Debug, MessageBox, void, const BSFixedString &);
    BIND_STATIC(1, Debug, Notification, void, const BSFixedString &);
    BIND_STATIC(1, Debug, OpenUserLog, bool, const BSFixedString &);
    apVM->SetCallableFromTasklets("Debug", "OpenUserLog", true);
    BIND_STATIC(0, Debug, QuitGame, void);
    BIND_STATIC(1, Debug, SetGodMode, void, bool);
    BIND_INLINE_STATIC_1(Debug, ShowRefPosition, void, TESObjectREFR *, CreateRefIndicator(arg1));
    BIND_STATIC(1, Debug, StartScriptProfiling, void, const BSFixedString &);
    apVM->SetCallableFromTasklets("Debug", "StartScriptProfiling", true);
    BIND_STATIC(0, Debug, StartStackProfiling, void);
    apVM->SetCallableFromTasklets("Debug", "StartStackProfiling", true);
    BIND_STATIC(2, Debug, StartStackRootProfiling, void, const BSFixedString &, BSScript::Object *);
    apVM->SetCallableFromTasklets("Debug", "StartStackRootProfiling", true);
    BIND_STATIC(1, Debug, StopScriptProfiling, void, const BSFixedString &);
    apVM->SetCallableFromTasklets("Debug", "StopScriptProfiling", true);
    BIND_STATIC(0, Debug, StopStackProfiling, void);
    apVM->SetCallableFromTasklets("Debug", "StopStackProfiling", true);
    BIND_STATIC(2, Debug, StopStackRootProfiling, void, const BSFixedString &, BSScript::Object *);
    apVM->SetCallableFromTasklets("Debug", "StopStackRootProfiling", true);
    BIND_STATIC(2, Debug, Trace, void, const BSFixedString &, unsigned int);
    apVM->SetCallableFromTasklets("Debug", "Trace", true);
    BIND_STATIC(2, Debug, TraceFunction, void, const BSFixedString &, unsigned int);
    apVM->SetCallableFromTasklets("Debug", "TraceFunction", true);
    BIND_STATIC(2, Debug, TraceStack, void, const BSFixedString &, unsigned int);
    apVM->SetCallableFromTasklets("Debug", "TraceStack", true);
    BIND_STATIC(3, Debug, TraceUser, bool, const BSFixedString &, const BSFixedString &, unsigned int);
    apVM->SetCallableFromTasklets("Debug", "TraceUser", true);
}

void CleanupDebugBindings(const BSTSmartPointer<BSScript::IVirtualMachine> &) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 884);
    BSAutoLock<BSSpinLock> klock(kAliasDumpLogLock);
    delete pAliasDumpLog;
}

}  // namespace GameScript
