#include <math.h>
#include "bscore/bscoremath.h"
#include "bscore/bsrandom.h"
#include "bscore/bstevent.h"
#include "bscore/bstimer.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/win32/bscoremath_win32.inl"
#include "bsdevices/bsinputevent.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/imenu.h"
#include "bsmenu/uimessagequeue.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/playercharacter.h"
#include "game/interface/hud/hudmodes.h"
#include "game/interface/interface3drenderer.h"
#include "game/interface/menus/gamemenubase.h"
#include "game/interface/menus/lockpickingmenu.h"
#include "gamebryo/corelibs/nianimation/nicontrollermanager.h"
#include "gamebryo/corelibs/nianimation/nicontrollersequence.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectmisc.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<INISettingCollection> fPickRotationSpeed;
static BSFixedString strRotateLock;
static BSFixedString strRotatePick;
extern SettingT<GameSettingCollection> sOutOfLockpicks;
extern TESObjectMISC *pLockpick;
namespace InterfaceStrings { const BSFixedString &QLockpickingMenu(); }
namespace SendHUDMessage { void ShowHUDMessage(const char *apcMessageA, const char *apcSoundA, bool abThrottle, bool abWarning); }
namespace UIUtils { void PlayMenuSound(const char *apSoundNameA); }
extern SettingT<INISettingCollection> fLockMaxAngle;
#undef BS_FILE
#define BS_FILE "Interface\\Menus\\LockpickingMenu.cpp"
extern SettingT<GameSettingCollection> sImpossibleLock;
namespace { extern unsigned __int64 uiUnlockDoorDelayTimer; }
extern SettingT<INISettingCollection> fPickMouseRotationSpeed;
extern SettingT<INISettingCollection> fLockCenterOffset;
extern SettingT<GameSettingCollection> *pLockLevelNames[9];
extern SettingT<GameSettingCollection> fPickMaxAngle;
static float fprevAngleDelta = 0.0f;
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

void LockpickingMenu::PlayPickIntroAnimation() {
    const TESBoundObject *alternate = static_cast<const TESBoundObject *>(BGSDefaultObjectManager::GetDefaultObject(DO_SKELETON_KEY));
    bool bResult = pPlayer->GetInventoryObjectCount(pLockpick) || (alternate && pPlayer->GetInventoryObjectCount(alternate));
    if (bResult) {
        PlayAnimation(pPickAnimManager, pPickIntroAnim);
        UIUtils::PlayMenuSound("UILockpickingEnter");
        return;
    }
    SendHUDMessage::ShowHUDMessage(sOutOfLockpicks.uValue.str, 0, true, true);
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QLockpickingMenu(), UIMT_HIDE);
}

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

