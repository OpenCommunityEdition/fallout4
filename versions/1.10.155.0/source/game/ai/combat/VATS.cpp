#include <float.h>
#include <intrin.h>
#include "bscore/bsautolock.h"
#include "bscore/bsrandom.h"
#include "bscore/bssimplelist.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bstimer.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/win32/bscoremath_win32.inl"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/combat/hitdata.h"
#include "game/ai/combat/projectile.h"
#include "game/ai/combat/vats.h"
#include "game/ai/combat/vats.local.h"
#include "game/ai/playercharacter.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actionpoints.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsentrypoint.h"
#include "shared/tesforms/gameplay/bgscamerapath.h"
#include "shared/tesforms/gameplay/bgscamerashot.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/world/imagespacemodifierinstance.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

extern SettingT<INISettingCollection> fVATSReloadMinTimeMult;
namespace VATSUtils { extern NiPoint3 DeferredPathLoc; }
namespace VATSUtils { extern float fDesiredWarpRadius; }
namespace VATSUtils { void ApplyPathStraightLine(const NiPointer<Actor> &aspVATSAttacker, const NiPointer<TESObjectREFR> &aspTargetRef, float afRadius); }
extern BGSDefaultObject VATSMysteriousStranger;
namespace { BSTEventSource<VATSCommand> &QVATSCommandSource(); }
extern SettingT<INISettingCollection> bVATSCriticalDeathPlayback;
namespace { BSTEventSource<VATSEvents::ModeChange> &QModeChangeSource(); }
extern SettingT<GameSettingCollection> fVATSCriticalChargeLimit;
extern SettingT<GameSettingCollection> fVATSCameraMinTime;

#ifdef BETAVERSION
extern float fDebugPlayerTimeMultiplier;
#endif

SettingT<INISettingCollection> fVATSPathGenTimeMax("fVATSPathGenTimeMax:VATS", 1.0f);
SettingT<INISettingCollection> bVATSDisable("bVATSDisable:VATS", true);
SettingT<INISettingCollection> bVATSForceRanged("bVATSForceRanged:VATS", false);
SettingT<INISettingCollection> bVATSMultipleCombatants("bVATSMultipleCombatants:VATS", false);
SettingT<INISettingCollection> bVATSAllowNoKill("bVATSAllowNoKill:VATS", false);
SettingT<INISettingCollection> bVATSIgnoreProjectileTest("bVATSIgnoreProjectileTest:VATS", false);
SettingT<INISettingCollection> bVATSRangedSelective("bVATSRangedSelective:VATS", true);
SettingT<INISettingCollection> bVATSPlayerDeath("bVATSPlayerDeath:VATS", true);
SettingT<INISettingCollection> bVATSCriticalDeathPlayback("bVATSCriticalDeathPlayback:VATS", false);
SettingT<INISettingCollection> fVATSLightLevelMin("fVATSLightLevelMin:VATS", -100.0f);
SettingT<INISettingCollection> fVATSLightLevelMax("fVATSLightLevelMax:VATS", 400.0f);
SettingT<INISettingCollection> fVATSLightAngle("fVATSLightAngle:VATS", 0.0f);
SettingT<INISettingCollection> fVATSLightDistance("fVATSLightDistance:VATS", 100.0f);
SettingT<INISettingCollection> fVATSLightElevation("fVATSLightElevation:VATS", 100.0f);
SettingT<INISettingCollection> fVatsLightColorR("fVatsLightColorR:VATS", 0.7f);
SettingT<INISettingCollection> fVatsLightColorG("fVatsLightColorG:VATS", 0.7f);
SettingT<INISettingCollection> fVatsLightColorB("fVatsLightColorB:VATS", 0.7f);
SettingT<INISettingCollection> fVATSKillMoveEnd("fVATSKillMoveEnd:VATS", 4.0f);
SettingT<INISettingCollection> fVATSCastingAfterKillDelay("fVATSCastingAfterKillDelay:VATS", 1.2f);
SettingT<INISettingCollection> bVatsDebug("bVatsDebug:VATS", false);
SettingT<INISettingCollection> fVATSAttackTimeSecMin("fVATSAttackTimeSecMin:VATS", 0.3f);
SettingT<INISettingCollection> fVATSProjectileMissLimitDeg("fVATSProjectileMissLimitDeg:VATS", 5.0f);
SettingT<INISettingCollection> fVATSProjectileHide3DAngleDeg("fVATSProjectileHide3DAngleDeg:VATS", 20.0f);
SettingT<INISettingCollection> fVATSSightedEnterSec("fVATSSightedEnterSec:VATS", 0.5f);
SettingT<INISettingCollection> fVATSReloadMinTimeMult("fVATSReloadMinTimeMult:VATS", 0.66f);
BSFixedString VATSFillCrit("VATSFillCrit");

