#include "bscore/bstpointbase.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/camera/freecamerastate.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"

extern SettingT<INISettingCollection> fMovementAxisDeadzone_G;
extern SettingT<INISettingCollection> fTriggerDeadzone_G;
namespace { extern float fSavedMovementDeadzone; }
namespace { extern float fSavedTriggerDeadzone; }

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

FreeCameraState::~FreeCameraState() {
}

void FreeCameraState::End() {
    fTriggerDeadzone_G = fSavedTriggerDeadzone;
    fMovementAxisDeadzone_G = fSavedMovementDeadzone;
    BSInputEnableManager::QInstance().ClearForcedState();
}

void FreeCameraState::GetRotation(NiQuaternion &arRotation) const {
    NiMatrix3 rotMat;
    rotMat.FromEulerAnglesZXY(Rotation.y, Rotation.x, 0.0f);
    arRotation.FromRotation(rotMat);
}

void FreeCameraState::GetTranslation(NiPoint3 &arTranslation) const {
    arTranslation = Translation;
}

void FreeCameraState::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    apSaveGameBuffer->SaveData(&Translation, sizeof(Translation), 0);
    apSaveGameBuffer->SaveData(&Rotation, sizeof(Rotation), 0);
    apSaveGameBuffer->SaveData(&UpDown, sizeof(UpDown), 0);
    apSaveGameBuffer->SaveData(&iWorldZDirection, sizeof(iWorldZDirection), 0);
    apSaveGameBuffer->SaveData(&bRunInput, sizeof(bRunInput), 0);
    apSaveGameBuffer->SaveData(&bLockToZPlane, sizeof(bLockToZPlane), 0);
}
