#pragma once
#include "bscore/bsassert.h"
#include "bspathfinding/imovementstate.h"
#include "game/ai/actordef.h"
#include "game/gameenums.h"
#include "shared/ai/actordefshared.h"
#include "shared/misc/enums.h"
#include "shared/sharedenums.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\ai\\ActorState.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;

class ActorState : public IMovementState {
public:
    virtual bool SetWeaponMagicDrawn(bool abTF);
    virtual bool SetWeaponState(WEAPON_STATE aeState);
protected:
    virtual bool DoSetSitSleepState(SIT_SLEEP_STATE) = 0;
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const = 0;
    virtual bool SetInIronSightsImpl(bool) = 0;
    virtual void SetReloadingImpl(bool);
public:
    bool SetSitSleepState(SIT_SLEEP_STATE aeState) { return DoSetSitSleepState(aeState); }
    SIT_SLEEP_STATE GetSitSleepState() const { return DoGetSitSleepState(); }
    bool IsSleeping() { return DoGetSitSleepState() == SIT_SLEEP_IS_SLEEPING; }

    bool SetFlyState(FLY_STATE aeState) {
        nFlyState = aeState;
        return true;
    }

    FLY_STATE GetFlyState() const { return static_cast<FLY_STATE>(nFlyState); }
    bool GetFlying() const { return nFlyState != 0 && nFlyState != 5; }
    bool IsInFlyMoveState() const { return nFlyState == 2; }
    bool IsInFlyRotateState() const { return nFlyState == 0 || nFlyState == 3; }

    bool SetLifeState(ACTOR_LIFE_STATE aeState) {
        nLifeState = aeState;
        return true;
    }

    ACTOR_LIFE_STATE GetLifeState() const { return static_cast<ACTOR_LIFE_STATE>(nLifeState); }

    bool SetKnockState(KNOCK_STATE_ENUM aeState) {
        nKnockState = aeState;
        return true;
    }

    KNOCK_STATE_ENUM GetKnockState() const { return static_cast<KNOCK_STATE_ENUM>(nKnockState); }

    bool SetMeleeAttackState(ATTACK_STATE_ENUM aeState) {
        BSASSERT(55, nMeleeAttackState <= ATTACK_STATE_MELEE_END, "Setting invalid melee attack state");
        nMeleeAttackState = aeState;
        return true;
    }

    ATTACK_STATE_ENUM GetMeleeAttackState() const { return static_cast<ATTACK_STATE_ENUM>(nMeleeAttackState); }
    bool SetTalkingToPlayer(bool);
    bool GetTalkingToPlayer() const { return bTalkingToPlayer != 0; }

    bool SetHeadTracking(bool abTF) {
        bHeadTracking = abTF;
        return true;
    }

    bool GetHeadTracking() const { return bHeadTracking != 0; }

    bool SetHeadTrackingRotation(bool abTF) {
        bHeadTrackRotation = abTF;
        return true;
    }

    bool GetHeadTrackingRotation() const { return bHeadTrackRotation != 0; }

    bool SetReanimating(bool abTF) {
        bReanimating = abTF;
        return true;
    }

    bool GetReanimating() const { return bReanimating != 0; }
    bool GetWeaponMagicDrawn() const { return GetWeaponState() >= WEAPON_DRAWN; }
    WEAPON_STATE GetWeaponState() const { return static_cast<WEAPON_STATE>(nWeaponState); }
    bool IsDrawingWeapon() const { return nWeaponState - 1 <= 1; }

    bool SetWantBlocking(bool abTF) {
        bWantBlocking = abTF;
        return true;
    }

    bool GetWantBlocking() const { return bWantBlocking != 0; }
    bool IsStaggered() const { return bStaggered != 0; }

    bool SetStaggered(bool abTF) {
        bStaggered = abTF;
        return true;
    }

    bool SetRecoil(RECOIL_ENUM aeRecoil) {
        nRecoil = aeRecoil;
        return true;
    }

    RECOIL_ENUM GetRecoil() const { return static_cast<RECOIL_ENUM>(nRecoil); }
    bool IsRecoiling() const { return nRecoil != 0; }
    bool GetAllowedToFly() const { return bAllowFlying != 0; }

    bool SetAllowedToFly(bool abTF) {
        bAllowFlying = abTF;
        return true;
    }

    bool GetFlightBlocked() const { return bFlightBlocked != 0; }

    bool SetFlightBlocked(bool abTF) {
        bFlightBlocked = abTF;
        return true;
    }

    bool GetInSyncAnim() const { return bInSyncAnim != 0; }

    bool SetInSyncAnim(bool abTF) {
        bInSyncAnim = abTF;
        return true;
    }

    bool SetSprinting(bool abTF) {
        if (abTF)
            DoSetMoveModeBits(256);
        else
            DoClearMoveModeBits(256);
        return true;
    }

    bool SetSneaking(bool abTF) {
        nStance = abTF ? 1 : 0;
        return true;
    }

