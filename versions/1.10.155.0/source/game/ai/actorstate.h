#pragma once
#include "bspathfinding/imovementstate.h"
#include "game/ai/actordef.h"
#include "game/gameenums.h"
#include "shared/ai/actordefshared.h"
#include "shared/misc/enums.h"
#include "shared/sharedenums.h"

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
    bool SetSitSleepState(SIT_SLEEP_STATE aeState);
    SIT_SLEEP_STATE GetSitSleepState() const;
    bool IsSleeping();
    bool SetFlyState(FLY_STATE aeState);
    FLY_STATE GetFlyState() const;
    bool GetFlying() const;
    bool IsInFlyMoveState() const;
    bool IsInFlyRotateState() const;
    bool SetLifeState(ACTOR_LIFE_STATE aeState);
    ACTOR_LIFE_STATE GetLifeState() const;
    bool SetKnockState(KNOCK_STATE_ENUM aeState);
    KNOCK_STATE_ENUM GetKnockState() const;
    bool SetMeleeAttackState(ATTACK_STATE_ENUM aeState);
    ATTACK_STATE_ENUM GetMeleeAttackState() const;
    bool SetTalkingToPlayer(bool);
    bool GetTalkingToPlayer() const;
    bool SetHeadTracking(bool abTF);
    bool GetHeadTracking() const;
    bool SetHeadTrackingRotation(bool abTF);
    bool GetHeadTrackingRotation() const;
    bool SetReanimating(bool abTF);
    bool GetReanimating() const;
    bool GetWeaponMagicDrawn() const;
    WEAPON_STATE GetWeaponState() const;
    bool IsDrawingWeapon() const;
    bool SetWantBlocking(bool abTF);
    bool GetWantBlocking() const;
    bool IsStaggered() const;
    bool SetStaggered(bool abTF);
    bool SetRecoil(RECOIL_ENUM aeRecoil);
    RECOIL_ENUM GetRecoil() const;
    bool IsRecoiling() const;
    bool GetAllowedToFly() const;
    bool SetAllowedToFly(bool abTF);
    bool GetFlightBlocked() const;
    bool SetFlightBlocked(bool abTF);
    bool GetInSyncAnim() const;
    bool SetInSyncAnim(bool abTF);
    bool SetSprinting(bool abTF);
    bool SetSneaking(bool abTF);
    bool GetSneaking() const;
    bool SetSwimming(bool abTF);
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
    bool SetForceRun(bool abTF);
    bool GetForceRun() const;
    bool SetForceSneak(bool abTF);
    bool GetForceSneak() const;
    bool SetInWrongProcessLevel(bool abTF);
    bool GetInWrongProcessLevel() const;
    bool SetInIronSights(bool abSighted);
    bool GetInIronSights() const;
    void SetStance(ACTOR_STANCE aeStance);
    ACTOR_STANCE GetStance() const;
    ACTOR_STANCE_MODIFIER GetStanceModifier() const;
    bool IsCrouching() const;
    bool IsInCover() const;
    bool IsInCrouchCover() const;
    bool IsInStandCover() const;
    bool IsInEdgeCover() const;
    bool IsHidingBehindCover() const;
    bool IsAttackingFromCover() const;
    void SetReloading(bool abReloading);
    bool QReloading() const;
    void SetGunState(GUN_STATE aeState, bool abVal);
    GUN_STATE QGunState() const;
    bool QGunRelaxed() const;
    bool QGunAlert() const;
    bool QGunReady() const;
    bool QGunDown() const;
    bool QGunSighted() const;
    bool QGunFiring() const;
    bool QGunLowered() const;
    bool QGunAimed() const;
    INTERACTING_STATE QInteractingState() const;
protected:
    ActorState();
    void SetInteractingState(INTERACTING_STATE aeInteracting);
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
