#include <windows.h>
#include "bscore/bsassert.h"
#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bsmenu/ui.h"
#include "game/ai/actor.h"
#include "game/ai/playercharacter.h"
#include "game/misc/calendar.h"
#include "game/misc/mainstatus.h"
#include "game/misc/tesstatsdb.local.h"
#include "shared/formcomponents/tesproduceform.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace BSBuildInfo { const char *GetExecutableName(); }
namespace BSBuildInfo { const char *GetConfigName(); }
namespace BSBuildInfo { const char *GetMachineName(); }
namespace BSBuildInfo { const char *GetCompName(); }
namespace BSBuildInfo { const char *GetVersionNumber(); }
namespace MainStatus { void RegisterForStageEvents(BSTEventSink<MainStatus::StageEvent> *apSink); }
namespace MainStatus { void UnregisterForStageEvents(BSTEventSink<MainStatus::StageEvent> *apSink); }
namespace PerkAdded { void NotifyOfAddedPerk(const Actor *apAdder, const BGSPerk *apPerk, unsigned char uiRank); }
namespace LevelIncrease { void NotifyOfLevelIncrease(unsigned int aNewLevel); }
extern NiPointer<PlayerCharacter> pPlayer;
namespace TESHarvestEvent { void RegisterSink(BSTEventSink<TESHarvestEvent::ItemHarvested> *apSink); }
namespace LevelIncrease { void RegisterSink(BSTEventSink<LevelIncrease::Event> *apSink); }
namespace PerkAdded { void RegisterSink(BSTEventSink<PerkAdded::Event> *apSink); }
namespace QuestStatus { void RegisterSink(BSTEventSink<QuestStatus::Event> *apSink); }
namespace ActorKill { void RegisterSink(BSTEventSink<ActorKill::Event> *apSink); }
namespace Bleedout { void RegisterSink(BSTEventSink<Bleedout::Event> *apSink); }
namespace Activation { void RegisterSink(BSTEventSink<Activation::Event> *apSink); }
namespace TESHarvestEvent { void UnregisterSink(BSTEventSink<TESHarvestEvent::ItemHarvested> *apSink); }
namespace LevelIncrease { void UnregisterSink(BSTEventSink<LevelIncrease::Event> *apSink); }
namespace PerkAdded { void UnregisterSink(BSTEventSink<PerkAdded::Event> *apSink); }
namespace QuestStatus { void UnregisterSink(BSTEventSink<QuestStatus::Event> *apSink); }
namespace ActorKill { void UnregisterSink(BSTEventSink<ActorKill::Event> *apSink); }
namespace Bleedout { void UnregisterSink(BSTEventSink<Bleedout::Event> *apSink); }
namespace Activation { void UnregisterSink(BSTEventSink<Activation::Event> *apSink); }
namespace { 
const char *pPipeToUse = "\\\\.\\pipe\\TESMessagePipe";
HANDLE hPipe = INVALID_HANDLE_VALUE;
char pDBToUse[64] = "TestTrackedEvents";
char *pDBOverride = nullptr;
unsigned __int64 uiTimeStamp = 0;
bool bRunning = false;
const unsigned int uiOutputSizeC = 8192;
char strOutput[uiOutputSizeC];
unsigned int uiCurrBufferPos = 0;
void InitSDM();
void KillSDM();
}

