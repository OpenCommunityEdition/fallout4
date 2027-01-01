#include "bsmain/xinisetting.h"
#include "game/ai/camera/freecamerastate.h"

SettingT<INISettingCollection> fFreeCameraTranslationSpeed_G("fFreeCameraTranslationSpeed:Camera", 20.0f);
SettingT<INISettingCollection> fFreeCameraRotationSpeed_G("fFreeCameraRotationSpeed:Camera", 3.0f);
SettingT<INISettingCollection> fFreeCameraRunSpeed_G("fFreeCameraRunSpeed:Camera", 2.0f);
SettingT<INISettingCollection> fFreeCameraTriggerDeadzone_G("fFreeCameraTriggerDeadzone:Camera", 0.1f);

namespace {

const BSFixedString strCameraZUp("CameraZUp");
const BSFixedString strCameraZDown("CameraZDown");
const BSFixedString strWorldZUp("WorldZUp");
const BSFixedString strWorldZDown("WorldZDown");
const BSFixedString strLockToZPlane("LockToZPlane");

}  // namespace
