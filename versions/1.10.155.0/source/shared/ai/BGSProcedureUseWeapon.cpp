#include "bsmain/bspointerhandle.h"
#include "shared/ai/bgsprocedureuseweapon.h"
#include "shared/tesforms/objects/tesobjectweap.h"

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

bool BGSProcedureUseWeaponExecState::QInitialized() const {
    return pWeaponObject != 0 || uiWeaponType != 0;
}