namespace {

void StartPipe() {}

void StartNotification() { uiCurrBufferPos = 0; }

void EndNotification() {
    if (uiCurrBufferPos)
        strOutput[--uiCurrBufferPos] = 0;
    BSstrcat(strOutput, sizeof(strOutput), " --platform \"PC\"");
    if (hPipe == INVALID_HANDLE_VALUE)
        GetLastError();
    STARTUPINFOA si;
    memset(&si, 0, sizeof(si));
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    PROCESS_INFORMATION pi;
    memset(&pi, 0, sizeof(pi));
    if (CreateProcessA("PCStatTracking\\EnterStatTrackingData.exe", strOutput, nullptr, nullptr, FALSE, CREATE_NEW_CONSOLE, nullptr, nullptr, &si, &pi)) {
        WaitForSingleObject(pi.hProcess, 1000);
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    }
}

void SendNotificationString(const char *pbuffer) {
    if (uiCurrBufferPos < uiOutputSizeC) {
        BSsprintf(strOutput + uiCurrBufferPos, uiOutputSizeC - uiCurrBufferPos, pbuffer);
        uiCurrBufferPos += BSstrlen(pbuffer);
        strOutput[uiCurrBufferPos++] = ' ';
    }
}

void EndPipe() {
    if (hPipe != INVALID_HANDLE_VALUE) {
        strOutput[uiCurrBufferPos++] = ' ';
        SendNotificationString("DB!exit");
        CloseHandle(hPipe);
        hPipe = INVALID_HANDLE_VALUE;
    }
}

StatTrackingCmdLine::StatTrackingCmdLine() : pExeName(BSBuildInfo::GetExecutableName()) {}

StatTrackingCmdLine::~StatTrackingCmdLine() {}

BSEventNotifyControl StatTrackingCmdLine::ProcessEvent(const MainStatus::StageEvent &akEvent, BSTEventSource<MainStatus::StageEvent> *) {
    if (akEvent.QStage() == MainStatus::StageEvent::InitialLoad) {
        bRunning = true;
        InitSDM();
    } else if (akEvent.QStage() == MainStatus::StageEvent::ShuttingDown) {
        MainStatus::UnregisterForStageEvents(this);
        KillSDM();
    }
    return Continue;
}

bool StatTrackingCmdLine::QRunning() const { return bRunning; }

const char *StatTrackingCmdLine::QExeName() const { return pExeName; }

StatTrackingCmdLine s_StatTrackingCmdLineHandler;

BSSpinLock dbLock;

char *DmPlatformPostScript(char *apBuffer, unsigned int auiSize) { return apBuffer; }

void DmGameTime() {
    char pbuffer[512];
    BSsprintf(pbuffer, sizeof(pbuffer), "--field \"GameTime\" --value %u --type d", Calendar::QInstance().GetDaysPassed());
    SendNotificationString(pbuffer);
}

void DmPlayerPosition() {
    if (pPlayer) {
        char pbuffer[512];
        BSsprintf(pbuffer, sizeof(pbuffer), "--field \"Worldspace\" --value %p --type i", pPlayer->GetWorldSpace());
        SendNotificationString(pbuffer);
        BSsprintf(pbuffer, sizeof(pbuffer), "--field \"ParentCell\" --value %p --type i", pPlayer->GetParentCell());
        SendNotificationString(pbuffer);
        if (pPlayer->Get3D()) {
            const NiPoint3 &location = pPlayer->GetLocationOnReference();
            BSsprintf(pbuffer, sizeof(pbuffer), "--field \"x\" --value %f --type f", location.x);
            SendNotificationString(pbuffer);
            BSsprintf(pbuffer, sizeof(pbuffer), "--field \"y\" --value %f --type f", location.y);
            SendNotificationString(pbuffer);
            BSsprintf(pbuffer, sizeof(pbuffer), "--field \"z\" --value %f --type f", location.z);
            SendNotificationString(pbuffer);
        }
    }
}

void DmStandardStuff() {
    char pbuffer[512];
    char *pdb = pDBToUse;
    if (pDBOverride)
        pdb = pDBOverride;
    SendNotificationString("EnterStatTrackingData.exe");
    BSsprintf(pbuffer, sizeof(pbuffer), "--db \"%s\"", pdb);
    SendNotificationString(pbuffer);
    DmGameTime();
    DmPlayerPosition();
    const char *pconfig = BSBuildInfo::GetConfigName();
    const char *pversion = BSBuildInfo::GetVersionNumber();
    BSsprintf(pbuffer, sizeof(pbuffer), "--builtOn \"%s\" --version \"%s\" --config \"%s\"", BSBuildInfo::GetCompName(), pversion, pconfig);
    SendNotificationString(pbuffer);
    BSsprintf(pbuffer, sizeof(pbuffer), "--machineEvt \"%s\"", BSBuildInfo::GetMachineName());
    SendNotificationString(pbuffer);
    BSsprintf(pbuffer, sizeof(pbuffer), "--exeName \"%s\"", s_StatTrackingCmdLineHandler.QExeName());
    SendNotificationString(pbuffer);
}

AutoDMer::AutoDMer() {
    StartNotification();
    DmStandardStuff();
}

AutoDMer::~AutoDMer() { EndNotification(); }

void OutputEntryID() {
    if (pDBOverride) {
        char pbuffer[512];
        BSsprintf(pbuffer, sizeof(pbuffer), "--field \"EntryID\" --value %llu --type i", uiTimeStamp);
        SendNotificationString(pbuffer);
    }
}

}  // namespace