namespace {

void NotifyVATSCommand(const VATSCommand &arCommand) {
    QVATSCommandSource().Notify(arCommand);
}

void IncreaseCriticalCharge(float afCritAdjust, bool abFillBar) {
    float fnewCharge = afCritAdjust + pPlayer->QVATSCriticalCharge();
    if (fnewCharge >= fVATSCriticalChargeLimit.uValue.f) {
        unsigned int uicurrCritCount = pPlayer->QVATSCriticalCount();
        unsigned int uimaxCritCount = pPlayer->QMaxVATSCriticalCount();
        if (uimaxCritCount && uicurrCritCount < uimaxCritCount) {
            while (fnewCharge > fVATSCriticalChargeLimit.uValue.f && uicurrCritCount < uimaxCritCount) {
                ++uicurrCritCount;
                fnewCharge -= fVATSCriticalChargeLimit.uValue.f;
                float fextraCritChance = 0.0f;
                BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_VATS_CRIT_FILL_CHANCE_ON_BANK, pPlayer, &fextraCritChance);
                float fChance = fextraCritChance;
                if (BSRandom::Float0To1() <= fChance)
                    fnewCharge += fVATSCriticalChargeLimit.uValue.f;
            }
            if (abFillBar && fnewCharge >= fVATSCriticalChargeLimit.uValue.f)
                ++uicurrCritCount;
            pPlayer->SetVATSCriticalCount(BSMIN(uimaxCritCount, uicurrCritCount));
        }
    }
    if (abFillBar)
        fnewCharge = fVATSCriticalChargeLimit.uValue.f;
    pPlayer->SetVATSCriticalCharge(BSMIN(fVATSCriticalChargeLimit.uValue.f, fnewCharge));
}

void SpendCriticalCharge() {
    PlayerCharacter *state = pPlayer;
    if (state->QVATSCriticalCharge() >= fVATSCriticalChargeLimit.uValue.f) {
        pPlayer->SetVATSCriticalCharge(0.0f);
    } else {
        unsigned int uicurrCritCount = pPlayer->QVATSCriticalCount();
        if (uicurrCritCount)
            pPlayer->SetVATSCriticalCount(uicurrCritCount - 1);
    }
    float fextraCritChance = 0.0f;
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_VATS_CRIT_FILL_CHANCE_ON_USE, pPlayer, &fextraCritChance);
    float fnewCharge = fextraCritChance;
    if (BSRandom::Float0To1() > fnewCharge)
        return;
    float acc = fVATSCriticalChargeLimit.uValue.f + pPlayer->QVATSCriticalCharge();
    if (acc >= fVATSCriticalChargeLimit.uValue.f) {
        unsigned int uimaxCritCount = pPlayer->QVATSCriticalCount();
        unsigned int limit = pPlayer->QMaxVATSCriticalCount();
        if (limit && uimaxCritCount < limit) {
            while (acc > fVATSCriticalChargeLimit.uValue.f) {
                if (limit <= uimaxCritCount)
                    break;
                ++uimaxCritCount;
                acc -= fVATSCriticalChargeLimit.uValue.f;
                float sampleSlot = 0.0f;
                BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_VATS_CRIT_FILL_CHANCE_ON_BANK, pPlayer, &sampleSlot);
                float sample = sampleSlot;
                if (BSRandom::Float0To1() <= sample)
                    acc += fVATSCriticalChargeLimit.uValue.f;
            }
            if (limit < uimaxCritCount)
                uimaxCritCount = limit;
            pPlayer->SetVATSCriticalCount(uimaxCritCount);
        }
    }
    float fValue = fVATSCriticalChargeLimit.uValue.f;
    if (fValue >= acc)
        fValue = acc;
    pPlayer->SetVATSCriticalCharge(fValue);
}

}  // namespace

