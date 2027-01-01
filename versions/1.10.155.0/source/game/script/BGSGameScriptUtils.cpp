#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/memorycontexttracker.h"
#include "bshavok/bhkcollisionfilter.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkworld.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/xinisetting.h"
#include "bsscript/bsscriptboundscript.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptobjectbindpolicy.h"
#include "bsscript/bsscriptobjecttypeinfo.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsstorage.h"
#include "game/ai/actor.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/savegame/bgssaveloadstructs.h"
#include "game/script/bgsgamescripthandlepolicy.h"
#include "game/script/bgsgamescriptinventoryobj.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/bgsgamescriptutils.local.h"
#include "game/script/bgsgamevm.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/events/bgscombatevents.h"
#include "shared/events/bgsmiscevents.h"
#include "shared/events/bgsstoryevent.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/events/bgsstoryeventmember.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace GameScript { void LogFormError(const TESForm *, const char *, BSScript::IVirtualMachine *, unsigned int, BSScript::ErrorLogger::Severity); }
namespace GameScript { void LogFormError(const TESForm *, unsigned short, const char *, BSScript::IVirtualMachine *, unsigned int, BSScript::ErrorLogger::Severity); }
#undef BS_FILE
#define BS_FILE "Script\\BGSGameScriptUtils.cpp"
extern SettingT<INISettingCollection> sVMTraceStatusOfQuest;
extern TES *tes;
namespace bhkUtilFunctions { bhkNPCollisionObject *FindFirstCollisionObject(NiAVObject *apObject); }
static BSSpinLock ConverterLock;
static bool converted = false;
static unsigned int questFormIDToTrack = 0;

SettingT<INISettingCollection> sVMTraceStatusOfQuest("sTraceStatusOfQuest:Papyrus", "");

