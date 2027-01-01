#include "bscore/memorymanager.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/setting.h"
#include "game/ai/actor.h"
#include "game/ai/actorpackagedata.h"
#include "game/ai/custompackages/guardpackage.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/iaiworldlocation.h"
#include "shared/ai/packagetarget.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace IAIWorldLocationSaveLoadUtils { void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer, const IAIWorldLocation *&apLocation); }
extern SettingT<GameSettingCollection> iGuardWarnings;
extern SettingT<GameSettingCollection> fAITrespassWarningTimer;

GuardPackageData::GuardPackageData() : iWarningMaxCount(iGuardWarnings.Int()) {
    float fFloat = fAITrespassWarningTimer.Float();
    bGuardLinkedRef = false;
    fTimeBetweenWarnings = fFloat;
}

GuardPackageData::~GuardPackageData() {}

void GuardPackageData::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    apSaveGameBuffer->SaveData(&fTimeBetweenWarnings, sizeof(fTimeBetweenWarnings), 0);
    apSaveGameBuffer->SaveData(&iWarningMaxCount, sizeof(iWarningMaxCount), 0);
    apSaveGameBuffer->SaveData(&bGuardLinkedRef, sizeof(bGuardLinkedRef), 0);
}

void GuardPackageData::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadData(&fTimeBetweenWarnings, sizeof(fTimeBetweenWarnings));
    apLoadGameBuffer->LoadData(&iWarningMaxCount, sizeof(iWarningMaxCount));
    apLoadGameBuffer->LoadData(&bGuardLinkedRef, sizeof(bGuardLinkedRef));
}

GuardActorPackageData::~GuardActorPackageData() {
    delete pSuspiciousOf;
    const IAIWorldLocation *pIAIWorldLocation = pWarnAndAttackArea;
    pSuspiciousOf = 0;
    if (pIAIWorldLocation)
        delete const_cast<IAIWorldLocation *>(pIAIWorldLocation);
    const IAIWorldLocation *pOtherIAIWorldLocation = pWarnOnlyArea;
    pWarnFromLoc = 0;
    if (pOtherIAIWorldLocation)
        delete const_cast<IAIWorldLocation *>(pOtherIAIWorldLocation);
    const IAIWorldLocation *pNewIAIWorldLocation = pAttackImmediatelyArea;
    pWarnFromLoc = 0;
    if (pNewIAIWorldLocation)
        delete const_cast<IAIWorldLocation *>(pNewIAIWorldLocation);
    pWarnFromLoc = 0;
}

void GuardActorPackageData::LoadGame(ActorPackageLoadFormBuffer *apCustomLoadGameBuffer) {
    BGSLoadFormBuffer *apLoadGameBuffer = apCustomLoadGameBuffer->pBuffer;
    bool bspecificSuspicions = false;
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&eState), 4);
    apLoadGameBuffer->LoadData(&fGuardTimer, 4);
    apLoadGameBuffer->LoadData(&iWarningCount, 4);
    apLoadGameBuffer->LoadFormID(hGuardWarnedActor);
    IAIWorldLocationSaveLoadUtils::LoadGame(apLoadGameBuffer, pWarnAndAttackArea);
    IAIWorldLocationSaveLoadUtils::LoadGame(apLoadGameBuffer, pWarnOnlyArea);
    IAIWorldLocationSaveLoadUtils::LoadGame(apLoadGameBuffer, pAttackImmediatelyArea);
    IAIWorldLocationSaveLoadUtils::LoadGame(apLoadGameBuffer, pWarnFromLoc);
    apLoadGameBuffer->LoadData(&bInterruptMode, 1);
    apLoadGameBuffer->LoadData(&bWaitingForWarnAnimToFinish, 1);
    apLoadGameBuffer->LoadData(&bspecificSuspicions, 1);
    if (bspecificSuspicions) {
        pSuspiciousOf = new PackageTarget;
        pSuspiciousOf->LoadGame(apLoadGameBuffer);
    }
}

void GuardActorPackageData::InitLoadGame(ActorPackageLoadFormBuffer *apLoadGameBuffer) {
    BGSLoadFormBuffer *pbuffer = apLoadGameBuffer->pBuffer;
    if (pWarnAndAttackArea)
        const_cast<IAIWorldLocation *>(pWarnAndAttackArea)->InitLoadGame(pbuffer);
    if (pWarnOnlyArea)
        const_cast<IAIWorldLocation *>(pWarnOnlyArea)->InitLoadGame(pbuffer);
    if (pAttackImmediatelyArea)
        const_cast<IAIWorldLocation *>(pAttackImmediatelyArea)->InitLoadGame(pbuffer);
    if (pWarnFromLoc)
        const_cast<IAIWorldLocation *>(pWarnFromLoc)->InitLoadGame(pbuffer);
}

void GuardActorPackageData::SetWarnedActor(BSPointerHandle<Actor> ahActor) {
    hGuardWarnedActor = ahActor;
    NiPointer<Actor> spguardWarnedActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hGuardWarnedActor, spguardWarnedActor);
    if (spguardWarnedActor)
        spguardWarnedActor->SetTargeted(true);
}

void GuardActorPackageData::SetSuspiciousOf(PackageTarget *apSuspiciousOf) {
    if (apSuspiciousOf) {
        if (!pSuspiciousOf)
            pSuspiciousOf = new PackageTarget;
        pSuspiciousOf->Copy(apSuspiciousOf);
    } else {
        delete pSuspiciousOf;
        pSuspiciousOf = 0;
    }
}

void GuardActorPackageData::SetAreas(const IAIWorldLocation *apWarnOnlyArea, const IAIWorldLocation *apWarnAndAttackArea,
    const IAIWorldLocation *apAttackImmediatelyArea) {
    pWarnOnlyArea = apWarnOnlyArea;
    pWarnAndAttackArea = apWarnAndAttackArea;
    pAttackImmediatelyArea = apAttackImmediatelyArea;
}

void GuardActorPackageData::SetWarnFromLoc(const IAIWorldLocation *apWarnFromLoc) {
    if (pWarnFromLoc) {
        delete const_cast<IAIWorldLocation *>(pWarnFromLoc);
        pWarnFromLoc = 0;
    }
    if (apWarnFromLoc)
        pWarnFromLoc = const_cast<IAIWorldLocation *>(apWarnFromLoc)->Clone();
}