namespace VATSEvents {

void UnregisterForModeChange(BSTEventSink<ModeChange> &arSink) {
    AutoMemContext tempMemContext(MC_GAME_PLAYER, false, __FILE__, __LINE__);
    QModeChangeSource().UnregisterSink(&arSink);
}

void RegisterForCommandEvent(BSTEventSink<VATSCommand> &arSink) {
    AutoMemContext tempMemContext(MC_GAME_PLAYER, false, __FILE__, __LINE__);
    QVATSCommandSource().RegisterSink(&arSink);
}

void UnregisterForCommandEvent(BSTEventSink<VATSCommand> &arSink) {
    AutoMemContext tempMemContext(MC_GAME_PLAYER, false, __FILE__, __LINE__);
    QVATSCommandSource().UnregisterSink(&arSink);
}

}  // namespace VATSEvents

void VATSCameraContext::ClearCamera() {
    BGSCameraShot *ptr = pCamera;
    if (ptr)
        ptr->FreeCamera();
    fDynamicCamCutTime = -1.0f;
    pCamera = 0;
    fCameraTimer = 0.0f;
    fCameraMinTimer = 0.0f;
    fDynamicCamShotTimer = 0.0f;
    fDynamicCamActionTime = 0.0f;
    fDynamicCamIntroTime = 0.0f;
    fDynamicCamOutroTime = 0.0f;
}

void VATSCameraContext::ResetDolly() {
    DollyStartingPos = NiPoint3::ZERO;
    fDollyStartTime = -1.0f;
    fDollyPercentage = 0.0f;
    fDollyTime = 0.0f;
    bDollyToNewPos = false;
}

void VATSCameraContext::ClearContext() {
    DollyStartingPos = NiPoint3::ZERO;
    fDollyStartTime = -1.0f;
    fDollyPercentage = 0.0f;
    fDollyTime = 0.0f;
    bDollyToNewPos = false;
    bPlayCameraZoomSounds = false;
    if (pCamera)
        pCamera->FreeCamera();
    pCamera = 0;
    fCameraTimer = 0.0f;
    fCameraMinTimer = 0.0f;
    fDynamicCamCutTime = -1.0f;
    fDynamicCamShotTimer = 0.0f;
    fDynamicCamActionTime = 0.0f;
    fDynamicCamIntroTime = 0.0f;
    fDynamicCamOutroTime = 0.0f;
    pCameraPath = 0;
    pCameraList = 0;
    fNextHitFrameSec = FLT_MAX;
    bAdvanceCameraShot = false;
    bHasFollowCamera = false;
    bHasHitCamera = false;
    bDynamicCameraTimes = false;
    bCameraPathFinished = true;
    eCameraAction = BGSCameraShot::CA_SHOOT;
    if (pImagespaceMod)
        ImageSpaceModifierInstance::Stop(pImagespaceMod);
    pImagespaceMod = 0;
    if (pTransitionImagespaceMod)
        ImageSpaceModifierInstance::Stop(pTransitionImagespaceMod);
    pTransitionImagespaceMod = 0;
}

float VATSCameraContext::ScaleByInversePlayerMult(float afTime, const BGSCameraShot &arCameraShot, bool abUseCurrentPlayerMult) {
    float fplayerUpdateMult;
    if (abUseCurrentPlayerMult)
        fplayerUpdateMult = VATS::QInstance().GetPlayerUpdateMult();
    else
        fplayerUpdateMult = arCameraShot.GetPlayerTimeMult();
    fplayerUpdateMult *= arCameraShot.GetGlobalTimeMult();
    if (fplayerUpdateMult > 0.0f)
        afTime /= fplayerUpdateMult;
    return afTime;
}

