#pragma once
#include "game/ai/combat/missileprojectile.h"
#include "game/ai/combat/projectile.h"

class AlchemyItem;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class NiAVObject;
class ProjectileLaunchData;

class ArrowProjectile : public MissileProjectile {
public:
    ArrowProjectile(const ProjectileLaunchData & arLaunchData);
    ArrowProjectile();
    virtual ~ArrowProjectile();
    virtual bool ProcessImpacts();
    virtual float GetGravity() const;
    virtual float GetPowerSpeedMult() const;
    virtual float GetWeaponSpeedMult() const;
    virtual bool ShouldReorient() const;
    virtual bool ShouldBeLimited() const;
    virtual void PostLoad3D(NiAVObject * ap3D);
    virtual void UpdateImpl(float afDelta);
    virtual bool GetStopMainSoundAfterImpact() const;
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    virtual void Handle3DLoaded();
    virtual unsigned int AddImpact(const Projectile::ImpactCreation & arCData);
private:
    AlchemyItem * pPoison;  // 0x2c0
};