    bool GetSneaking() const { return nStance == 1; }
    bool SetSwimming(bool abTF) {
        if (abTF)
            DoSetMoveModeBits(1024);
        else
            DoClearMoveModeBits(1024);
        return true;
    }
    bool GetSwimming() const { return DoGetMoveModeBits(1024); }
    bool SetHovering(bool);
    bool GetHovering() const;
    bool GetRunning() const { return DoGetMoveModeBits(128); }
    bool SetJogging(bool);
    bool GetJogging() const { return DoGetMoveModeBits(0x1000); }
    bool SetFastWalking(bool);
    bool GetFastWalking() const { return DoGetMoveModeBits(0x2000); }
    bool SetMoveMode(unsigned short asMoveMode) { return DoSetMoveMode(asMoveMode); }
    bool GetMoveMode(unsigned short) const;
    unsigned short GetMoveMode() const { return DoGetMoveMode(); }
    bool ClearMoveMode(unsigned short);
    unsigned short GetMoveModeForMaxSpeed(unsigned char aeSpeed);

    bool SetForceRun(bool abTF) {
        bForceRun = abTF;
        return true;
    }

    bool GetForceRun() const { return bForceRun != 0; }

    bool SetForceSneak(bool abTF) {
        bForceSneak = abTF;
        return true;
    }

    bool GetForceSneak() const { return bForceSneak != 0; }

    bool SetInWrongProcessLevel(bool abTF) {
        bInWrongProcessLevel = abTF;
        return true;
    }

    bool GetInWrongProcessLevel() const { return bInWrongProcessLevel != 0; }
    bool SetInIronSights(bool abSighted) { return SetInIronSightsImpl(abSighted); }
    bool GetInIronSights() const { return QGunSighted(); }
    void SetStance(ACTOR_STANCE aeStance) { nStance = aeStance; }
    ACTOR_STANCE GetStance() const { return static_cast<ACTOR_STANCE>(nStance); }
    ACTOR_STANCE_MODIFIER GetStanceModifier() const { return static_cast<ACTOR_STANCE_MODIFIER>(QGunSighted()); }
    bool IsCrouching() const { return nStance - 1 <= 3; }
    bool IsInCover() const { return nStance - 2 <= 3; }
    bool IsInCrouchCover() const;
    bool IsInStandCover() const;
    bool IsInEdgeCover() const { return nStance - 4 <= 1; }
    bool IsHidingBehindCover() const { return nStance - 2 <= 3 && (nGunState - 6 & ~0x2) != 0; }
    bool IsAttackingFromCover() const { return nStance - 2 <= 3 && (nGunState - 6 & ~0x2) == 0; }
    void SetReloading(bool abReloading) {
        SetGunState(GUN_STATE_RELOADING, abReloading);
        SetReloadingImpl(abReloading);
    }
    bool QReloading() const { return nGunState == 4; }
    void SetGunState(GUN_STATE aeState, bool abVal);
    GUN_STATE QGunState() const { return static_cast<GUN_STATE>(nGunState); }
    bool QGunRelaxed() const;
    bool QGunAlert() const;
    bool QGunReady() const;
    bool QGunDown() const { return nGunState == 2; }
    bool QGunSighted() const { return QGunState() == GUN_STATE_SIGHTED || QGunState() == GUN_STATE_FIRING_SIGHTED; }
    bool QGunFiring() const { return nGunState - 7 <= 1; }
    bool QGunLowered() const { return nGunState - 1 <= 2; }
    bool QGunAimed() const;
    INTERACTING_STATE QInteractingState() const { return static_cast<INTERACTING_STATE>(nInteractingState); }
protected:
    ActorState();
    void SetInteractingState(INTERACTING_STATE aeInteracting) { nInteractingState = aeInteracting; }
    bool DoSetMoveMode(unsigned short anMoveMode);
    bool DoSetMoveModeBits(unsigned short asBits);
    bool DoClearMoveModeBits(unsigned short asBits);
    bool DoGetMoveMode(unsigned short anMoveMode) const;
    unsigned short DoGetMoveMode() const;
    bool DoGetMoveModeBits(unsigned short asBits) const;
    virtual bool DoGetSprinting() const;
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void Revert(BGSLoadFormBuffer *);
    static const unsigned int uiAttackStateBits;
    static const unsigned int uiGunStateBits;
    unsigned int nMoveMode : 14;  // 0x8
    unsigned int nFlyState : 3;  // 0x8
    unsigned int nLifeState : 4;  // 0x8
    unsigned int nKnockState : 4;  // 0x8
    unsigned int nMeleeAttackState : 3;  // 0x8
    unsigned int bTalkingToPlayer : 1;  // 0x8
    unsigned int bForceRun : 1;  // 0x8
    unsigned int bForceSneak : 1;  // 0x8
    unsigned int bHeadTracking : 1;  // 0x8
    unsigned int bReanimating : 1;  // 0xc
    unsigned int nWeaponState : 3;  // 0xc
    unsigned int bWantBlocking : 1;  // 0xc
    unsigned int bFlightBlocked : 1;  // 0xc
    unsigned int nRecoil : 2;  // 0xc
    unsigned int bAllowFlying : 1;  // 0xc
    unsigned int bStaggered : 1;  // 0xc
    unsigned int bInWrongProcessLevel : 1;  // 0xc
    unsigned int nStance : 3;  // 0xc
    unsigned int nGunState : 4;  // 0xc
    unsigned int nInteractingState : 2;  // 0xc
    unsigned int bHeadTrackRotation : 1;  // 0xc
    unsigned int bInSyncAnim : 1;  // 0xc
};