float VATSCameraContext::ScaleByPlayerMult(float afTime, const BGSCameraShot &arCameraShot, bool abUseCurrentPlayerMult) {
    float fplayerUpdateMult;
    if (abUseCurrentPlayerMult)
        fplayerUpdateMult = VATS::QInstance().GetPlayerUpdateMult();
    else
        fplayerUpdateMult = arCameraShot.GetPlayerTimeMult();
    fplayerUpdateMult *= arCameraShot.GetGlobalTimeMult();
    if (fplayerUpdateMult > 0.0f)
        afTime *= fplayerUpdateMult;
    return afTime;
}

BGSCameraShot *VATSCameraContext::GetNextCamera(BGSCameraShot *apCamera) {
    BSSimpleList<BGSCameraShot *> *plist = pCameraList;
    if (apCamera) {
        while (plist) {
            BSSimpleList<BGSCameraShot *> *current = plist;
            plist = plist->GetNext();
            if (current->GetItem() == apCamera)
                break;
        }
    }
    return plist ? plist->GetItem() : 0;
}

void VATSCameraContext::SetCameraTimes(const NiPointer<Actor> &aspVATSAttacker, const NiPointer<TESObjectREFR> &aspVATSTarget,
    const NiPointer<Projectile> &aspFirstProjectile, BSTSmartPointer<VATSCommand> aspCommand) {
    if (pCamera && spCameraCommand.GetPtr()) {
        fCameraTimer = pCamera->GetMaxTime();
        float fMinTime = pCamera->GetMinTime();
        if (fMinTime <= fVATSCameraMinTime.uValue.f)
            fMinTime = fVATSCameraMinTime.uValue.f;
        fCameraMinTimer = fMinTime;
        fDynamicCamShotTimer = 0.0f;
        fDynamicCamCutTime = -1.0f;
        if (bDynamicCameraTimes) {
            GetDynamicCameraTimes(&fDynamicCamIntroTime, &fDynamicCamActionTime, &fDynamicCamOutroTime, aspVATSAttacker, aspVATSTarget,
                aspFirstProjectile, aspCommand);
            BSSimpleList<BGSCameraShot *> *plist = pCameraList;
            if (pCamera) {
                while (plist && plist->GetItem() != pCamera)
                    plist = plist->GetNext();
                if (plist)
                    plist = plist->GetNext();
            }
            BGSCameraShot *pnextCamera = plist ? plist->GetItem() : 0;
            if (pnextCamera && pnextCamera->GetMaxTime() != 0.0f && pnextCamera->GetCameraAction() != BGSCameraShot::CA_FLY) {
                float fCutTime = fDynamicCamIntroTime + pnextCamera->GetMaxTime();
                fDynamicCamCutTime = fCutTime < 0.0f ? 0.0f : fCutTime;
            } else {
                fDynamicCamCutTime = fDynamicCamIntroTime + fDynamicCamActionTime + fDynamicCamOutroTime;
            }
            if (pCameraList && pCamera == pCameraList->GetItem())
                spCameraCommand->fActionExecuteDelay = fDynamicCamIntroTime;
        }
    }
}

bool VATSCameraContext::UseNextCamera() {
    BGSCameraShot *pnewCamera = pCamera;
    BSSimpleList<BGSCameraShot *> *plist = pCameraList;
    if (pnewCamera) {
        for (; plist; plist = plist->GetNext()) {
            if (plist->GetItem() == pnewCamera) {
                plist = plist->GetNext();
                break;
            }
        }
    }
    BGSCameraShot *pNextCamera = plist ? plist->GetItem() : 0;
    if (pNextCamera) {
        if (pnewCamera)
            pnewCamera->FreeCamera();
        fCameraTimer = 0.0f;
        fCameraMinTimer = 0.0f;
        fDynamicCamCutTime = -1.0f;
        fDynamicCamShotTimer = 0.0f;
        fDynamicCamActionTime = 0.0f;
        fDynamicCamIntroTime = 0.0f;
        fDynamicCamOutroTime = 0.0f;
        pCamera = pNextCamera;
    }
    bCameraPathFinished = !pNextCamera;
    return !bCameraPathFinished;
}