namespace DBNotify {

void NotifyPosition() {
    AutoDMer autoMessage;
    char pbuffer[512];
    BSstrcpy(pbuffer, sizeof(pbuffer), "--table \"PlayerPosition\"");
    SendNotificationString(pbuffer);
}

bool QRunning() { return bRunning; }

NotifyPerksOnLoad::NotifyPerksOnLoad() {}

BSContainer::ForEachResult NotifyPerksOnLoad::operator()(PerkRankData *apPerkRank) {
    PerkAdded::NotifyOfAddedPerk(pPlayer, apPerkRank->pPerk, apPerkRank->cCurrentRank);
    return BSContainer::Continue;
}

void CurrentStatusDump(bool abDoAnyways, char *apDBOverride, unsigned __int64 auiTime) {
    bool bdisable = false;
    pDBOverride = apDBOverride;
    uiTimeStamp = auiTime;
    if (abDoAnyways && !bRunning) {
        InitSDM();
        bdisable = true;
    }
    if (bRunning) {
        LevelIncrease::NotifyOfLevelIncrease(pPlayer->GetLevel());
        pPlayer->NotifyOnLoadItemsInInventory();
        NotifyPerksOnLoad visit;
        pPlayer->ForEachPerk(visit);
    }
    pDBOverride = nullptr;
    if (bdisable)
        KillSDM();
}

}  // namespace DBNotify

