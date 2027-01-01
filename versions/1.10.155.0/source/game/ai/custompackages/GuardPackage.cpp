#include "bsmain/setting.h"
#include "game/ai/custompackages/guardpackage.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> iGuardWarnings;
extern SettingT<GameSettingCollection> fAITrespassWarningTimer;

GuardPackageData::GuardPackageData() : iWarningMaxCount(iGuardWarnings.Int()) {
    float fFloat = fAITrespassWarningTimer.Float();
    bGuardLinkedRef = false;
    fTimeBetweenWarnings = fFloat;
}

GuardPackageData::~GuardPackageData() {}