namespace GameScript { namespace {

const BSFixedString sNoneObjNameC("None");

SaveSuspendedScriptArrayFunctor::SaveSuspendedScriptArrayFunctor(BSStorage &arStorage) : bSuccess(true), rStorage(arStorage) {}

bool SaveSuspendedScriptArrayFunctor::QSuccess() const {
    return bSuccess;
}

BSContainer::ForEachResult SaveSuspendedScriptArrayFunctor::operator()(const SuspendedScript &akScript) {
    bSuccess = bSuccess && akScript.Save(rStorage);
    return bSuccess ? BSContainer::Continue : BSContainer::Stop;
}

EmptyStoryEventArgConverter::EmptyStoryEventArgConverter(unsigned int auiValue, const char *apString) {}

EmptyStoryEventArgConverter::EmptyStoryEventArgConverter(const EmptyStoryEventArgConverter &) {}

bool EmptyStoryEventArgConverter::QExists() const {
    return false;
}

void EmptyStoryEventArgConverter::ConvertVariable(const BGSStoryEvent &, BSScript::IVirtualMachine &, BSScript::Variable &arVariable) const {
    arVariable = BSScript::Variable::QNoneValue();
}

StoryEventArgConverterBase::StoryEventArgConverterBase(unsigned int auiEventIndex, const char *apVarID)
    : uiVarIndex(BGSStoryEventManager::QInstance().GetEventMemberIndex(auiEventIndex,
                                                                       BGSStoryEventMember::ConvertStringIDToUniqueID(apVarID))) {}

StoryEventArgConverterBase::StoryEventArgConverterBase(const StoryEventArgConverterBase &aOther) : uiVarIndex(aOther.uiVarIndex) {}

bool StoryEventArgConverterBase::QExists() const {
    return true;
}

RefStoryEventArgConverter::RefStoryEventArgConverter(unsigned int auiEventIndex, const char *apVarID)
    : StoryEventArgConverterBase(auiEventIndex, apVarID) {}

void RefStoryEventArgConverter::ConvertVariable(const BGSStoryEvent &aEvent, BSScript::IVirtualMachine &arVM,
                                               BSScript::Variable &arVariable) const {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > pObj(aEvent.QRef(uiVarIndex));
    arVariable = BSScript::TypeTraits<TESObjectREFR *>::CreateVarFromValue(pObj, arVM);
}

FormStoryEventArgConverter::FormStoryEventArgConverter(unsigned int auiEventIndex, const char *apVarID)
    : StoryEventArgConverterBase(auiEventIndex, apVarID) {}

void FormStoryEventArgConverter::ConvertVariable(const BGSStoryEvent &aEvent, BSScript::IVirtualMachine &arVM,
                                               BSScript::Variable &arVariable) const {
    TESForm *pObj = aEvent.QForm(uiVarIndex);
    arVariable = BSScript::TypeTraits<TESForm *>::CreateVarFromValue(pObj, arVM);
}

LocationStoryEventArgConverter::LocationStoryEventArgConverter(unsigned int auiEventIndex, const char *apVarID)
    : StoryEventArgConverterBase(auiEventIndex, apVarID) {}

void LocationStoryEventArgConverter::ConvertVariable(const BGSStoryEvent &aEvent, BSScript::IVirtualMachine &arVM,
                                               BSScript::Variable &arVariable) const {
    BGSLocation *pObj = aEvent.QLocation(uiVarIndex);
    arVariable = BSScript::TypeTraits<BGSLocation *>::CreateVarFromValue(pObj, arVM);
}

KeywordStoryEventArgConverter::KeywordStoryEventArgConverter(unsigned int auiEventIndex, const char *apVarID)
    : StoryEventArgConverterBase(auiEventIndex, apVarID) {}

void KeywordStoryEventArgConverter::ConvertVariable(const BGSStoryEvent &aEvent, BSScript::IVirtualMachine &arVM,
                                               BSScript::Variable &arVariable) const {
    BGSKeyword *pObj = aEvent.QKeyword(uiVarIndex);
    arVariable = BSScript::TypeTraits<BGSKeyword *>::CreateVarFromValue(pObj, arVM);
}

UIntStoryEventArgConverter::UIntStoryEventArgConverter(unsigned int auiEventIndex, const char *apVarID)
    : StoryEventArgConverterBase(auiEventIndex, apVarID) {}

void UIntStoryEventArgConverter::ConvertVariable(const BGSStoryEvent &aEvent, BSScript::IVirtualMachine &arVM,
                                               BSScript::Variable &arVariable) const {
    unsigned int uiValue = aEvent.QValue(uiVarIndex);
    arVariable = BSScript::TypeTraits<unsigned int>::CreateVarFromValue(uiValue, arVM);
}

BoolStoryEventArgConverter::BoolStoryEventArgConverter(unsigned int auiEventIndex, const char *apVarID)
    : StoryEventArgConverterBase(auiEventIndex, apVarID) {}

void BoolStoryEventArgConverter::ConvertVariable(const BGSStoryEvent &aEvent, BSScript::IVirtualMachine &arVM,
                                               BSScript::Variable &arVariable) const {
    unsigned int uiValue = aEvent.QValue(uiVarIndex);
    arVariable = BSScript::TypeTraits<bool>::CreateVarFromValue(uiValue != 0, arVM);
}

NiPoint3 GetPositionWithNode(const TESObjectREFR *apRefr, const BSFixedString &asNodeName) {
    NiPoint3A RetVal = apRefr->GetLocationOnReference();
    if (!asNodeName.QEmpty()) {
        NiAVObject *pRefr3D = apRefr->Get3D(false);
        if (pRefr3D) {
            NiAVObject *pNode3D = pRefr3D->GetObjectByName(asNodeName);
            if (pNode3D)
                RetVal = pNode3D->GetWorldTranslate();
        }
    }
    return RetVal;
}

}}  // namespace GameScript

namespace GameScript {

bool SuspendedScript::Save(BSStorage &arkStorage) const {
    // only the stacks of the global VM can be loaded
    BSTSmartPointer<BSScript::IVirtualMachine> pGlobalVM;
    QGlobalScriptVM(pGlobalVM);
    return pGlobalVM == pVM && arkStorage.Write(uiStackID) == BSStorageDefs::NONE;
}

bool SuspendedScript::Load(const BSStorage &akStorage) {
    QGlobalScriptVM(pVM);
    return akStorage.Read(uiStackID) == BSStorageDefs::NONE;
}

bool SaveSuspendedScriptArray(BSStorage &arkStorage, const BSTArray<SuspendedScript, BSTArrayHeapAllocator> &akSuspendedScripts) {
    bool bRetVal = arkStorage.Write(akSuspendedScripts.QSize()) == BSStorageDefs::NONE;
    if (bRetVal) {
        SaveSuspendedScriptArrayFunctor kFunctor(arkStorage);
        akSuspendedScripts.ForEach(kFunctor);
        bRetVal = kFunctor.QSuccess();
    }
    return bRetVal;
}

bool LoadSuspendedScriptArray(const BSStorage &akStorage, BSTArray<SuspendedScript, BSTArrayHeapAllocator> &arkSuspendedScripts) {
    arkSuspendedScripts.Clear(true);
    unsigned int uiCount = 0;
    bool bRetVal = akStorage.Read(uiCount) == BSStorageDefs::NONE;
    for (unsigned int uiCurItem = 0; uiCurItem < uiCount && bRetVal; ++uiCurItem) {
        SuspendedScript kScript;
        bRetVal = kScript.Load(akStorage);
        if (bRetVal)
            arkSuspendedScripts.Add(kScript);
    }
    return bRetVal;
}

void LogFormError(const TESForm *apObj, const char *apError, BSScript::IVirtualMachine *apVM, unsigned int aStackID,
                  BSScript::ErrorLogger::Severity aSeverity) {
    LogObjectError(
        [apObj, apVM](BSFixedString &arObjectName) {
            AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 427);
            const BSScript::IObjectHandlePolicy &rHandlePolicy =
                static_cast<const BSScript::IVirtualMachine *>(apVM)->GetObjectHandlePolicy();
            if (apObj) {
                const unsigned __int64 ObjHandle = rHandlePolicy.GetHandleForObject(apObj->GetFormType(), apObj);
                rHandlePolicy.ConvertHandleToString(ObjHandle, arObjectName);
            } else {
                arObjectName = sNoneObjNameC;
            }
        },
        apError, apVM, aStackID, aSeverity);
}

