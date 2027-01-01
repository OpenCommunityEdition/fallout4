#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "shared/formcomponents/bgsopencloseform.local.h"

extern SettingT<INISettingCollection> fAutoCloseDelay;

SettingT<INISettingCollection> bAnimateDoorPhysics("bAnimateDoorPhysics:General", false);
SettingT<INISettingCollection> fAutoCloseDelay("fAutoCloseDelay:General", 0.5f);

namespace {

void BSAutoCloseController::ResetTime() {
    fTimer = fAutoCloseDelay.Float();
}

}  // namespace
