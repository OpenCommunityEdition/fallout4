#include <intrin.h>
#include "bscore/bstevent.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/bgsprocedureuseweapon.h"
#include "shared/ai/iaiworldlocation.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/tesobjectrefr.h"

unsigned int BGSProcedureUseWeapon::GetNumParamsExpected() const {
    return 20;
}

BGSProcedureUseWeaponExecState::BGSProcedureUseWeaponExecState() : pLocation(0), pTargetLocation(0), pTravelExecState(0), pWeaponObject(0),
                                                               uiWeaponType(0), hAttacker(BSUntypedPointerHandle<21, 5>::hNull),
                                                               hAttackTarget(BSUntypedPointerHandle<21, 5>::hNull), eUseWeaponStatus(0),
                                                               fUseItemTimer(0.0f), sShotsToFire(0), sShotsFired(0), sVolleysFired(0),
                                                               ucPowerAttacks(0), ucNormalAttacks(0) {
    TESObjectWEAP::RegisterWeaponFiredEvent(this);
}

BGSProcedureUseWeaponExecState::~BGSProcedureUseWeaponExecState() {
    BGSProcedureUseWeaponExecState::RecycleChildren();
    TESObjectWEAP::UnregisterWeaponFiredEvent(this);
}

BSEventNotifyControl BGSProcedureUseWeaponExecState::ProcessEvent(const WeaponFiredEvent &arEvt, BSTEventSource<WeaponFiredEvent> *) {
    NiPointer<TESObjectREFR> sp;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hAttacker, sp);
    if (sp) {
        if (sp == arEvt.spShooter)
            ++sShotsFired;
    }
    return Continue;
}

void BGSProcedureUseWeaponExecState::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    const IAIWorldLocation *pIAIWorldLocation = pLocation;
    if (pIAIWorldLocation)
        const_cast<IAIWorldLocation *>(pIAIWorldLocation)->InitLoadGame(apLoadGameBuffer);
    const IAIWorldLocation *pOtherIAIWorldLocation = pTargetLocation;
    if (pOtherIAIWorldLocation)
        const_cast<IAIWorldLocation *>(pOtherIAIWorldLocation)->InitLoadGame(apLoadGameBuffer);
}

bool BGSProcedureUseWeaponExecState::QInitialized() const {
    return pWeaponObject != 0 || uiWeaponType != 0;
}
