#include "shared/ai/bgsprocedureuseweapon.h"
#include "shared/tesforms/objects/tesobjectweap.h"

unsigned int BGSProcedureUseWeapon::GetNumParamsExpected() const {
    return 20;
}

BGSProcedureUseWeaponExecState::~BGSProcedureUseWeaponExecState() {
    BGSProcedureUseWeaponExecState::RecycleChildren();
    TESObjectWEAP::UnregisterWeaponFiredEvent(this);
}

bool BGSProcedureUseWeaponExecState::QInitialized() const {
    return pWeaponObject != 0 || uiWeaponType != 0;
}