NiPoint3 LockpickingMenu::GetLockCenterOffset() {
    NiPoint3 kPoint;
    float fangle = (fLockMaxAngle.uValue.f - fLockAngle) * DEG_TO_RAD;
    kPoint.x = BSCos(fangle) * fLockCenterOffset.uValue.f;
    kPoint.y = 0.0f * fLockCenterOffset.uValue.f;
    kPoint.z = BSSin(fangle) * fLockCenterOffset.uValue.f;
    return kPoint;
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

void LockpickingMenu::RotateLockpick(float afAngleDelta) {
    float fsoundCheckDelta = fPickMaxAngle.uValue.f * 0.2f;
    float fOldStep = fmodf(fPickAngle, fsoundCheckDelta);
    fPickAngle -= afAngleDelta;
    float fMax = fPickMaxAngle.uValue.f;
    float fMin = -fMax;
    if (fPickAngle > fMax) {
        fPickAngle = fMax;
    } else if (fPickAngle < fMin)
        fPickAngle = fMin;
    if (pPickBendAnim)
        pPickBendAnim->SetPhase((pPickBendAnim->GetBeginKeyTime() - pPickBendAnim->GetEndKeyTime()) * (fPickHealth_S * 0.01f) + pPickBendAnim->GetEndKeyTime(), false);
    RotateLockpickModel(fPickAngle);
    float fNewStep = fmodf(fPickAngle, fsoundCheckDelta);
    bool bResult = ((afAngleDelta > 0.0f && fOldStep > fNewStep) || (afAngleDelta < 0.0f && fNewStep > fOldStep))
        && !BSRandom::UnsignedInt(10) || (afAngleDelta != 0.0f && fprevAngleDelta == 0.0f);
    if (bResult)
        UIUtils::PlayMenuSound("UILockpickingPickMovement");
    Scaleform::GFx::Value param(static_cast<double>(fPickAngle));
    MenuObj.Invoke("UpdatePickAngle", 0, &param, 1);
    fprevAngleDelta = afAngleDelta;
}

void LockpickingMenu::RotateLockModel(float afAngle) {
    if (!hLockModel.operator->() || !hLockModel->QData())
        return;
    NiControllerSequence *seq = pLockRotateAnim;
    NiUpdateData UpdateData(0.0f, 1);
    if (!seq)
        return;
    seq->SetPhase((seq->GetEndKeyTime() - seq->GetBeginKeyTime()) * (afAngle / fLockMaxAngle.uValue.f) + seq->GetBeginKeyTime(), false);
    hLockModel->QData()->Update(UpdateData);
}

void LockpickingMenu::ResetLock() {
    fPickHealth_S = 100.0f;
    bTurningLock = false;
    PlayPickIntroAnimation();
    UpdateAnimations();
    RotateLockpickModel(fPickAngle);
    SendLockInfoToMenu();
}

void LockpickingMenu::SendLockInfoToMenu() {
    Scaleform::GFx::Value params[2];
    params[0].SetString(pLockLevelNames[eLockLevel_S]->String());
    params[1].SetUInt(pPlayer->GetInventoryObjectCount(pLockpick));
    MenuObj.Invoke("SetLockInfo", 0, params, 2);
}

bool LockpickingMenu::ShouldHandleEvent(const InputEvent *apInputEvent) {
    return (QMenuFlags() & 0x80000) > 0 && IsMenuDisplayEnabled() && bModelsInit && !bAnimating && !bTutorialMenuOpening;
}

void LockpickingMenu::HandleEvent(const ButtonEvent *apEvent) {
    if (operator==(const_cast<ButtonEvent *>(apEvent)->QUserEvent(), strRotateLock)) {
        RotateLockInputHelper(apEvent->QAnalogValue());
        apEvent->SetHandled_Stop();
        return;
    }
    if (IMenu::ShouldHandleEvent(apEvent))
        IMenu::HandleEvent(apEvent);
}

void LockpickingMenu::HandleEvent(const ThumbstickEvent *apEvent) {
    bool bResult = !bTurningLock && operator==(const_cast<ThumbstickEvent *>(apEvent)->QUserEvent(), strRotatePick);
    if (bResult) {
        float eventCubed = apEvent->QXValue();
        RotateLockpick(eventCubed * eventCubed * eventCubed * fPickRotationSpeed.uValue.f * appTimer.QRealTimeDeltaSeconds());
        apEvent->SetHandled_Stop();
        return;
    }
    if (operator==(const_cast<ThumbstickEvent *>(apEvent)->QUserEvent(), strRotateLock))
        RotateLockInputHelper(apEvent->QXValue());
    apEvent->SetHandled_Stop();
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

void LockpickingMenu::HandleEvent(const MouseMoveEvent *apEvent) {
    if (!bTurningLock) {
        if (operator==(const_cast<MouseMoveEvent *>(apEvent)->QUserEvent(), strRotatePick))
            RotateLockpick(apEvent->QMouseInputX() * fPickMouseRotationSpeed.uValue.f * appTimer.QRealTimeDeltaSeconds());
    }
    apEvent->SetHandled_Stop();
}

void LockpickingMenu::OpenLockpickingMenu(TESObjectREFR *apLockedRef) {
    AutoMemContext tempMemContext(MC_UI_SYSTEM, true, BS_FILE, 1068);
    if (apLockedRef) {
        ExtraLock *pextralock = apLockedRef->GetExtraLock();
        LOCK_LEVEL elevel;
        if (pextralock)
            elevel = pextralock->pLock->GetLockLevel(apLockedRef);
        else
            elevel = apLockedRef->GetLock()->GetLockLevel(apLockedRef);
        const TESBoundObject *pKey = static_cast<const TESBoundObject *>(BGSDefaultObjectManager::GetDefaultObject(DO_SKELETON_KEY));
        if (pextralock && (elevel == LL_REQUIRES_KEY || pextralock->pLock->IsBroken())) {
            SendHUDMessage::ShowHUDMessage(sImpossibleLock.uValue.str, "DRSLocked", true, true);
        } else {
            bool b = pPlayer->GetInventoryObjectCount(pLockpick) || (pKey && pPlayer->GetInventoryObjectCount(pKey));
            if (b) {
                pLockTarget_S = apLockedRef;
                eLockLevel_S = elevel;
                uiUnlockDoorDelayTimer = 0;
                UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QLockpickingMenu(), UIMT_SHOW);
            } else {
                SendHUDMessage::ShowHUDMessage(sOutOfLockpicks.uValue.str, "DRSLocked", true, true);
            }
        }
    }
}