void LogFormError(const TESForm *apFormOrContainer, unsigned short aUniqueID, const char *apError, BSScript::IVirtualMachine *apVM,
                  unsigned int aStackID, BSScript::ErrorLogger::Severity aSeverity) {
    if (aUniqueID == 0) {
        LogFormError(apFormOrContainer, apError, apVM, aStackID, aSeverity);
    } else {
        LogObjectError(
            [apFormOrContainer, aUniqueID](BSFixedString &arObjectName) {
                HandlePolicy &rHandlePolicy = GameVM::QInstance().QHandlePolicy();
                const unsigned __int64 ObjHandle =
                    HandlePolicy::GetHandleForInventoryID(aUniqueID, apFormOrContainer ? apFormOrContainer->GetFormID() : 0);
                rHandlePolicy.ConvertHandleToString(ObjHandle, arObjectName);
            },
            apError, apVM, aStackID, aSeverity);
    }
}

void LogFormError(const RefrOrInventoryObj &aObj, const char *asError, BSScript::IVirtualMachine *apVM, unsigned int auiStackID,
                  BSScript::ErrorLogger::Severity aeSeverity) {
    if (aObj.QReference())
        LogFormError(aObj.QReference(), asError, apVM, auiStackID, aeSeverity);
    else
        LogFormError(aObj.QContainer(), aObj.QUniqueID(), asError, apVM, auiStackID, aeSeverity);
}

void LogFormError(const FormOrInventoryObj &aObj, const char *asError, BSScript::IVirtualMachine *apVM, unsigned int auiStackID,
                  BSScript::ErrorLogger::Severity aeSeverity) {
    TESForm *pForm = aObj.GetForm();
    if (pForm)
        LogFormError(pForm, asError, apVM, auiStackID, aeSeverity);
    else
        LogFormError(aObj.GetContainer(), aObj.GetUniqueID(), asError, apVM, auiStackID, aeSeverity);
}

void LogAliasError(const BGSBaseAlias *apAlias, const char *apError, BSScript::IVirtualMachine *apVM, unsigned int aStackID,
                   BSScript::ErrorLogger::Severity aSeverity) {
    LogObjectError(
        [apAlias, apVM](BSFixedString &arObjectName) {
            AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 510);
            BSScript::IObjectHandlePolicy &rHandlePolicy = apVM->GetObjectHandlePolicy();
            if (apAlias) {
                const unsigned __int64 ObjHandle = rHandlePolicy.GetHandleForObject(ALIAS_ID, apAlias);
                rHandlePolicy.ConvertHandleToString(ObjHandle, arObjectName);
            } else {
                arObjectName = sNoneObjNameC;
            }
        },
        apError, apVM, aStackID, aSeverity);
}

void LogHandleError(unsigned __int64 aObjHandle, const char *apError, BSScript::IVirtualMachine *apVM, unsigned int aStackID,
                    BSScript::ErrorLogger::Severity aSeverity) {
    LogObjectError(
        [apVM, aObjHandle](BSFixedString &arObjectName) {
            AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 536);
            apVM->GetObjectHandlePolicy().ConvertHandleToString(aObjHandle, arObjectName);
        },
        apError, apVM, aStackID, aSeverity);
}

bool WriteFormIDToSave(BSStorage &arkStorage, unsigned int auiFormID) {
    BGSNumericIDIndex kNumericIDIndex;
    kNumericIDIndex.SetNumericID(auiFormID);
    return arkStorage.Write(3, &kNumericIDIndex.cData1) == BSStorageDefs::NONE;
}

bool ReadFormIDFromSave(const BSStorage &aStorage, unsigned int &arFormID) {
    unsigned int SavedFormID;
    const bool RetVal = ReadFormIDFromSaveNoRemap(aStorage, SavedFormID);
    if (RetVal) {
        // forms that were created in the game can have another ID now
        arFormID = GameVM::QInstance().QHandlePolicy().GetSaveRemappedFormID(SavedFormID);
    }
    return RetVal;
}