namespace VATSUtils {

void WarpAttacker(const NiPointer<Actor> &aspVATSAttacker, const NiPointer<TESObjectREFR> &aspTargetRef, const NiPoint3 &arNewPos) {
    Actor *obj = aspVATSAttacker;
    if (obj && aspTargetRef) {
        obj->SetPosition(arNewPos, true);
        aspVATSAttacker->SetHeading(aspTargetRef);
        aspVATSAttacker->SettleActorAtLocation();
    }
}

void MoveToPathPosition(const NiPointer<Actor> &aspVATSAttacker, const NiPointer<TESObjectREFR> &aspTargetRef) {
    if (DeferredPathLoc == NiPoint3::INFINITY_POINT3) {
        ApplyPathStraightLine(aspVATSAttacker, aspTargetRef, fDesiredWarpRadius);
    } else {
        if (aspVATSAttacker && aspTargetRef) {
            aspVATSAttacker->SetPosition(DeferredPathLoc, true);
            aspVATSAttacker->SetHeading(aspTargetRef);
            aspVATSAttacker->SettleActorAtLocation();
        }
        DeferredPathLoc = NiPoint3::INFINITY_POINT3;
    }
    aspVATSAttacker->Update3DPosition(true);
}

void OnINIChange(const Setting &arSetting) {
    if (arSetting == bVATSCriticalDeathPlayback) {
        if (arSetting.uValue.b) {
            if (&VATS::QInstance()) {
                TESObjectREFR_Events::RegisterForHit(&VATS::QInstance());
                return;
            }
            TESObjectREFR_Events::RegisterForHit(&VATS::QInstance());
            return;
        }
        if (&VATS::QInstance()) {
            TESObjectREFR_Events::UnregisterForHit(&VATS::QInstance());
            return;
        }
        TESObjectREFR_Events::UnregisterForHit(&VATS::QInstance());
    }
}

}  // namespace VATSUtils

BSSimpleList<BGSCameraShot *> *VATS::GetCameraList() const {
    return rCameraContext.pCameraList;
}

BGSCameraShot *VATS::GetCurrentCamera() const {
    return rCameraContext.pCamera;
}

float VATS::GetCurrentCameraTimer() const {
    return rCameraContext.fCameraTimer;
}

float VATS::GetCurrentCameraMinTimer() const {
    return rCameraContext.fCameraMinTimer;
}

BGSCameraPath *VATS::QCameraPath() const {
    return rCameraContext.pCameraPath;
}

int VATS::QCameraAction() const {
    return rCameraContext.eCameraAction;
}

void VATS::SetMagicTimeSlowdown(float afTimeMult, float afPlayerMult) {
    if (afTimeMult > 0.0f) {
        appTimer.SetGlobalTimeMultiplier(afTimeMult, false);
        fMagicTimeSlowdown = afTimeMult;
        fPlayerMagicTimeSlowdown = afPlayerMult;
        return;
    }
    if (fMagicTimeSlowdown > 0.0f) {
        appTimer.SetGlobalTimeMultiplier(1.0f, false);
        fMagicTimeSlowdown = afTimeMult;
        fPlayerMagicTimeSlowdown = afPlayerMult;
        return;
    }
    fMagicTimeSlowdown = afTimeMult;
    fPlayerMagicTimeSlowdown = afPlayerMult;
}

