#pragma once
#include "game/ai/combat/projectile.h"

class Actor;
class BGSDecalGroup;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class NiPoint3;
class NiPoint3A;
class ProjectileLaunchData;
struct hknpContactImpulseEvent;

class GrenadeProjectile : public Projectile {
public:
    GrenadeProjectile(const ProjectileLaunchData & arLaunchData);
    GrenadeProjectile();
    virtual ~GrenadeProjectile();
    virtual void InitHavok();
    virtual bool IsGrenadeProjectile() const;
    virtual void Process3D();
    virtual void UpdateImpl(float afDelta);
    virtual void OnKill();
    void ReportCollision(Actor * arEvent, const NiPoint3A & arContactPoint, const NiPoint3A & arContactNormal);
    void ReportCollision(const hknpContactImpulseEvent & arEvent, const NiPoint3A & arContactPoint, const NiPoint3A & arContactNormal);
    virtual void ReportHavokDeactivation();
    bool ProcessBounce();
    virtual bool TurnOff(Actor * apActionActor, bool abSilent);
    void HitBackToShooter();
    virtual bool IsMine() const;
    virtual bool IsPermanent();
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual unsigned int GetCollisionGroup() const;
    virtual void GetLinearVelocity(NiPoint3 & arVelocity) const;
    virtual void AddInitialVelocity();
    virtual bool TargetsWholeBody() const;
    virtual BGSDecalGroup * GetDecalGroup() const;
    void KillDecalGroup();
    virtual void OnEnterTrigger();
    void Track();
protected:
    virtual unsigned int AddImpact(const Projectile::ImpactCreation & arCData);
    virtual void Handle3DLoaded();
    void SetVelocityDamping(float afLinearDamping, float afAngularDamping);
    BGSDecalGroup * pDecalGroup;  // 0x270
    bool bCollisionGroupReset;  // 0x278
};