bool ReadFormIDFromSaveNoRemap(const BSStorage &aStorage, unsigned int &arFormID) {
    BGSNumericIDIndex FormIDIndex;
    const bool RetVal = aStorage.Read(sizeof(FormIDIndex), &FormIDIndex.cData1) == BSStorageDefs::NONE;
    if (RetVal)
        arFormID = FormIDIndex.GetNumericID();
    return RetVal;
}

static const BSFixedString sOnStoryKillActorEventNameC("OnStoryKillActor");
static const BSFixedString sOnStoryAssaultActorEventNameC("OnStoryAssaultActor");
static const BSFixedString sOnStoryChangeLocationEventNameC("OnStoryChangeLocation");
static const BSFixedString sOnStoryClearLocationEventNameC("OnStoryClearLocation");
static const BSFixedString sOnStoryScriptEventNameC("OnStoryScript");
static const BSFixedString sOnStoryDialogueEventNameC("OnStoryDialogue");
static const BSFixedString sOnStoryHelloEventNameC("OnStoryHello");
static const BSFixedString sOnStoryActivateActorEventNameC("OnStoryActivateActor");
static const BSFixedString sOnStoryAddToPlayerEventNameC("OnStoryAddToPlayer");
static const BSFixedString sOnStoryRemoveFromPlayerEventNameC("OnStoryRemoveFromPlayer");
static const BSFixedString sOnStoryCraftItemEventNameC("OnStoryCraftItem");
static const BSFixedString sOnStoryPickLockEventNameC("OnStoryPickLock");
static const BSFixedString sStoryInfectionEventNameC("OnStoryInfection");
static const BSFixedString sOnStoryCureEventNameC("OnStoryCure");
static const BSFixedString sOnStoryNewVoicePowerEventNameC("OnStoryNewVoicePower");
static const BSFixedString sOnStoryDiscoverDeadBodyEventNameC("OnStoryDiscoverDeadBody");
static const BSFixedString sOnStoryIncreaseLevelEventNameC("OnStoryIncreaseLevel");
static const BSFixedString sOnStoryRelationshipChangeEventNameC("OnStoryRelationshipChange");
static const BSFixedString sOnStoryIntimidateNPCEventNameC("OnStoryIntimidateNPC");
static const BSFixedString sOnStoryBribeNPCEventNameC("OnStoryBribeNPC");
static const BSFixedString sOnStoryFlatterNPCEventNameC("OnStoryFlatterNPC");
static const BSFixedString sOnStoryPlayerGetsFavorEventNameC("OnStoryPlayerGetsFavor");
static const BSFixedString sOnStoryPayFineEventNameC("OnStoryPayFine");
static const BSFixedString sOnStoryJailEventNameC("OnStoryJail");
static const BSFixedString sOnStoryServedTimeEventNameC("OnStoryServedTime");
static const BSFixedString sOnStoryEscapeJailEventNameC("OnStoryEscapeJail");
static const BSFixedString sOnStoryTrespassEventNameC("OnStoryTrespass");
static const BSFixedString sOnStoryCrimeGoldEventNameC("OnStoryCrimeGold");
static const BSFixedString sOnStoryArrestEventNameC("OnStoryArrest");
static const BSFixedString sOnStoryCastMagicEventNameC("OnStoryCastMagic");
static const BSFixedString sOnStoryActorAttachEventNameC("OnStoryActorAttach");
static const BSFixedString sOnStoryLocationLoadedEventNameC("OnStoryLocationLoaded");
static const BSFixedString sOnStoryAttractionObjectEventNameC("OnStoryAttractionObject");
static const BSFixedString sOnStoryIronSightsEventNameC("OnStoryIronSights");
static const BSFixedString sOnStoryHackTerminalEventNameC("OnStoryHackTerminal");
static const BSFixedString sOnStoryMineExplosionEventNameC("OnStoryMineExplosion");
static const BSFixedString sOnStoryPickPocketEventNameC("OnStoryPickpocket");

