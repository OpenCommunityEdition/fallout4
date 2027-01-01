#pragma once
#include "bscore/bstarray.h"
#include "game/ai/combat/projectile.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "havok/source/common/base/types/hkrefptr.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSTArrayHeapAllocator;
class ProjectileLaunchData;
class TESObjectREFR;
class bhkPickData;
class bhkWorld;
class hknpAllHitsCollector;
class hknpShape;
class hknpSphereShape;
struct hknpBodyId;

class ConeProjectile : public Projectile {
public:
    enum ImpactResult {
        IR_NONE,
        IR_DESTROY,
    };
    ConeProjectile(const ProjectileLaunchData & arLaunchData);
    ConeProjectile();
    virtual ~ConeProjectile();
    virtual void Process3D();
    virtual void UpdateImpl(float afDelta);
    virtual bool ProcessImpacts();
    void DetermineImpactResult();
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual bool GetKillOnCollision() const;
    virtual hknpShape * GetCollisionShape();
protected:
    virtual unsigned int AddImpact(const Projectile::ImpactCreation & arCData);
    virtual bool HandleHits(const hknpAllHitsCollector &, const NiPoint3 &, const NiPoint3 &);
    virtual void Handle3DLoaded();
private:
    bool CheckLOS(TESObjectREFR * apCollidee, bhkWorld * apWorld, const NiPoint3 & aCollisionLocation);
    bool DoPick(TESObjectREFR * apCollidee, bhkWorld * apWorld, bhkPickData & arPickData);
    void CheckEnvironment(float afDelta);
    void InitializeCollisionRadiusData();
protected:
    ConeProjectile::ImpactResult eImpactResult;  // 0x270
private:
    float fEnvironmentTimer;  // 0x274
    float fConeAngleTangent;  // 0x278
    float fInitialCollisionSphereRadius;  // 0x27c
    NiPoint3 Origin;  // 0x280
    hkRefPtr<hknpSphereShape> spCollisionShape;  // 0x290
    BSTArray<hknpBodyId, BSTArrayHeapAllocator> Collisions;  // 0x298
};