namespace {

BSEventNotifyControl HarvestToDBHandler::ProcessEvent(const TESHarvestEvent::ItemHarvested &arEvt, BSTEventSource<TESHarvestEvent::ItemHarvested> *) {
    if (arEvt.pHarvestedBy && arEvt.pHarvestedBy->QIsPlayer() && arEvt.pItemHarvested) {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> locker(dbLock);
        AutoDMer autoMessage;
        char pbuffer[512];
        BSstrcpy(pbuffer, sizeof(pbuffer), "--table \"IngredientsHarvested\"");
        SendNotificationString(pbuffer);
        BSsprintf(pbuffer, sizeof(pbuffer), "--field ItemHarvested --value %u --type d", arEvt.pItemHarvested->GetFormID());
        SendNotificationString(pbuffer);
    }
    return Continue;
}

HarvestToDBHandler HarvestHandler;

BSEventNotifyControl InventoryToDBHandler::ProcessEvent(const InventoryInterface::CountChangedEvent &arEvt, BSTEventSource<InventoryInterface::CountChangedEvent> *) {
    TESBoundObject *pobj = BGSInventoryInterface::QInstance().GetObject(arEvt.uiItemID);
    if (arEvt.iNewCount != arEvt.iOldCount && arEvt.uiInventoryOwnerID == pPlayer->GetFormID() && pobj) {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> locker(dbLock);
        AutoDMer autoMessage;
        char pbuffer[512];
        BSstrcpy(pbuffer, sizeof(pbuffer), "--table \"ItemAdded\"");
        SendNotificationString(pbuffer);
        BSsprintf(pbuffer, sizeof(pbuffer), "--field \"Item\" --value %u --type i", pobj->GetFormID());
        SendNotificationString(pbuffer);
        BSsprintf(pbuffer, sizeof(pbuffer), "--field \"Difference\" --value %d --type i", arEvt.iNewCount - arEvt.iOldCount);
        SendNotificationString(pbuffer);
        static BSFixedString strbarterMenu("Barter Menu");
        BSsprintf(pbuffer, sizeof(pbuffer), "--field \"FromBarter\" --value %d --type i", UI::QInstance().GetMenuOpen(strbarterMenu) ? 1 : 0);
        SendNotificationString(pbuffer);
        OutputEntryID();
    }
    return Continue;
}

InventoryToDBHandler InventoryDBHandler;

BSEventNotifyControl LevelIncreaseToDBHandler::ProcessEvent(const LevelIncrease::Event &arEvt, BSTEventSource<LevelIncrease::Event> *) {
    BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> locker(dbLock);
    AutoDMer autoMessage;
    char pbuffer[512];
    BSstrcpy(pbuffer, sizeof(pbuffer), "--table \"LevelIncrease\"");
    SendNotificationString(pbuffer);
    BSsprintf(pbuffer, sizeof(pbuffer), "--field \"Level\" --value %u --type i", arEvt.uiNewLevel);
    SendNotificationString(pbuffer);
    OutputEntryID();
    return Continue;
}

LevelIncreaseToDBHandler LevelIncreaseHandler;

BSEventNotifyControl PerkAddToDBHandler::ProcessEvent(const PerkAdded::Event &arEvt, BSTEventSource<PerkAdded::Event> *) {
    if (arEvt.pAdder && arEvt.pAdder->QIsPlayer()) {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> locker(dbLock);
        AutoDMer autoMessage;
        char pbuffer[512];
        BSstrcpy(pbuffer, sizeof(pbuffer), "--table \"PerkAdded\"");
        SendNotificationString(pbuffer);
        BSsprintf(pbuffer, sizeof(pbuffer), "--field \"PerkRank\" --value %u --type i", arEvt.uiRank);
        SendNotificationString(pbuffer);
        BSsprintf(pbuffer, sizeof(pbuffer), "--field \"Perk\" --value %u --type i", arEvt.pPerk->GetFormID());
        SendNotificationString(pbuffer);
        OutputEntryID();
    }
    return Continue;
}

PerkAddToDBHandler PerkAddHandler;

BSEventNotifyControl ActorKillToDBHandler::ProcessEvent(const ActorKill::Event &arEvt, BSTEventSource<ActorKill::Event> *) {
    if (arEvt.pVictim) {
        if (arEvt.pKiller && arEvt.pKiller->QIsPlayer()) {
            BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> locker(dbLock);
            AutoDMer autoMessage;
            char pbuffer[512];
            BSstrcpy(pbuffer, sizeof(pbuffer), "--table \"ActorKill\"");
            SendNotificationString(pbuffer);
            BSsprintf(pbuffer, sizeof(pbuffer), "--field \"Victim\" --value %u --type i", arEvt.pVictim->GetFormID());
            SendNotificationString(pbuffer);
        } else if (arEvt.pVictim->QIsPlayer()) {
            BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> locker(dbLock);
            AutoDMer autoMessage;
            char pbuffer[512];
            BSstrcpy(pbuffer, sizeof(pbuffer), "--table \"PlayerDeath\"");
            SendNotificationString(pbuffer);
        }
    }
    return Continue;
}

ActorKillToDBHandler ActorKillHandler;

BSEventNotifyControl PlayerBleedoutToDBHandler::ProcessEvent(const Bleedout::Event &arEvt, BSTEventSource<Bleedout::Event> *) {
    if (arEvt.pActorBleedingOut && arEvt.pActorBleedingOut->QIsPlayer()) {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> locker(dbLock);
        AutoDMer autoMessage;
        char pbuffer[512];
        BSstrcpy(pbuffer, sizeof(pbuffer), "--table \"PlayerBleedout\"");
        SendNotificationString(pbuffer);
    }
    return Continue;
}

PlayerBleedoutToDBHandler PlayerBleedoutHandler;

BSEventNotifyControl QuestStatusToDBHandler::ProcessEvent(const QuestStatus::Event &arEvt, BSTEventSource<QuestStatus::Event> *) {
    if (arEvt.eStatus == QuestStatus::Completed || arEvt.eStatus == QuestStatus::Found) {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> locker(dbLock);
        AutoDMer autoMessage;
        char pbuffer[512];
        BSsprintf(pbuffer, sizeof(pbuffer), "--field \"Quest\" --value %u --type i", arEvt.pQuest->GetFormID());
        SendNotificationString(pbuffer);
        switch (arEvt.eStatus) {
        case QuestStatus::Completed:
            if (arEvt.pQuest->QQuestType() != QTYPE_MISCELLANEOUS) {
                BSstrcpy(pbuffer, sizeof(pbuffer), "--table \"QuestCompleted\"");
                SendNotificationString(pbuffer);
            }
            break;
        case QuestStatus::Found:
            if (arEvt.pQuest->QQuestType() != QTYPE_MISCELLANEOUS) {
                BSstrcpy(pbuffer, sizeof(pbuffer), "--table \"QuestStarted\"");
                SendNotificationString(pbuffer);
            }
            break;
        }
    }
    return Continue;
}

QuestStatusToDBHandler QuestStatusHandler;

BSEventNotifyControl ActivationToDBHandler::ProcessEvent(const Activation::Event &arEvt, BSTEventSource<Activation::Event> *) {
    if (arEvt.pActivator && arEvt.pActivator->QIsPlayer() && arEvt.pActivated && arEvt.pActivated->GetObjectReference()->GetFormType() == CONT_ID) {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> locker(dbLock);
        AutoDMer autoMessage;
        char pbuffer[512];
        BSstrcpy(pbuffer, sizeof(pbuffer), "--table \"ContainerOpened\"");
        SendNotificationString(pbuffer);
        BSsprintf(pbuffer, sizeof(pbuffer), "--field \"Container\" --value %u --type i", arEvt.pActivated->GetFormID());
        SendNotificationString(pbuffer);
    }
    return Continue;
}

ActivationToDBHandler ActivationHandler;

void InitSDM() {
    TESHarvestEvent::RegisterSink(&HarvestHandler);
    BGSInventoryInterface::QInstance().BSTEventSource<InventoryInterface::CountChangedEvent>::RegisterSink(&InventoryDBHandler);
    LevelIncrease::RegisterSink(&LevelIncreaseHandler);
    PerkAdded::RegisterSink(&PerkAddHandler);
    QuestStatus::RegisterSink(&QuestStatusHandler);
    ActorKill::RegisterSink(&ActorKillHandler);
    Bleedout::RegisterSink(&PlayerBleedoutHandler);
    Activation::RegisterSink(&ActivationHandler);
    bRunning = true;
}

void KillSDM() {
    TESHarvestEvent::UnregisterSink(&HarvestHandler);
    BGSInventoryInterface::QInstance().BSTEventSource<InventoryInterface::CountChangedEvent>::UnregisterSink(&InventoryDBHandler);
    LevelIncrease::UnregisterSink(&LevelIncreaseHandler);
    PerkAdded::UnregisterSink(&PerkAddHandler);
    QuestStatus::UnregisterSink(&QuestStatusHandler);
    ActorKill::UnregisterSink(&ActorKillHandler);
    Bleedout::UnregisterSink(&PlayerBleedoutHandler);
    Activation::UnregisterSink(&ActivationHandler);
    bRunning = false;
    EndPipe();
}

}  // namespace