// Sends the event of the story manager to the scripts of the quest that it starts. The IDs are those of the members of the event.
void TranslateAndDispatchStoryEvent(unsigned __int64 ahTargetObj, const BGSStoryEvent &akEvent, BSScript::IVirtualMachine &arVM) {
    if (akEvent.QEventIndex() == BGSKillActorEvent::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryKillActorEventNameC,
                       StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter,
                                           UIntStoryEventArgConverter, UIntStoryEventArgConverter>(
                           akEvent, arVM, "R1", "R2", "L1", "V1", "V2"), nullptr);
    } else if (akEvent.QEventIndex() == BGSAssualtActorEvent::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryAssaultActorEventNameC,
                       StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter,
                                           UIntStoryEventArgConverter>(akEvent, arVM, "R1", "R2", "L1", "V1"), nullptr);
    } else if (akEvent.QEventIndex() == BGSChangeLocationEvent::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryChangeLocationEventNameC,
                       StoryEventArguments<RefStoryEventArgConverter, LocationStoryEventArgConverter, LocationStoryEventArgConverter>(
                           akEvent, arVM, "R1", "L1", "L2"), nullptr);
    } else if (akEvent.QEventIndex() == BGSClearLocationEvent::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryClearLocationEventNameC,
                       StoryEventArguments<LocationStoryEventArgConverter>(akEvent, arVM, "L1"), nullptr);
    } else if (akEvent.QEventIndex() == BGSScriptEvent::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryScriptEventNameC,
                       StoryEventArguments<KeywordStoryEventArgConverter, LocationStoryEventArgConverter, RefStoryEventArgConverter,
                                           RefStoryEventArgConverter, UIntStoryEventArgConverter, UIntStoryEventArgConverter>(
                           akEvent, arVM, "K1", "L1", "R1", "R2", "V1", "V2"), nullptr);
    } else if (akEvent.QEventIndex() == BGSDialogueEvent::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryDialogueEventNameC,
                       StoryEventArguments<LocationStoryEventArgConverter, RefStoryEventArgConverter, RefStoryEventArgConverter>(
                           akEvent, arVM, "L1", "R1", "R2"), nullptr);
    } else if (akEvent.QEventIndex() == BGSHelloEvent::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryHelloEventNameC,
                       StoryEventArguments<LocationStoryEventArgConverter, RefStoryEventArgConverter, RefStoryEventArgConverter>(
                           akEvent, arVM, "L1", "R1", "R2"), nullptr);
    } else if (akEvent.QEventIndex() == BGSFavorEvent::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryActivateActorEventNameC,
                       StoryEventArguments<LocationStoryEventArgConverter, RefStoryEventArgConverter>(akEvent, arVM, "L1", "R1"), nullptr);
    } else if (akEvent.QEventIndex() == BGSAddToPlayerInventoryEvent::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryAddToPlayerEventNameC,
                       StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter,
                                           FormStoryEventArgConverter, UIntStoryEventArgConverter>(
                           akEvent, arVM, "R1", "R2", "L1", "F1", "V1"), nullptr);
    } else if (akEvent.QEventIndex() == BGSRemoveFromPlayerEvent::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryRemoveFromPlayerEventNameC,
                       StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter,
                                           FormStoryEventArgConverter, UIntStoryEventArgConverter>(
                           akEvent, arVM, "R1", "R2", "L1", "F1", "V1"), nullptr);
    } else if (akEvent.QEventIndex() == BGSCraftItemEvent::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryCraftItemEventNameC,
                       StoryEventArguments<RefStoryEventArgConverter, LocationStoryEventArgConverter, FormStoryEventArgConverter>(
                           akEvent, arVM, "R1", "L1", "F1"), nullptr);
    } else if (akEvent.QEventIndex() == BGSPickLockEvent::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryPickLockEventNameC,
                       StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter>(akEvent, arVM, "R1", "R2"), nullptr);
    } else if (akEvent.QEventIndex() == BGSInfectionEvent::QIndex()) {
        arVM.SendEvent(ahTargetObj, sStoryInfectionEventNameC,
                       StoryEventArguments<RefStoryEventArgConverter, FormStoryEventArgConverter>(akEvent, arVM, "R1", "F1"), nullptr);
    } else if (akEvent.QEventIndex() == BGSCureEvent::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryCureEventNameC,
                       StoryEventArguments<FormStoryEventArgConverter>(akEvent, arVM, "F1"), nullptr);
    } else if (akEvent.QEventIndex() == BGSNewVoicePowerEvent::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryNewVoicePowerEventNameC,
                       StoryEventArguments<RefStoryEventArgConverter, FormStoryEventArgConverter>(akEvent, arVM, "R1", "F1"), nullptr);
    } else if (akEvent.QEventIndex() == BGSDiscoverDeadBodyEvent::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryDiscoverDeadBodyEventNameC,
                       StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter>(
                           akEvent, arVM, "R1", "R2", "L1"), nullptr);
    } else if (akEvent.QEventIndex() == BGSIncreaseLevelEvent::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryIncreaseLevelEventNameC,
                       StoryEventArguments<UIntStoryEventArgConverter>(akEvent, arVM, "V1"), nullptr);
    } else if (akEvent.QEventIndex() == BGSRelationshipChangeRankEvent::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryRelationshipChangeEventNameC,
                       StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, UIntStoryEventArgConverter,
                                           UIntStoryEventArgConverter>(akEvent, arVM, "R1", "R2", "V1", "V2"), nullptr);
    } else if (akEvent.QEventIndex() == BGSIntimidateNPCEvent::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryIntimidateNPCEventNameC,
                       StoryEventArguments<RefStoryEventArgConverter>(akEvent, arVM, "R1"), nullptr);
    } else if (akEvent.QEventIndex() == BGSBribeNPCEvent::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryBribeNPCEventNameC,
                       StoryEventArguments<RefStoryEventArgConverter, UIntStoryEventArgConverter>(akEvent, arVM, "R1", "V1"), nullptr);
    } else if (akEvent.QEventIndex() == BGSFlatterNPCEvent::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryFlatterNPCEventNameC,
                       StoryEventArguments<RefStoryEventArgConverter>(akEvent, arVM, "R1"), nullptr);
    } else if (akEvent.QEventIndex() == BGSPlayerGetsFavorEvent::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryPlayerGetsFavorEventNameC,
                       StoryEventArguments<RefStoryEventArgConverter>(akEvent, arVM, "R1"), nullptr);
    } else if (akEvent.QEventIndex() == BGSPayFine::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryPayFineEventNameC,
                       StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, FormStoryEventArgConverter,
                                           UIntStoryEventArgConverter>(akEvent, arVM, "R1", "R2", "F1", "V1"), nullptr);
    } else if (akEvent.QEventIndex() == BGSJailEvent::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryJailEventNameC,
                       StoryEventArguments<RefStoryEventArgConverter, FormStoryEventArgConverter, LocationStoryEventArgConverter,
                                           UIntStoryEventArgConverter>(akEvent, arVM, "R1", "F1", "L1", "V1"), nullptr);
    } else if (akEvent.QEventIndex() == BGSServedTime::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryServedTimeEventNameC,
                       StoryEventArguments<LocationStoryEventArgConverter, FormStoryEventArgConverter, UIntStoryEventArgConverter,
                                           UIntStoryEventArgConverter>(akEvent, arVM, "L1", "F1", "V1", "V2"), nullptr);
    } else if (akEvent.QEventIndex() == BGSEscapeJailEvent::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryEscapeJailEventNameC,
                       StoryEventArguments<LocationStoryEventArgConverter, FormStoryEventArgConverter>(akEvent, arVM, "L1", "F1"), nullptr);
    } else if (akEvent.QEventIndex() == BGSTrespassEvent::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryTrespassEventNameC,
                       StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter,
                                           UIntStoryEventArgConverter>(akEvent, arVM, "R1", "R2", "L1", "V1"), nullptr);
    } else if (akEvent.QEventIndex() == BGSCrimeGoldEvent::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryCrimeGoldEventNameC,
                       StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, FormStoryEventArgConverter,
                                           UIntStoryEventArgConverter, UIntStoryEventArgConverter>(
                           akEvent, arVM, "R1", "R2", "F1", "V1", "V2"), nullptr);
    } else if (akEvent.QEventIndex() == BGSArrestEvent::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryArrestEventNameC,
                       StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter,
                                           UIntStoryEventArgConverter>(akEvent, arVM, "R1", "R2", "L1", "V1"), nullptr);
    } else if (akEvent.QEventIndex() == BGSCastMagicEvent::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryCastMagicEventNameC,
                       StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter,
                                           FormStoryEventArgConverter>(akEvent, arVM, "R1", "R2", "L1", "F1"), nullptr);
    } else if (akEvent.QEventIndex() == BGSOnActorAttachEvent::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryActorAttachEventNameC,
                       StoryEventArguments<RefStoryEventArgConverter, LocationStoryEventArgConverter>(akEvent, arVM, "R1", "L1"), nullptr);
    } else if (akEvent.QEventIndex() == BGSLocationLoadedStoryEvent::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryLocationLoadedEventNameC,
                       StoryEventArguments<LocationStoryEventArgConverter>(akEvent, arVM, "L1"), nullptr);
    } else if (akEvent.QEventIndex() == BGSAttractionObject::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryAttractionObjectEventNameC,
                       StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter,
                                           BoolStoryEventArgConverter>(akEvent, arVM, "R1", "R2", "L1", "V1"), nullptr);
    } else if (akEvent.QEventIndex() == BGSIronSights::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryIronSightsEventNameC,
                       StoryEventArguments<RefStoryEventArgConverter, FormStoryEventArgConverter>(akEvent, arVM, "R1", "F1"), nullptr);
    } else if (akEvent.QEventIndex() == BGSHackTerminal::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryHackTerminalEventNameC,
                       StoryEventArguments<RefStoryEventArgConverter, BoolStoryEventArgConverter>(akEvent, arVM, "R1", "V1"), nullptr);
    } else if (akEvent.QEventIndex() == BGSTriggerMineExplosionEvent::QIndex()) {
        arVM.SendEvent(ahTargetObj, sOnStoryMineExplosionEventNameC,
                       StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter>(akEvent, arVM, "R1", "R2"), nullptr);
    }
}

