#include <math.h>
#include "bscore/bstevent.h"
#include "bscore/bstimer.h"
#include "bsdevices/bsinputevent.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/imenu.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/playercharacter.h"
#include "game/interface/hud/hudmodes.h"
#include "game/interface/interface3drenderer.h"
#include "game/interface/menus/gamemenubase.h"
#include "game/interface/menus/lockpickingmenu.h"
#include "gamebryo/corelibs/nianimation/nicontrollermanager.h"
#include "gamebryo/corelibs/nianimation/nicontrollersequence.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/tesobjectmisc.h"

extern TESObjectMISC *pLockpick;
extern NiPointer<PlayerCharacter> pPlayer;
namespace LocksPicked { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace Rumble { void ModifyContinuous(unsigned int, float); }
namespace HUDMode { const HUDModeType &QLockpickingMode(); }
namespace SendHUDMessage { void PopHudMode(const HUDModeType &); }
namespace InterfaceStrings { const BSFixedString &QLockpickingMenu3D(); }
namespace UIUtils { void PlayMenuSound(const char *); }
extern SettingT<INISettingCollection> fLockRotationSpeed;
extern BSTimer appTimer;

SettingT<INISettingCollection> fPickRotationSpeed("fPickRotationSpeed:Interface", 400.0f);
SettingT<INISettingCollection> fPickMouseRotationSpeed("fPickMouseRotationSpeed:Interface", 15.0f);
SettingT<GameSettingCollection> fPickMaxAngle("fPickMaxAngle", 90.0f);
SettingT<INISettingCollection> fLockRotationSpeed("fLockRotationSpeed:Interface", 80.0f);
SettingT<INISettingCollection> fLockMaxAngle("fLockMaxAngle:Interface", 90.0f);
SettingT<INISettingCollection> fLockPositionX("fLockPositionX:Interface", 0.0f);
SettingT<INISettingCollection> fLockPositionY("fLockPositionY:Interface", -10.0f);
SettingT<INISettingCollection> fLockPositionYWide("fLockPositionYWide:Interface", 70.0f);
SettingT<INISettingCollection> fLockPositionZ("fLockPositionZ:Interface", 1.0f);
SettingT<INISettingCollection> fLockCenterOffset("fLockCenterOffset:Interface", 1.3f);
SettingT<INISettingCollection> fLockRotCenterOffsetX("fLockRotCenterOffsetX:Interface", -0.2f);
SettingT<INISettingCollection> fLockRotCenterOffsetZ("fLockRotCenterOffsetZ:Interface", 1.4f);
SettingT<INISettingCollection> fUnlockDoorDelay("fUnlockDoorDelay:Interface", 1.5f);
SettingT<INISettingCollection> fLockpickMenuLightPosX("fLockpickMenuLightPosX:Interface", 30.0f);
SettingT<INISettingCollection> fLockpickMenuLightPosY("fLockpickMenuLightPosY:Interface", -25.0f);
SettingT<INISettingCollection> fLockpickMenuLightPosZ("fLockpickMenuLightPosZ:Interface", 100.0f);
SettingT<INISettingCollection> fLockpickMenuLightDiffuseX("fLockpickMenuLightDiffuseX:Interface", 0.95f);
SettingT<INISettingCollection> fLockpickMenuLightDiffuseY("fLockpickMenuLightDiffuseY:Interface", 0.984f);
SettingT<INISettingCollection> fLockpickMenuLightDiffuseZ("fLockpickMenuLightDiffuseZ:Interface", 0.9f);
SettingT<INISettingCollection> fLockpickMenuLightRadius("fLockpickMenuLightRadius:Interface", 480.0f);
SettingT<INISettingCollection> fLockpickingBrightness("fLockpickingBrightness:Interface", 2.5f);

namespace LocksPicked {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

void NotifyOfLockPicked() {
    QEventSource().Notify(Event());
}

}  // namespace LocksPicked

unsigned int LockpickingMenu::GetNumLockpicks() {
    return pPlayer->GetInventoryObjectCount(pLockpick);
}

void LockpickingMenu::CleanupMenu() {
    if (!bMenuCleanedUp) {
        Rumble::ModifyContinuous(uiPickDamageRumbleID_S, 0.0f);
        Rumble::ModifyContinuous(uiRotateLockRumbleID_S, 0.0f);
        SendHUDMessage::PopHudMode(HUDMode::QLockpickingMode());
        hPickTensionSound.Release(true);
        Interface3D::Renderer *pByName = Interface3D::Renderer::GetByName(InterfaceStrings::QLockpickingMenu3D());
        if (pByName)
            pByName->Release();
        eLockLevel_S = LL_COUNT;
        hPickModel = 0;
        hLockModel = 0;
        bModelsInit = false;
    }
    bMenuCleanedUp = true;
}

void LockpickingMenu::PlayAnimation(NiControllerManager *apAnimManager, NiControllerSequence *apAnim) {
    if (apAnimManager && apAnim) {
        apAnim->Activate(0, true, 1.0f, 0.0f, 0, false);
        if (apAnimManager == pLockAnimManager) {
            pCurrLockAnim = apAnim;
            fCurrLockAnimElapsedSecs = 0.0f;
        } else {
            pCurrPickAnim = apAnim;
            fCurrPickAnimElapsedSecs = 0.0f;
        }
        bAnimating = true;
    }
}

void LockpickingMenu::ResetLock() {
    fPickHealth_S = 100.0f;
    bTurningLock = false;
    PlayPickIntroAnimation();
    UpdateAnimations();
    RotateLockpickModel(fPickAngle);
    SendLockInfoToMenu();
}

bool LockpickingMenu::ShouldHandleEvent(const InputEvent *apInputEvent) {
    return (QMenuFlags() & 0x80000) > 0 && IsMenuDisplayEnabled() && bModelsInit && !bAnimating && !bTutorialMenuOpening;
}

void LockpickingMenu::RotateLockInputHelper(float afInputVal) {
    if (afInputVal != 0.0f) {
        if (!bTurningLock) {
            CalculateDamagePickAngle();
            UIUtils::PlayMenuSound("UILockpickingCylinderTurn");
        }
        RotateLock(fabsf(afInputVal) * fLockRotationSpeed.Float() * appTimer.QRealTimeDeltaSeconds());
        bTurningLock = true;
    } else {
        hPickTensionSound.Stop();
        Rumble::ModifyContinuous(uiPickDamageRumbleID_S, 0.0f);
        bTurningLock = false;
    }
}