float VATS::GetPlayerUpdateMult() const {
    float fplayerUpdateMult = 1.0f;
    if (eMode == VATS_PLAYBACK) {
        BSAutoLock<BSSpinLock> lock(kSpinLock);
        if (rCameraContext.pCamera && rCameraContext.pCamera->IsInitialized()) {
            float v = rCameraContext.pCamera->GetPlayerTimeMult();
            if (v > 0.0f)
                fplayerUpdateMult = v;
        }
    }
    if (fMagicTimeSlowdown > 0.0f)
        fplayerUpdateMult *= fPlayerMagicTimeSlowdown / fMagicTimeSlowdown;
    if (BSTimer::QGlobalTimeMultiplier() > 0.0f)
        fplayerUpdateMult *= BSTimer::QGlobalTimeMultiplierTarget() / BSTimer::QGlobalTimeMultiplier();
    else
        fplayerUpdateMult = 0.0f;
    BSTSmartPointer<VATSCommand> spcurrentCommand;
    if (fplayerUpdateMult > 0.0f && BSTimer::QGlobalTimeMultiplier() > 0.0f && GetCurrentAction(spcurrentCommand)
        && spcurrentCommand->eAction == ActionPoints::ACTION_RELOAD) {
        float scaled = BSTimer::QGlobalTimeMultiplier() * fplayerUpdateMult;
        scaled = BSMAX(scaled, fVATSReloadMinTimeMult.uValue.f);
        fplayerUpdateMult = scaled / BSTimer::QGlobalTimeMultiplier();
    }
    return fplayerUpdateMult;
}

#ifdef BETAVERSION
void VATS::SetDebugPlayerTimeMultiplier(float afMultiplier) const {
    fDebugPlayerTimeMultiplier = afMultiplier;
}
#endif

void VATS::ClearCurrentCamera() {
    rCameraContext.ClearContext();
    spFirstProjectile = 0;
    spLastProjectile = 0;
    fVATSCommandTimer = 0.0f;
}

namespace {

float VATSCalculator::QEnemyDamage() const {
    return fEnemyDamage;
}

}  // namespace

SettingT<INISettingCollection> fVATSRangedLowHealthPercent("fVATSRangedLowHealthPercent:VATS", 5.0f);
SettingT<INISettingCollection> fVATSRangedPercentSneakKill("fVATSRangedPercentSneakKill:VATS", 20.0f);
SettingT<INISettingCollection> fVATSRangedPercentTargetNoThreat("fVATSRangedPercentTargetNoThreat:VATS", 10.0f);
SettingT<INISettingCollection> fVATSRangedTargetLowLevelMult("fVATSRangedTargetLowLevelMult:VATS", 0.3f);
SettingT<INISettingCollection> fVATSRangedPercentMin("fVATSRangedPercentMin:VATS", 50.0f);
SettingT<INISettingCollection> fVATSRangedLongDistance("fVATSRangedLongDistance:VATS", 2500.0f);

void VATS::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    float fplayerMult = 1.0f;
    float fmult;
    apLoadGameBuffer->LoadData(&fmult, 4);
    apLoadGameBuffer->LoadData(&fplayerMult, 4);
    SetMagicTimeSlowdown(fmult, fplayerMult);
}

VATSCommand::~VATSCommand() {
}

namespace {

WouldKillAllCombatantsAlreadyHaveTargetFunctor::WouldKillAllCombatantsAlreadyHaveTargetFunctor(MagicItem *apSpell, bool abDualCasting) :
    pSpell(apSpell), bIsDualCasting(abDualCasting), bWouldKillAll(true) {}

}  // namespace

void VATS::InitVATSActor(Actor *apActor) {
    if (!spStranger && apActor && apActor->GetObjectReference() == VATSMysteriousStranger.QForm())
        spStranger = apActor;
}

void VATS::ClearVATSActors() {
    spStranger = 0;
    spVATSAttacker = 0;
    spVATSTarget = 0;
}

#ifdef BETAVERSION
float VATS::GetDynamicCamCutTime() const {
    return rCameraContext.fDynamicCamCutTime;
}

float VATS::GetDynamicCamShotTimer() const {
    return rCameraContext.fDynamicCamShotTimer;
}
#endif
