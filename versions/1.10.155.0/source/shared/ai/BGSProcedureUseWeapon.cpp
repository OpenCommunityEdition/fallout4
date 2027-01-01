#include "shared/ai/bgsprocedureuseweapon.h"

bool BGSProcedureUseWeaponExecState::QInitialized() const {
    return pWeaponObject != 0 || uiWeaponType != 0;
}