bool DetectionLOSToTarget(Actor *apActorViewer, TESObjectREFR *apTargetRefr, bool &arbPickPerformed) {
    arbPickPerformed = false;
    if (apActorViewer && apTargetRefr) {
        if (apActorViewer->QIsPlayer())
            return pPlayer->HasLOSToTarget(apTargetRefr, arbPickPerformed);
        // the detection of other actors knows actors only
        Actor *pActor = apTargetRefr->IsActor();
        if (pActor) {
            arbPickPerformed = true;
            return apActorViewer->RequestLOS(pActor, DETECTION_PRIORITY_NORMAL);
        }
    }
    return false;
}

bool DirectLOSToTarget(const TESObjectREFR *apViewerRefr, const BSFixedString &asViewerNode, TESObjectREFR *apTargetRefr,
                       const BSFixedString &asTargetNode, bool &arbPickPerformed) {
    arbPickPerformed = false;
    bool bRetVal = false;
    if (apViewerRefr && apTargetRefr) {
        NiPoint3 StartPosition = GetPositionWithNode(apViewerRefr, asViewerNode);
        NiPoint3 TargetPosition = GetPositionWithNode(apTargetRefr, asTargetNode);
        arbPickPerformed = true;

        // the pick goes through the viewer itself
        bhkNPCollisionObject *pViewerCollisionObj = bhkUtilFunctions::FindFirstCollisionObject(apViewerRefr->Get3D());
        CFilter ViewerFilter(0);
        if (pViewerCollisionObj)
            ViewerFilter = pViewerCollisionObj->GetCollisionFilterInfo();
        CFilter PickFilter(L_LOS);
        PickFilter.SetGroup(ViewerFilter.GetGroup());
        bhkPickData PickData(PickFilter, StartPosition, TargetPosition);
        NiAVObject *pHit3D = tes->Pick(PickData);
        TESObjectREFR *spHitRef = TESObjectREFR::FindReferenceFor3D(pHit3D);
        if (spHitRef == apTargetRefr) {
            bRetVal = true;
        } else if (!spHitRef && pHit3D) {
            bhkNPCollisionObject *pCol = bhkNPCollisionObject::GetbhkNPCollisionObject(pHit3D);
            if (pCol) {
                CFilter Fltr = pCol->GetCollisionFilterInfo();
                bRetVal = Fltr.GetGroup() != 1 && Fltr.GetGroup() != 7;
            }
        }
    }
    return bRetVal;
}

