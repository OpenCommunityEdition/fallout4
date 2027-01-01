#pragma once
#include "game/ai/combat/projectile.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class NiAVObject;
class ProjectileLaunchData;

class FlameProjectile : public Projectile {
public:
    FlameProjectile(const ProjectileLaunchData & arLaunchData);
    FlameProjectile();
    float GetConeAngle() { return fConeAngle; }
    void ResetExpirationTimer();
    static float FindFlameConeAngle(NiAVObject * apObject);
protected:
    virtual bool IsFlameProjectile() const;
    virtual void Process3D();
    virtual void UpdateImpl(float afDelta);
    virtual bool RunTargetPick();
    virtual unsigned int AddImpact(const Projectile::ImpactCreation & arCData);
    virtual void Handle3DLoaded();
    virtual bool ShouldUseDesiredTarget();
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
    float fExpirationTimer;  // 0x270
    float fConeAngle;  // 0x274
};
