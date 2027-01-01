#include "bsmain/xinisetting.h"
#include "shared/tempeffects/bsdismember.h"

SettingT<INISettingCollection> BGSDismembermentManager::iNumSteps("iNumSteps:Dismemberment", 8);
SettingT<INISettingCollection> BGSDismembermentManager::bDisplayCutPlanes("bDisplayCutPlanes:Dismemberment", false);

namespace BSDismember {

SettingT<INISettingCollection> bDebugDismemberments("bDebugDismemberments:General", false);

}  // namespace BSDismember