bool CheckDetectionLOSValid(Actor *apViewer, TESObjectREFR *apTarget, BSScript::IVirtualMachine *apVM, unsigned int auiStackID) {
    bool bRetVal = false;
    if (apViewer) {
        if (apTarget) {
            Actor *pActor = apTarget->IsActor();
            bRetVal = pActor != 0;
            if (!bRetVal) {
                if (!apViewer->QIsPlayer()) {
                    apVM->PostErrorToLogger("Non-player actors cannot request detection-based LOS to a non-actor", auiStackID,
                                            BSScript::ErrorLogger::ERR_ERROR);
                } else {
                    bRetVal = true;
                }
            }
        } else {
            apVM->PostErrorToLogger("Cannot check for detection LOS with a None target", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        }
    } else {
        apVM->PostErrorToLogger("Cannot check for detection LOS from a None actor", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
    return bRetVal;
}

bool SaveObjectReferenceHandle(BSStorage &arkStorage, const BSPointerHandle<TESObjectREFR> &ahObj) {
    unsigned int uiFormID = 0;
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > pObjToMove(ahObj);
    if (pObjToMove)
        uiFormID = pObjToMove->GetFormID();
    return WriteFormIDToSave(arkStorage, uiFormID);
}

bool LoadObjectReferenceHandle(const BSStorage &aStorage, BSPointerHandle<TESObjectREFR> &arObj, bool &arDataValid) {
    unsigned int FormID = 0;
    bool RetVal = ReadFormIDFromSave(aStorage, FormID);
    if (RetVal && FormID != 0) {
        TESForm *pForm = TESForm::GetFormByNumericID(FormID);
        bool FormValid = pForm != 0;
        if (FormValid) {
            TESObjectREFR *pRefr = pForm->IsReference();
            if (pRefr)
                arObj = pRefr->GetHandle();
            else
                FormValid = false;
        }
        arDataValid = arDataValid && FormValid;
    }
    return RetVal;
}

bool CreateVarFromValue(unsigned __int64 ahObjToConvert, const BSTSmartPointer<BSScript::ObjectTypeInfo> &apTargetType,
                        BSScript::IVirtualMachine &arVM, BSScript::Variable &arVarOut) {
    unsigned int uiNativeTypeID = 0;
    bool bIsNativeType = arVM.GetTypeIDForScriptObject(apTargetType->QName(), uiNativeTypeID);
    bool bRetVal = false;
    BSTSmartPointer<BSScript::Object> pNewObj;
    if (ahObjToConvert == arVM.GetObjectHandlePolicy().EmptyHandle()) {
        bRetVal = true;
    } else {
        // for a type that is not native the object has to have the script already
        bRetVal = arVM.FindBoundObject(ahObjToConvert, apTargetType->QName(), !bIsNativeType, pNewObj, false) && pNewObj;
        if (!bRetVal && bIsNativeType && arVM.GetObjectHandlePolicy().HandleIsType(uiNativeTypeID, ahObjToConvert)) {
            if (arVM.CreateObject(apTargetType->QName(), pNewObj) && pNewObj) {
                bRetVal = true;
                arVM.GetObjectBindPolicy().BindObject(pNewObj, ahObjToConvert);
            }
        }
    }
    if (bRetVal) {
        arVarOut = BSScript::Variable(BSScript::TypeInfo(apTargetType, false));
        arVarOut.FromObject(pNewObj);
    }
    return bRetVal;
}

int SortBySaveIDFunctor::operator()(const BSTSmartPointer<BSScript::Object> &apObj1, const BSTSmartPointer<BSScript::Object> &apObj2) const {
    unsigned __int64 uiSaveID1 = SaveLoadInterface.GetSaveHandleForObject(apObj1.GetPtr());
    unsigned __int64 uiSaveID2 = SaveLoadInterface.GetSaveHandleForObject(apObj2.GetPtr());
    int iRetVal = 0;
    if (uiSaveID1 < uiSaveID2)
        iRetVal = -1;
    else if (uiSaveID1 > uiSaveID2)
        iRetVal = 1;
    return iRetVal;
}

bool SaveEmptyMap(BSStorage &arStorage) {
    return arStorage.Write(0u) == BSStorageDefs::NONE;
}

bool SaveEmptySet(BSStorage &arStorage) {
    return arStorage.Write(0u) == BSStorageDefs::NONE;
}

BSSpinLock ConverterLock;

// The quest that the setting names. Its stages are written to the log.
unsigned int GetQuestFormIDToTrack(const BSScript::IVirtualMachine &aVM) {
    BSAutoLock<BSSpinLock> Lock(ConverterLock);
    if (!converted) {
        converted = true;
        const char *const pFormString = sVMTraceStatusOfQuest.String();
        if (!BSstrempty(pFormString)) {
            TESForm *const pForm = TESForm::GetFormByString(pFormString, ',');
            if (pForm) {
                if (pForm->GetFormType() == QUST_ID) {
                    questFormIDToTrack = pForm->GetFormID();
                    aVM.PostErrorToLogger(
                        [pForm](BSFixedString &arMessage) {
                            BSStaticStringT<1024> Buffer;
                            Buffer.SPrintF("Quest %s (%08X) being tracked...", pForm->GetFormEditorID(), pForm->GetFormID());
                            arMessage << Buffer.QString();
                        },
                        BSScript::ErrorLogger::ERR_INFO);
                } else {
                    aVM.PostErrorToLogger(
                        [pForm](BSFixedString &arMessage) {
                            BSStaticStringT<1024> Buffer;
                            Buffer.SPrintF("Form %s (%08X) is not a quest and cannot be tracked", pForm->GetFormEditorID(),
                                           pForm->GetFormID());
                            arMessage << Buffer.QString();
                        },
                        BSScript::ErrorLogger::ERR_ERROR);
                }
            } else {
                aVM.PostErrorToLogger(
                    [pFormString](BSFixedString &arMessage) {
                        BSStaticStringT<1024> Buffer;
                        Buffer.SPrintF("Cannot convert \"%s\" to a form for quest tracking - no quest will be tracked", pFormString);
                        arMessage << Buffer.QString();
                    },
                    BSScript::ErrorLogger::ERR_ERROR);
            }
        }
    }
    return questFormIDToTrack;
}

}  // namespace GameScript
